#include "NetVars.h"
#include "Signatures.h"

#include <cstdlib>

namespace
{
	std::unordered_map<std::string, uint32_t> g_mOffsets = {};

	std::string MakeKey(const char* sTable, const char* sProp)
	{
		return std::string(sTable) + "::" + sProp;
	}
}

void N::Load()
{
	g_mOffsets.clear();
	const std::string sPath = S::FolderPath() + "\\netvars.ini";
	char sBuf[512] = {};
	// Простой разбор INI без зависимостей: ищем секцию [Offsets] и читаем ключи через GetPrivateProfileString.
	FILE* pFile = fopen(sPath.c_str(), "r");
	if (!pFile)
		return;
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
		std::string sKey = s.substr(0, uEq);
		std::string sVal = s.substr(uEq + 1);
		g_mOffsets[sKey] = static_cast<uint32_t>(strtoul(sVal.c_str(), nullptr, 0));
	}
	(void)sBuf;
	fclose(pFile);
}

uint32_t N::Get(const char* sTable, const char* sProp)
{
	const auto it = g_mOffsets.find(MakeKey(sTable, sProp));
	return it != g_mOffsets.end() ? it->second : 0;
}

bool N::Ready()
{
	return N::Get("DT_BaseEntity", "m_vecOrigin") != 0
		&& N::Get("DT_BaseEntity", "m_iHealth") != 0;
}
