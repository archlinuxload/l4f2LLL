#include "Core.h"
#include "Interfaces.h"
#include "Signatures.h"
#include "NetVars.h"
#include "Variables.h"
#include "Hooks.h"
#include <Psapi.h>

namespace
{
	void Log(const std::string& sText)
	{
		const std::string sPath = S::FolderPath() + "\\load.log";
		std::ofstream f(sPath, std::ios::app);
		f << sText << "\n";
		OutputDebugStringA(sText.c_str());
		OutputDebugStringA("\n");
	}

	std::string ProcessName()
	{
		char sBuf[MAX_PATH] = {};
		HANDLE hProc = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
		if (hProc)
		{
			GetModuleBaseNameA(hProc, nullptr, sBuf, sizeof(sBuf));
			CloseHandle(hProc);
		}
		return sBuf;
	}
}

void Core::Load()
{
	if (_stricmp(ProcessName().c_str(), "left4dead2.exe") != 0)
	{
		m_bUnload = true;
		return;
	}

	for (int i = 0; i < 120; i++)
	{
		if (GetModuleHandleA("client.dll") && GetModuleHandleA("engine.dll")
			&& GetModuleHandleA("vgui2.dll") && GetModuleHandleA("shaderapidx9.dll"))
			break;
		Sleep(500);
	}

	S::Load();
	Interfaces::Init();
	N::Load();
	Config::Load();

	Log("SvarogL4D2 load:");
	Log(std::string("  client=") + (I::Client ? "ok" : "missing"));
	Log(std::string("  engine=") + (I::Engine ? "ok" : "missing"));
	Log(std::string("  device=") + (I::Device ? "ok" : "missing"));
	Log(std::string("  clientmode=") + (I::ClientMode ? "ok" : "missing"));
	Log(std::string("  netvars(auto)=") + (N::Ready() ? "ok" : "failed"));
	Log(std::string("  hooks=") + (Hooks::Init() ? "ok" : "failed"));
}

void Core::Loop()
{
	while (!m_bUnload)
	{
		if (GetAsyncKeyState(VK_F11) & 0x8000)
			break;
		Sleep(15);
	}
}

void Core::Unload()
{
	Config::Save();
	Hooks::Unload();
}
