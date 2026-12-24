#include "Features.h"
#include "Interfaces.h"
#include "NetVars.h"
#include "Variables.h"
#include <format>

namespace
{
	constexpr int kMaxEntities = 2048;
	unsigned long g_hFont = 0;

	void* GetEntity(int iIndex)
	{
		return I::EntityList
			? CallVTable<void*>(I::EntityList, VTable::GetClientEntity, iIndex)
			: nullptr;
	}

	template <typename T>
	T ReadNet(void* pEntity, const char* sTable, const char* sProp)
	{
		const uint32_t uOffset = N::Get(sTable, sProp);
		if (!pEntity || !uOffset || uOffset > 0x10000)
			return T{};
		return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(pEntity) + uOffset);
	}

	void SetColor(int r, int g, int b, int a)
	{
		CallVTable<void>(I::Surface, VTable::DrawSetColor, r, g, b, a);
	}

	void DrawOutlinedRect(int x0, int y0, int x1, int y1)
	{
		CallVTable<void>(I::Surface, VTable::DrawOutlinedRect, x0, y0, x1, y1);
	}

	void DrawFilledRect(int x0, int y0, int x1, int y1)
	{
		CallVTable<void>(I::Surface, VTable::DrawFilledRect, x0, y0, x1, y1);
	}

	void DrawLine(int x0, int y0, int x1, int y1)
	{
		CallVTable<void>(I::Surface, VTable::DrawLine, x0, y0, x1, y1);
	}

	void DrawSurfaceText(int x, int y, const char* sText, int r, int g, int b, int a)
	{
		if (!g_hFont)
		{
			g_hFont = static_cast<unsigned long>(CallVTable<unsigned long>(I::Surface, VTable::CreateFont));
			CallVTable<bool>(I::Surface, VTable::SetFontGlyphSet, g_hFont, "Arial", 12, 500, 0, 0, 0x200, 0, 0);
		}
		wchar_t wBuf[256] = {};
		MultiByteToWideChar(CP_UTF8, 0, sText, -1, wBuf, 256);
		CallVTable<void>(I::Surface, VTable::DrawSetTextFont, g_hFont);
		CallVTable<void>(I::Surface, VTable::DrawSetTextColor, r, g, b, a);
		CallVTable<void>(I::Surface, VTable::DrawSetTextPos, x, y);
		CallVTable<void>(I::Surface, VTable::DrawPrintText, wBuf, static_cast<int>(wcslen(wBuf)));
	}
}

bool Features::WorldToScreen(const Vec3& vWorld, float& flX, float& flY)
{
	if (!I::DebugOverlay)
		return false;
	Vec3 vScreen = {};
	const int iRes = CallVTable<int>(I::DebugOverlay, VTable::ScreenPosition, &vWorld, &vScreen);
	if (!iRes || vScreen.z <= 0.f)
		return false;
	flX = vScreen.x;
	flY = vScreen.y;
	return std::isfinite(flX) && std::isfinite(flY);
}

void Features::HandleKeys()
{
	// Быстрые переключатели без меню: F1 бхоп, F2 аим, F3 WH.
	static bool aLast[3] = {};
	static const int aKeys[3] = { VK_F1, VK_F2, VK_F3 };
	bool* aVars[3] = { &Vars.bBhop, &Vars.bAimbot, &Vars.bESP };
	for (int i = 0; i < 3; i++)
	{
		const bool bDown = (GetAsyncKeyState(aKeys[i]) & 0x8000) != 0;
		if (bDown && !aLast[i])
		{
			*aVars[i] = !*aVars[i];
			Config::Save();
		}
		aLast[i] = bDown;
	}
}

