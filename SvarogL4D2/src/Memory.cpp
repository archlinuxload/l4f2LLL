#include "Memory.h"
#include <Psapi.h>

namespace
{
	std::vector<int> ParsePattern(const char* sPattern)
	{
		std::vector<int> vBytes = {};
		for (const char* p = sPattern; *p; ++p)
		{
			if (*p == ' ')
				continue;
			if (*p == '?') { vBytes.push_back(-1); continue; }
			const char aHex[] = { *p, *(p + 1), '\0' };
			vBytes.push_back(static_cast<int>(strtoul(aHex, nullptr, 16)));
			++p;
		}
		return vBytes;
	}

	bool PatternMatch(const uint8_t* pData, const std::vector<int>& vBytes)
	{
		for (size_t i = 0; i < vBytes.size(); ++i)
		{
			if (vBytes[i] >= 0 && pData[i] != static_cast<uint8_t>(vBytes[i]))
				return false;
		}
		return true;
	}
}

uintptr_t Memory::FindPattern(const char* sModule, const char* sPattern)
{
	HMODULE hMod = GetModuleHandleA(sModule);
	if (!hMod)
		return 0;

	MODULEINFO tInfo = {};
	if (!GetModuleInformation(GetCurrentProcess(), hMod, &tInfo, sizeof(tInfo)))
		return 0;

	const auto* pBase = static_cast<const uint8_t*>(tInfo.lpBaseOfDll);
	const auto* pDos = reinterpret_cast<const IMAGE_DOS_HEADER*>(pBase);
	if (pDos->e_magic != IMAGE_DOS_SIGNATURE)
		return 0;
	const auto* pNt = reinterpret_cast<const IMAGE_NT_HEADERS*>(pBase + pDos->e_lfanew);
	if (pNt->Signature != IMAGE_NT_SIGNATURE)
		return 0;

	const auto vBytes = ParsePattern(sPattern);
	if (vBytes.empty())
		return 0;

	const auto* pSection = IMAGE_FIRST_SECTION(pNt);
	for (WORD i = 0; i < pNt->FileHeader.NumberOfSections; ++i, ++pSection)
	{
		if (!(pSection->Characteristics & IMAGE_SCN_MEM_EXECUTE))
			continue;
		const uint8_t* pStart = pBase + pSection->VirtualAddress;
		const size_t uSize = pSection->Misc.VirtualSize;
		if (uSize < vBytes.size())
			continue;
		for (size_t j = 0; j <= uSize - vBytes.size(); ++j)
		{
			if (PatternMatch(pStart + j, vBytes))
				return reinterpret_cast<uintptr_t>(pStart + j);
		}
	}
	return 0;
}

uintptr_t Memory::RelativeToAbsolute(uintptr_t uAddr)
{
	if (!uAddr)
		return 0;
	const int32_t iRel = *reinterpret_cast<const int32_t*>(uAddr);
	return uAddr + 4 + static_cast<uintptr_t>(iRel);
}

void* Memory::GetExport(const char* sModule, const char* sName)
{
	if (HMODULE hMod = GetModuleHandleA(sModule))
		return reinterpret_cast<void*>(GetProcAddress(hMod, sName));
	return nullptr;
}

void* Memory::GetVTable(void* pObject)
{
	return pObject ? *reinterpret_cast<void**>(pObject) : nullptr;
}
