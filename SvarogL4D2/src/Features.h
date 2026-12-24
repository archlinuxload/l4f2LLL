#pragma once
#include "Common.h"

constexpr int IN_ATTACK  = 1 << 0;
constexpr int IN_JUMP    = 1 << 1;
constexpr int IN_ATTACK2 = 1 << 11;
constexpr int PAINT_UIPANELS = 1 << 0;

struct CUserCmd
{
	int command_number = 0;
	int tick_count = 0;
	QAngle viewangles = {};
	float forwardmove = 0.f, sidemove = 0.f, upmove = 0.f;
	int buttons = 0;
	unsigned char impulse = 0;
	int weaponselect = 0, weaponsubtype = 0;
	int random_seed = 0;
};

namespace Features
{
	void CreateMove(CUserCmd* pCmd);
	void Paint(int iMode);
	void HandleKeys();
	bool WorldToScreen(const Vec3& vWorld, float& flX, float& flY);
}