void Features::CreateMove(CUserCmd* pCmd)
{
	if (!pCmd || !pCmd->command_number || !I::Engine || !I::Client)
		return;

	const int iLocal = CallVTable<int>(I::Engine, VTable::GetLocalPlayer);
	void* pLocal = GetEntity(iLocal);
	if (!pLocal)
		return;

	const int iHealth = ReadNet<int>(pLocal, "DT_BaseEntity", "m_iHealth");
	if (iHealth <= 0)
		return;

	const int iFlags = ReadNet<int>(pLocal, "DT_BasePlayer", "m_fFlags");
	const Vec3 vPunch = ReadNet<Vec3>(pLocal, "DT_BasePlayer", "m_vecPunchAngle");

	// Универсальный бхоп: не отпускаем прыжок в воздухе.
	if (Vars.bBhop && (pCmd->buttons & IN_JUMP) && !(iFlags & 1))
		pCmd->buttons &= ~IN_JUMP;

	// No Visual Recoil / No Recoil.
	if (Vars.bNoVisualRecoil || Vars.bNoRecoil)
	{
		pCmd->viewangles.x -= vPunch.x * 2.f;
		pCmd->viewangles.y -= vPunch.y * 2.f;
		ClampAngles(pCmd->viewangles);
	}

	if (!Vars.bAimbot && !Vars.bTriggerbot)
		return;

	const int iScreenW = CallVTable<int>(I::Client, VTable::GetScreenWidth);
	const int iScreenH = CallVTable<int>(I::Client, VTable::GetScreenHeight);
	const float flCenterX = iScreenW * 0.5f, flCenterY = iScreenH * 0.5f;
	const int iLocalTeam = ReadNet<int>(pLocal, "DT_BaseEntity", "m_iTeamNum");
	const Vec3 vLocalOrigin = ReadNet<Vec3>(pLocal, "DT_BaseEntity", "m_vecOrigin");
	const Vec3 vLocalView = ReadNet<Vec3>(pLocal, "DT_BasePlayer", "m_vecViewOffset[0]");
	const Vec3 vLocalEye = vLocalOrigin + vLocalView;

	float flBest = Vars.AimFov;
	Vec3 vBestHead = {}, vBestOrigin = {};
	for (int i = 1; i < kMaxEntities; i++)
	{
		void* pEnt = GetEntity(i);
		if (!pEnt || pEnt == pLocal)
			continue;
		if (ReadNet<int>(pEnt, "DT_BaseEntity", "m_iHealth") <= 0)
			continue;
		if (ReadNet<bool>(pEnt, "DT_TerrorPlayer", "m_isGhost"))
			continue;
		if (Vars.bIgnoreTeam && iLocalTeam && ReadNet<int>(pEnt, "DT_BaseEntity", "m_iTeamNum") == iLocalTeam)
			continue;

		const Vec3 vOrigin = ReadNet<Vec3>(pEnt, "DT_BaseEntity", "m_vecOrigin");
		const Vec3 vView = ReadNet<Vec3>(pEnt, "DT_BasePlayer", "m_vecViewOffset[0]");
		const Vec3 vHead = Vars.bHeadOnly ? vOrigin + vView : vOrigin;
		float flX = 0.f, flY = 0.f;
		if (!WorldToScreen(vHead, flX, flY))
			continue;

		const float flDist = sqrtf((flX - flCenterX) * (flX - flCenterX) + (flY - flCenterY) * (flY - flCenterY));
		if (flDist < flBest)
		{
			flBest = flDist;
			vBestHead = vHead;
			vBestOrigin = vOrigin;
		}
	}

	if (vBestOrigin.x == 0.f && vBestOrigin.y == 0.f && vBestOrigin.z == 0.f)
		return;

	if (Vars.bTriggerbot && flBest <= Vars.TriggerRadius)
		pCmd->buttons |= IN_ATTACK;

	if (Vars.bAimbot && (!Vars.bAimOnKey || GetAsyncKeyState(Vars.AimKey) & 0x8000))
	{
		const QAngle vTarget = CalcAngle(vLocalEye, vBestHead);
		QAngle vNew = pCmd->viewangles;
		if (Vars.AimSmooth <= 0.f || Vars.bSilent)
			vNew = vTarget;
		else
		{
			const float flT = 1.f / (Vars.AimSmooth + 1.f);
			vNew.x += (vTarget.x - vNew.x) * flT;
			vNew.y += (vTarget.y - vNew.y) * flT;
		}
		ClampAngles(vNew);
		if (Vars.bSilent)
			CallVTable<void>(I::Engine, VTable::SetViewAngles, &vNew);
		else
			pCmd->viewangles = vNew;
	}
}

