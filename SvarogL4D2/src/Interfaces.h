#pragma once
#include "Common.h"
#include "Memory.h"

namespace I
{
	inline void* Client = nullptr;           // VClient016 (fallback VClient017)
	inline void* Engine = nullptr;           // VEngineClient013
	inline void* EntityList = nullptr;       // VClientEntityList003
	inline void* EngineVGui = nullptr;       // VEngineVGui001
	inline void* DebugOverlay = nullptr;     // VDebugOverlay003
	inline void* Surface = nullptr;          // VGUI_Surface031 (vguimatsurface.dll)
	inline void* CVar = nullptr;             // VEngineCvar007
	inline void* ClientMode = nullptr;       // из паттерна client.dll
	inline IDirect3DDevice9* Device = nullptr; // опционально, для ImGui-меню
}

// Индексы vtable под L4D2 x86 (проверено по публичным L4D2-базам).
namespace VTable
{
	constexpr int GetAllClasses       = 7;   // IBaseClientDLL
	constexpr int GetScreenWidth      = 57;  // IBaseClientDLL
	constexpr int GetScreenHeight     = 58;  // IBaseClientDLL
	constexpr int GetClientEntity     = 3;   // IClientEntityList (было 5 — краш)
	constexpr int GetLocalPlayer      = 12;  // IEngineClient
	constexpr int GetViewAngles       = 19;  // IEngineClient
	constexpr int SetViewAngles       = 20;  // IEngineClient
	constexpr int ScreenPosition      = 11;  // IVDebugOverlay (Vector3, Vector3&)
	constexpr int Paint               = 14;  // IEngineVGui (int mode)
	constexpr int ClientModeCreateMove = 27; // IClientMode (float, CUserCmd*) -> bool
	constexpr int DrawSetColor        = 10;  // IVGuiSurface (int r,g,b,a)
	constexpr int DrawFilledRect      = 12;
	constexpr int DrawOutlinedRect    = 14;
	constexpr int DrawLine            = 15;
	constexpr int DrawSetTextFont     = 17;
	constexpr int DrawSetTextColor    = 18;
	constexpr int DrawSetTextPos      = 20;
	constexpr int DrawPrintText       = 22;
	constexpr int CreateFont          = 63;
	constexpr int SetFontGlyphSet     = 64;
}

namespace Interfaces
{
	bool Init();
	void* Find(const char* sModule, const char* sName);
}

// x86 __thiscall: first arg (pObject) in ECX, остальные на стеке —
// именно так вызываются виртуальные методы Source-интерфейсов.
template <typename Ret, typename... Args>
inline Ret CallVTable(void* pObject, int iIndex, Args... args)
{
	using Fn = Ret(__thiscall*)(void*, Args...);
	auto pTable = static_cast<void**>(Memory::GetVTable(pObject));
	return reinterpret_cast<Fn>(pTable[iIndex])(pObject, args...);
}
