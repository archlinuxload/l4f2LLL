#pragma once
#include "Common.h"

// Паттерны под конкретную сборку L4D2 кладутся в SvarogL4D2\signatures.ini
// рядом с left4dead2.exe. Если паттерн не задан, соответствующий хук не ставится.
namespace S
{
	inline uintptr_t CreateMove = 0;      // client.dll: IBaseClientDLL::CreateMove
	inline uintptr_t PaintTraverse = 0;   // vgui2.dll: IPanel::PaintTraverse
	inline uintptr_t ViewMatrix = 0;      // engine.dll: адрес float[4][4] матрицы вида
	inline uintptr_t DevicePtr = 0;       // shaderapidx9.dll: адрес указателя на IDirect3DDevice9
	inline uintptr_t GetClientClasses = 0;// client.dll: GetAllClientClasses / список ClientClass

	// Индексы vtable под L4D2 (Win32); при необходимости поправить после проверки в IDA/x64dbg.
	constexpr int kCreateMoveIndex = 21;
	constexpr int kPaintTraverseIndex = 41;
	constexpr int kGetClientEntityIndex = 5;
	constexpr int kFindVarIndex = 13;
	constexpr int kGetLocalPlayerIndex = 12;
	constexpr int kGetViewAnglesIndex = 12;
	constexpr int kSetViewAnglesIndex = 13;

	void Load();
	std::string FolderPath();
}
