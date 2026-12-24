#pragma once
#include "Common.h"

namespace Memory
{
	uintptr_t FindPattern(const char* sModule, const char* sPattern);
	uintptr_t RelativeToAbsolute(uintptr_t uAddr);
	void* GetExport(const char* sModule, const char* sName);
	void* GetVTable(void* pObject);
}
