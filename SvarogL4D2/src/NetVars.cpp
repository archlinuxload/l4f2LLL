#include "NetVars.h"
#include "Interfaces.h"
#include "Signatures.h"

#include <cstdlib>
#include <cstdio>

#pragma pack(push, 4)
struct RecvProp_t
{
	const char* m_pVarName;            // 0
	int m_RecvType;                    // 4
	int m_Flags;                       // 8
	int m_StringBufferSize;            // 12
	bool m_bInsideArray;               // 16
	unsigned char m_pad0[3];           // 17
	const void* m_pExtraData;          // 20
	RecvProp_t* m_pArrayProp;          // 24
	void* m_ArrayLengthProxy;          // 28
	void* m_ProxyFn;                   // 32
	void* m_DataTableProxyFn;          // 36
	struct RecvTable_t* m_pDataTable;  // 40
	int m_Offset;                      // 44
	int m_ElementStride;               // 48
	int m_nElements;                   // 52
	const char* m_pParentArrayPropName;// 56
};
static_assert(sizeof(RecvProp_t) == 60, "RecvProp layout mismatch");

struct RecvTable_t
{
	RecvProp_t* m_pProps;   // 0
	int m_nProps;           // 4
	void* m_pDecoder;       // 8
	const char* m_pName;    // 12
};

struct ClientClass_t
{
	void* m_pCreateFn;         // 0
	void* m_pCreateEventFn;    // 4
	char* m_pNetworkName;      // 8
	RecvTable_t* m_pRecvTable; // 12
	ClientClass_t* m_pNext;    // 16
	int m_ClassID;             // 20
};
#pragma pack(pop)

namespace
{
	std::unordered_map<std::string, uint32_t> g_mOffsets = {};

	std::string MakeKey(const char* sTable, const char* sProp)
	{
		return std::string(sTable) + "::" + sProp;
	}

	int FindOffset(RecvTable_t* pTable, const char* sProp, int iDepth)
	{
		if (!pTable || !pTable->m_pProps || iDepth > 16 || pTable->m_nProps < 0 || pTable->m_nProps > 1024)
			return 0;
		for (int i = 0; i < pTable->m_nProps; i++)
		{
			RecvProp_t& tProp = pTable->m_pProps[i];
			if (!tProp.m_pVarName)
				continue;
			if (std::strcmp(tProp.m_pVarName, sProp) == 0)
				return tProp.m_Offset;
			if (tProp.m_pDataTable)
			{
				const int iSub = FindOffset(tProp.m_pDataTable, sProp, iDepth + 1);
				if (iSub)
					return iSub + tProp.m_Offset;
			}
		}
		return 0;
	}
}

void N::Load()
{
	g_mOffsets.clear();

	// Список переменных из разбора l4dx86 + базовые поля L4D2.
	static const char* aTables[] = {
		"DT_BaseEntity", "DT_BasePlayer", "DT_TerrorPlayer",
		"DT_BaseCombatCharacter", "DT_BaseAnimating", "DT_BaseCombatWeapon",
		"DT_Witch", "DT_Infected"
	};
	static const char* aProps[] = {
		"m_vecOrigin", "m_vecViewOffset[0]", "m_vecVelocity[0]", "m_vecPunchAngle",
		"m_iHealth", "m_iMaxHealth", "m_iTeamNum", "m_fFlags", "m_nTickBase",
		"m_hActiveWeapon", "m_lifeState", "m_isGhost", "m_isIncapacitated",
		"m_nSequence", "m_rage", "m_iClip1", "m_flNextPrimaryAttack",
		"m_flSimulationTime", "m_isHangingFromTongue", "m_mobRush", "deadflag"
	};

	if (I::Client)
	{
		auto pClass = CallVTable<ClientClass_t*>(I::Client, VTable::GetAllClasses);
		for (; pClass; pClass = pClass->m_pNext)
		{
			for (const char* sTable : aTables)
			{
				if (!pClass->m_pNetworkName || std::strcmp(pClass->m_pNetworkName, sTable) != 0)
					continue;
				for (const char* sProp : aProps)
				{
					const int iOff = FindOffset(pClass->m_pRecvTable, sProp, 0);
					if (iOff > 0)
						g_mOffsets[MakeKey(sTable, sProp)] = static_cast<uint32_t>(iOff);
					else if (iOff < 0)
						g_mOffsets[MakeKey(sTable, sProp)] = static_cast<uint32_t>(iOff); // для deadflag и т.п.
				}
			}
		}
	}

	// Ручные переопределения из netvars.ini (если пользователь хочет задать оффсеты сам).
	const std::string sPath = S::FolderPath() + "\\netvars.ini";
	FILE* pFile = fopen(sPath.c_str(), "r");
	if (pFile)
	{
		char sLine[512] = {};
		bool bInSection = false;
		while (fgets(sLine, sizeof(sLine), pFile))
		{
			std::string s = sLine;
			while (!s.empty() && (s.back() == '\r' || s.back() == '\n')) s.pop_back();
			if (s.empty() || s[0] == ';' || s[0] == '#') continue;
			if (s.front() == '[') { bInSection = (s == "[Offsets]"); continue; }
			if (!bInSection) continue;
			const size_t uEq = s.find('=');
			if (uEq == std::string::npos) continue;
			const uint32_t uVal = static_cast<uint32_t>(strtoul(s.c_str() + uEq + 1, nullptr, 0));
			if (uVal)
				g_mOffsets[s.substr(0, uEq)] = uVal;
		}
		fclose(pFile);
	}
}

uint32_t N::Get(const char* sTable, const char* sProp)
{
	// Ищем по конкретной таблице, затем без привязки к таблице (общий поиск по имени).
	const auto it = g_mOffsets.find(MakeKey(sTable, sProp));
	if (it != g_mOffsets.end())
		return it->second;
	const std::string sSuffix = "::" + std::string(sProp);
	for (const auto& [sKey, uOff] : g_mOffsets)
		if (sKey.size() >= sSuffix.size() && sKey.compare(sKey.size() - sSuffix.size(), sSuffix.size(), sSuffix) == 0)
			return uOff;
	return 0;
}

bool N::Ready()
{
	return N::Get("DT_BaseEntity", "m_vecOrigin") != 0
		&& N::Get("DT_BaseEntity", "m_iHealth") != 0;
}
