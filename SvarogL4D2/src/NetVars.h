#pragma once
#include "Common.h"
#include <unordered_map>

// Оффсеты сетевых переменных находятся АВТОМАТИЧЕСКИ через GetAllClasses()/RecvTable
// (универсально для любых сборок L4D2 x86). Файл netvars.ini может переопределить их вручную.
namespace N
{
	void Load();
	uint32_t Get(const char* sTable, const char* sProp);
	bool Ready();
}
