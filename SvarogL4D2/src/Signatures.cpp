#include "Signatures.h"
#include "Memory.h"

#include <cstdlib>

namespace
{
	uintptr_t ResolveAddress(const char* sModule, const char* sValue)
	{
		if (!sValue || !*sValue)
			return 0;
		if (std::strncmp(sValue, "0x", 2) == 0)
			return static_cast<uintptr_t>(strtoull(sValue, nullptr, 16));
		return Memory::FindPattern(sModule, sValue);
	}

	std::string ReadKey(const char* sPath, const char* sKey)
	{
		char sBuf[512] = {};
		GetPrivateProfileStringA("Patterns", sKey, "", sBuf, sizeof(sBuf), sPath);
		return sBuf;
	}
}

std::string S::FolderPath()
{
	char sExe[MAX_PATH] = {};
	GetModuleFileNameA(nullptr, sExe, MAX_PATH);
	std::string sDir = sExe;
	const size_t uSlash = sDir.find_last_of("\\/");
	if (uSlash != std::string::npos)
		sDir.resize(uSlash);
	return sDir + "\\SvarogL4D2";
}

void S::Load()
{
	const std::string sDir = FolderPath();
	CreateDirectoryA(sDir.c_str(), nullptr);
	const std::string sIni = sDir + "\\signatures.ini";

	CreateMove = ResolveAddress("client.dll", ReadKey(sIni.c_str(), "CreateMove").c_str());
	PaintTraverse = ResolveAddress("vgui2.dll", ReadKey(sIni.c_str(), "PaintTraverse").c_str());
	ViewMatrix = ResolveAddress("engine.dll", ReadKey(sIni.c_str(), "ViewMatrix").c_str());
	DevicePtr = ResolveAddress("shaderapidx9.dll", ReadKey(sIni.c_str(), "DevicePtr").c_str());
	GetClientClasses = ResolveAddress("client.dll", ReadKey(sIni.c_str(), "GetClientClasses").c_str());
}
