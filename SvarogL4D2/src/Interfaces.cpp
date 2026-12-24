#include "Interfaces.h"
#include "Signatures.h"

namespace
{
	using CreateInterfaceFn = void* (__stdcall*)(const char*, int*);
}

void* Interfaces::Find(const char* sModule, const char* sName)
{
	const auto pFn = reinterpret_cast<CreateInterfaceFn>(Memory::GetExport(sModule, "CreateInterface"));
	if (!pFn)
		return nullptr;
	int iCode = 0;
	return pFn(sName, &iCode);
}

bool Interfaces::Init()
{
	I::Client = Find("client.dll", "VClient016");
	if (!I::Client)
		I::Client = Find("client.dll", "VClient017");
	I::Engine = Find("engine.dll", "VEngineClient013");
	I::EntityList = Find("client.dll", "VClientEntityList003");
	I::EngineVGui = Find("engine.dll", "VEngineVGui001");
	I::DebugOverlay = Find("engine.dll", "VDebugOverlay003");
	I::Surface = Find("vguimatsurface.dll", "VGUI_Surface031");
	I::CVar = Find("vstdlib.dll", "VEngineCvar007");

	if (S::ClientModePtr)
		I::ClientMode = *reinterpret_cast<void**>(S::ClientModePtr);
	if (S::DevicePtr)
		I::Device = *reinterpret_cast<IDirect3DDevice9**>(S::DevicePtr);
	else if (auto pExport = static_cast<IDirect3DDevice9**>(Memory::GetExport("shaderapidx9.dll", "g_pD3DDevice")))
		I::Device = *pExport;

	return I::Client && I::Engine && I::EntityList && I::EngineVGui && I::DebugOverlay && I::Surface;
}
