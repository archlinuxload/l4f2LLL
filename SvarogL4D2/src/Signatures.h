#pragma once
#include "Common.h"

namespace S
{
	// Автоматически находится по паттерну client.dll ("89 04 B5 ? ? ? ? E8"):
	// адрес глобальной переменной, хранящей указатель на IClientMode.
	inline uintptr_t ClientModePtr = 0;
	// Опционально: адрес указателя на IDirect3DDevice9 (для ImGui-меню).
	inline uintptr_t DevicePtr = 0;
	inline uintptr_t StartDrawing = 0;
	inline uintptr_t FinishDrawing = 0;

	void Load();
	std::string FolderPath();
}
