#pragma once
#include "Common.h"
#include <unordered_map>

// Оффсеты сетевых переменных грузятся из SvarogL4D2\netvars.ini
// (ключ вида "DT_BaseEntity::m_vecOrigin=0x84"). Пока оффсет = 0, фича его не использует.
namespace N
{
	void Load();
	uint32_t Get(const char* sTable, const char* sProp);
	bool Ready();
}
