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
	int iReturnCode = 0;
	return pFn(sName, &iReturnCode);
}

bool Interfaces::Init()
{
	I::Client = Find("client.dll", "VClient017");
	I::Engine = Find("engine.dll", "VEngineClient013");
	I::EntityList = Find("client.dll", "VClientEntityList003");
	I::CVar = Find("vstdlib.dll", "VEngineCvar007");
	I::Panel = Find("vgui2.dll", "VGUI_Panel009");

	if (auto pDevice = static_cast<IDirect3DDevice9**>(Memory::GetExport("shaderapidx9.dll", "g_pD3DDevice")))
		I::Device = *pDevice;
	else if (S::DevicePtr)
		I::Device = *reinterpret_cast<IDirect3DDevice9**>(S::DevicePtr);

	return I::Client && I::Engine && I::EntityList;
}
