#pragma once
#include "Common.h"

constexpr int IN_ATTACK = 1 << 0;
constexpr int IN_JUMP   = 1 << 1;
constexpr int IN_ATTACK2 = 1 << 11;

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
	void CreateMove(CUserCmd* pCmd, bool bSendPacket);
	void Paint();
	void ApplyConVars();
	bool WorldToScreen(const Vec3& vWorld, ImVec2& vOut);
	void FindTarget(Vec3& vHead, Vec3& vOrigin, int& iIndex, float& flBestFov);
}
