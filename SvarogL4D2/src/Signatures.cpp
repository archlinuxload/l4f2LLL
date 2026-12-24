#include "Signatures.h"
#include "Memory.h"

#include <cstdlib>

namespace
{
	std::string ReadKey(const char* sPath, const char* sKey)
	{
		char sBuf[512] = {};
		GetPrivateProfileStringA("Patterns", sKey, "", sBuf, sizeof(sBuf), sPath);
		return sBuf;
	}

	uintptr_t Parse(const char* sValue)
	{
		if (!sValue || !*sValue)
			return 0;
		if (std::strncmp(sValue, "0x", 2) == 0)
			return static_cast<uintptr_t>(strtoull(sValue, nullptr, 16));
		return Memory::FindPattern("client.dll", sValue);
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

	// Универсальный паттерн L4D2 x86: mov [reg*4 + g_pClientMode], eax; call ...
	const uintptr_t uClientModeInstr = Memory::FindPattern("client.dll", "89 04 B5 ? ? ? ? E8");
	S::ClientModePtr = uClientModeInstr
		? *reinterpret_cast<uintptr_t*>(uClientModeInstr + 3)
		: Parse(ReadKey(sIni.c_str(), "ClientModePtr").c_str());

	const std::string sDevice = ReadKey(sIni.c_str(), "DevicePtr");
	if (!sDevice.empty())
		S::DevicePtr = Parse(sDevice.c_str());
	else
	{
		const uintptr_t uDevInstr = Memory::FindPattern("shaderapidx9.dll", "A1 ? ? ? ? 8B 08 6A 03");
		S::DevicePtr = uDevInstr ? uDevInstr + 1 : 0;
	}

	const uintptr_t uStart = Memory::FindPattern("vguimatsurface.dll", "33 C5 50 8D 45 F4 64 A3 ? ? ? ? 8B F9 80 3D");
	S::StartDrawing = uStart ? uStart - 0x1B : 0;
	const uintptr_t uFinish = Memory::FindPattern("vguimatsurface.dll", "51 56 A1 ? ? ? ? 33 C5 50 8D 45 F4 64 A3 ? ? ? ? 6A");
	S::FinishDrawing = uFinish ? uFinish - 0x11 : 0;
}
