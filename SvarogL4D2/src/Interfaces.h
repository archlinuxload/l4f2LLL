#pragma once
#include "Common.h"
#include "Memory.h"

namespace I
{
	inline void* Client = nullptr;     // VClient017
	inline void* Engine = nullptr;     // VEngineClient013
	inline void* EntityList = nullptr; // VClientEntityList003
	inline void* CVar = nullptr;       // VEngineCvar007
	inline void* Panel = nullptr;      // VGUI_Panel009
	inline IDirect3DDevice9* Device = nullptr;
}

namespace Interfaces
{
	bool Init();
	void* Find(const char* sModule, const char* sName);
}

template <typename Ret, typename... Args>
inline Ret CallVTable(void* pObject, int iIndex, Args... args)
{
	using Fn = Ret(__stdcall*)(void*, Args...);
	auto pTable = static_cast<void**>(Memory::GetVTable(pObject)); // объявлено в Memory.h
	return reinterpret_cast<Fn>(pTable[iIndex])(pObject, args...);
}