void Features::Paint(int iMode)
{
	if (!(iMode & PAINT_UIPANELS))
		return;

	const int iScreenW = CallVTable<int>(I::Client, VTable::GetScreenWidth);
	const int iScreenH = CallVTable<int>(I::Client, VTable::GetScreenHeight);

	if (Vars.bESP && N::Ready())
	{
		const int iLocal = CallVTable<int>(I::Engine, VTable::GetLocalPlayer);
		const int iLocalTeam = GetEntity(iLocal)
			? ReadNet<int>(GetEntity(iLocal), "DT_BaseEntity", "m_iTeamNum") : 0;
		const Vec3 vLocal = GetEntity(iLocal)
			? ReadNet<Vec3>(GetEntity(iLocal), "DT_BaseEntity", "m_vecOrigin") : Vec3{};

		const int r = static_cast<int>(Vars.BoxColor.r * 255.f);
		const int g = static_cast<int>(Vars.BoxColor.g * 255.f);
		const int b = static_cast<int>(Vars.BoxColor.b * 255.f);

		for (int i = 1; i < kMaxEntities; i++)
		{
			void* pEnt = GetEntity(i);
			if (!pEnt || pEnt == GetEntity(iLocal))
				continue;
			const int iHealth = ReadNet<int>(pEnt, "DT_BaseEntity", "m_iHealth");
			if (iHealth <= 0)
				continue;
			const int iTeam = ReadNet<int>(pEnt, "DT_BaseEntity", "m_iTeamNum");
			if (!Vars.bShowTeam && iLocalTeam && iTeam == iLocalTeam)
				continue;

			const Vec3 vOrigin = ReadNet<Vec3>(pEnt, "DT_BaseEntity", "m_vecOrigin");
			const Vec3 vView = ReadNet<Vec3>(pEnt, "DT_BasePlayer", "m_vecViewOffset[0]");
			float flFeetX = 0.f, flFeetY = 0.f, flHeadX = 0.f, flHeadY = 0.f;
			if (!WorldToScreen(vOrigin, flFeetX, flFeetY) || !WorldToScreen(vOrigin + vView, flHeadX, flHeadY))
				continue;

			const float flH = std::abs(flFeetY - flHeadY);
			if (flH < 10.f)
				continue;
			const float flW = flH * 0.35f;
			const int x0 = static_cast<int>(flHeadX - flW * 0.5f);
			const int x1 = static_cast<int>(flHeadX + flW * 0.5f);
			const int y0 = static_cast<int>(flHeadY);
			const int y1 = static_cast<int>(flFeetY);

			SetColor(r, g, b, 255);
			if (Vars.bESPBox)
				DrawOutlinedRect(x0, y0, x1, y1);
			if (Vars.bESPName)
				DrawSurfaceText(x0, y0 - 14, std::format("Entity {}", i).c_str(), r, g, b, 255);
			if (Vars.bESPHealth)
			{
				const int iBar = y0 + static_cast<int>((y1 - y0) * (1.f - std::clamp(float(iHealth) / 100.f, 0.f, 1.f)));
				SetColor(30, 30, 30, 220); DrawFilledRect(x0 - 6, y0, x0 - 3, y1);
				SetColor(80, 230, 100, 240); DrawFilledRect(x0 - 6, iBar, x0 - 3, y1);
			}
			if (Vars.bESPDistance)
			{
				const float flMeters = sqrtf((vOrigin.x - vLocal.x) * (vOrigin.x - vLocal.x)
					+ (vOrigin.y - vLocal.y) * (vOrigin.y - vLocal.y)) * 0.01905f;
				DrawSurfaceText(x1 + 4, y1 - 14, std::format("{:.0f}m", flMeters).c_str(), r, g, b, 255);
			}
			const int iRage = ReadNet<int>(pEnt, "DT_Witch", "m_rage");
			if (Vars.bESPWitchRage && iRage > 0)
				DrawSurfaceText(x0, y1 + 2, std::format("Rage {}", iRage).c_str(), 255, 90, 90, 255);
		}
	}

	// Статус-строка и подсказка по управлению.
	const bool bOpen = GetAsyncKeyState(VK_INSERT) & 0x8000;
	DrawSurfaceText(8, 8, "SVAROGL4D2  [F1] BHOP  [F2] AIM  [F3] WH  [INSERT] MENU", 255, 160, 50, 230);
	if (bOpen)
	{
		SetColor(10, 12, 18, 220);
		DrawFilledRect(8, 26, 390, 120);
		SetColor(255, 150, 40, 255);
		DrawOutlinedRect(8, 26, 390, 120);
		DrawSurfaceText(16, 32, std::format("BHOP: {}   AIM: {}   WH: {}   TRIGGER: {}",
			Vars.bBhop ? "ON" : "OFF", Vars.bAimbot ? "ON" : "OFF",
			Vars.bESP ? "ON" : "OFF", Vars.bTriggerbot ? "ON" : "OFF").c_str(), 240, 240, 245, 255);
		DrawSurfaceText(16, 50, "F1 toggles bhop | F2 toggles aim | F3 toggles WH", 160, 170, 185, 255);
		DrawSurfaceText(16, 68, "Config: SvarogL4D2\\config.ini (saved automatically)", 160, 170, 185, 255);
		DrawSurfaceText(16, 86, std::format("Screen: {}x{}  Netvars: {}", iScreenW, iScreenH, N::Ready() ? "OK" : "FAIL").c_str(), 160, 170, 185, 255);
	}
}
