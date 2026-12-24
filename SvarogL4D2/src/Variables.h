#pragma once
#include "Common.h"

struct Vars_t
{
	int MenuKey = VK_INSERT;
	int AimKey = VK_XBUTTON2;

	bool bAimbot = false;
	bool bAimOnKey = false;
	bool bHeadOnly = true;
	bool bSilent = false;
	bool bIgnoreTeam = true;
	float AimFov = 20.f;
	float AimSmooth = 0.f;

	bool bTriggerbot = false;
	int TriggerDelay = 40;
	float TriggerRadius = 14.f;

	bool bNoRecoil = false;
	bool bESP = true;
	bool bESPName = true;
	bool bESPBox = true;
	bool bESPHealth = true;
	bool bESPDistance = true;
	bool bESPWitchRage = true;
	bool bESPWeapons = false;
	bool bESPLines = false;
	bool bShowTeam = false;

	bool bNoVisualRecoil = true;
	bool bBhop = false;
	bool bSpeedHack = false;
	float SpeedValue = 1.5f;
	int SpeedKey = VK_SHIFT;

	float PlayerFov = 90.f;
	float ViewmodelFov = 70.f;
	float AspectRatio = 0.f;

	Color BoxColor = { 1.f, 0.59f, 0.16f, 1.f };
};

inline Vars_t Vars;

namespace Config
{
	void Load();
	void Save();
}
