#include "Variables.h"
#include "Signatures.h"

namespace
{
	std::string Path() { return S::FolderPath() + "\\config.ini"; }

	int GetInt(const char* sKey, int iDefault)
	{
		return GetPrivateProfileIntA("Settings", sKey, iDefault, Path().c_str());
	}

	float GetFloat(const char* sKey, float flDefault)
	{
		char sBuf[64] = {};
		GetPrivateProfileStringA("Settings", sKey, "", sBuf, sizeof(sBuf), Path().c_str());
		return sBuf[0] ? static_cast<float>(atof(sBuf)) : flDefault;
	}

	void PutInt(const char* sKey, int iVal)
	{
		WritePrivateProfileStringA("Settings", sKey, std::to_string(iVal).c_str(), Path().c_str());
	}

	void PutFloat(const char* sKey, float flVal)
	{
		WritePrivateProfileStringA("Settings", sKey, std::to_string(flVal).c_str(), Path().c_str());
	}
}

void Config::Load()
{
	Vars.MenuKey = GetInt("MenuKey", VK_INSERT);
	Vars.AimKey = GetInt("AimKey", VK_XBUTTON2);
	Vars.bAimbot = GetInt("Aimbot", 0) != 0;
	Vars.bAimOnKey = GetInt("AimOnKey", 0) != 0;
	Vars.bHeadOnly = GetInt("HeadOnly", 1) != 0;
	Vars.bSilent = GetInt("Silent", 0) != 0;
	Vars.bIgnoreTeam = GetInt("IgnoreTeam", 1) != 0;
	Vars.AimFov = GetFloat("AimFov", 20.f);
	Vars.AimSmooth = GetFloat("AimSmooth", 0.f);
	Vars.bTriggerbot = GetInt("Triggerbot", 0) != 0;
	Vars.TriggerDelay = GetInt("TriggerDelay", 40);
	Vars.TriggerRadius = GetFloat("TriggerRadius", 14.f);
	Vars.bNoRecoil = GetInt("NoRecoil", 0) != 0;
	Vars.bESP = GetInt("ESP", 1) != 0;
	Vars.bESPName = GetInt("ESPName", 1) != 0;
	Vars.bESPBox = GetInt("ESPBox", 1) != 0;
	Vars.bESPHealth = GetInt("ESPHealth", 1) != 0;
	Vars.bESPDistance = GetInt("ESPDistance", 1) != 0;
	Vars.bESPWitchRage = GetInt("ESPWitchRage", 1) != 0;
	Vars.bESPWeapons = GetInt("ESPWeapons", 0) != 0;
	Vars.bESPLines = GetInt("ESPLines", 0) != 0;
	Vars.bShowTeam = GetInt("ShowTeam", 0) != 0;
	Vars.bNoVisualRecoil = GetInt("NoVisualRecoil", 1) != 0;
	Vars.bBhop = GetInt("Bhop", 0) != 0;
	Vars.bSpeedHack = GetInt("SpeedHack", 0) != 0;
	Vars.SpeedValue = GetFloat("SpeedValue", 1.5f);
	Vars.SpeedKey = GetInt("SpeedKey", VK_SHIFT);
	Vars.PlayerFov = GetFloat("PlayerFov", 90.f);
	Vars.ViewmodelFov = GetFloat("ViewmodelFov", 70.f);
	Vars.AspectRatio = GetFloat("AspectRatio", 0.f);
}

void Config::Save()
{
	PutInt("MenuKey", Vars.MenuKey);
	PutInt("AimKey", Vars.AimKey);
	PutInt("Aimbot", Vars.bAimbot);
	PutInt("AimOnKey", Vars.bAimOnKey);
	PutInt("HeadOnly", Vars.bHeadOnly);
	PutInt("Silent", Vars.bSilent);
	PutInt("IgnoreTeam", Vars.bIgnoreTeam);
	PutFloat("AimFov", Vars.AimFov);
	PutFloat("AimSmooth", Vars.AimSmooth);
	PutInt("Triggerbot", Vars.bTriggerbot);
	PutInt("TriggerDelay", Vars.TriggerDelay);
	PutFloat("TriggerRadius", Vars.TriggerRadius);
	PutInt("NoRecoil", Vars.bNoRecoil);
	PutInt("ESP", Vars.bESP);
	PutInt("ESPName", Vars.bESPName);
	PutInt("ESPBox", Vars.bESPBox);
	PutInt("ESPHealth", Vars.bESPHealth);
	PutInt("ESPDistance", Vars.bESPDistance);
	PutInt("ESPWitchRage", Vars.bESPWitchRage);
	PutInt("ESPWeapons", Vars.bESPWeapons);
	PutInt("ESPLines", Vars.bESPLines);
	PutInt("ShowTeam", Vars.bShowTeam);
	PutInt("NoVisualRecoil", Vars.bNoVisualRecoil);
	PutInt("Bhop", Vars.bBhop);
	PutInt("SpeedHack", Vars.bSpeedHack);
	PutFloat("SpeedValue", Vars.SpeedValue);
	PutInt("SpeedKey", Vars.SpeedKey);
	PutFloat("PlayerFov", Vars.PlayerFov);
	PutFloat("ViewmodelFov", Vars.ViewmodelFov);
	PutFloat("AspectRatio", Vars.AspectRatio);
}
