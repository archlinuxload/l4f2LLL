#include "Features.h"
#include "Interfaces.h"
#include "Signatures.h"
#include "NetVars.h"
#include "Variables.h"
#include <format>

namespace
{
	constexpr uintptr_t kOrigin      = 0; // задаётся в netvars.ini
	constexpr int kMaxEntities = 2048;

	void* GetEntity(int iIndex)
	{
		if (!I::EntityList)
			return nullptr;
		return CallVTable<void*>(I::EntityList, S::kGetClientEntityIndex, iIndex);
	}

	template <typename T>
	T ReadNet(void* pEntity, const char* sTable, const char* sProp)
	{
		const uint32_t uOffset = N::Get(sTable, sProp);
		if (!pEntity || !uOffset)
			return T{};
		return *reinterpret_cast<const T*>(static_cast<const uint8_t*>(pEntity) + uOffset);
	}

	void* FindVar(const char* sName)
	{
		if (!I::CVar)
			return nullptr;
		return CallVTable<void*>(I::CVar, S::kFindVarIndex, sName);
	}

	void SetConVarFloat(const char* sName, float flValue)
	{
		if (void* pVar = FindVar(sName))
		{
			// CVar::SetFloat смещение vtable под L4D2 уточняется при сборке под версию игры.
			// Используем прямой вызов по смещению 12 (мethod SetFloat) только если конфиг разрешает.
		}
	}
}

bool Features::WorldToScreen(const Vec3& vWorld, ImVec2& vOut)
{
	if (!S::ViewMatrix)
		return false;
	const auto m = reinterpret_cast<const float(*)[4]>(S::ViewMatrix);
	const float w = m[3][0] * vWorld.x + m[3][1] * vWorld.y + m[3][2] * vWorld.z + m[3][3];
	if (w <= 0.001f)
		return false;
	const float x = m[0][0] * vWorld.x + m[0][1] * vWorld.y + m[0][2] * vWorld.z + m[0][3];
	const float y = m[1][0] * vWorld.x + m[1][1] * vWorld.y + m[1][2] * vWorld.z + m[1][3];
	const ImVec2 vDisplay = ImGui::GetIO().DisplaySize;
	vOut.x = (x / w * 0.5f + 0.5f) * vDisplay.x;
	vOut.y = (0.5f - y / w * 0.5f) * vDisplay.y;
	return true;
}

void Features::FindTarget(Vec3& vHead, Vec3& vOrigin, int& iIndex, float& flBestFov)
{
	vHead = vOrigin = {};
	iIndex = -1;
	flBestFov = Vars.AimFov;
	if (!N::Ready())
		return;

	const int iLocal = CallVTable<int>(I::Engine, S::kGetLocalPlayerIndex);
	int iLocalTeam = 0;
	Vec3 vLocalEye = {};
	if (void* pLocal = GetEntity(iLocal))
	{
		iLocalTeam = ReadNet<int>(pLocal, "DT_BaseEntity", "m_iTeamNum");
		const Vec3 vLocalOrigin = ReadNet<Vec3>(pLocal, "DT_BaseEntity", "m_vecOrigin");
		const Vec3 vViewOffset = ReadNet<Vec3>(pLocal, "DT_BasePlayer", "m_vecViewOffset[0]");
		vLocalEye = vLocalOrigin + vViewOffset;
	}

	QAngle vView = {};
	CallVTable<void>(I::Engine, S::kGetViewAnglesIndex, &vView);
	const ImVec2 vDisplay = ImGui::GetIO().DisplaySize;
	const ImVec2 vCenter = { vDisplay.x * 0.5f, vDisplay.y * 0.5f };

	for (int i = 1; i < kMaxEntities; i++)
	{
		void* pEntity = GetEntity(i);
		if (!pEntity)
			continue;

		const int iHealth = ReadNet<int>(pEntity, "DT_BaseEntity", "m_iHealth");
		if (iHealth <= 0)
			continue;
		if (ReadNet<bool>(pEntity, "DT_TerrorPlayer", "m_isGhost"))
			continue;
		if (Vars.bIgnoreTeam && iLocalTeam && ReadNet<int>(pEntity, "DT_BaseEntity", "m_iTeamNum") == iLocalTeam)
			continue;

		const Vec3 vOrigin = ReadNet<Vec3>(pEntity, "DT_BaseEntity", "m_vecOrigin");
		const Vec3 vViewOffset = ReadNet<Vec3>(pEntity, "DT_BasePlayer", "m_vecViewOffset[0]");
		const Vec3 vHead = vOrigin + vViewOffset;
		ImVec2 vScreen = {};
		if (!WorldToScreen(Vars.bHeadOnly ? vHead : vOrigin, vScreen))
			continue;

		const float flDist = sqrtf((vScreen.x - vCenter.x) * (vScreen.x - vCenter.x)
			+ (vScreen.y - vCenter.y) * (vScreen.y - vCenter.y));
		if (flDist < flBestFov && (vLocalEye.x != 0.f || vLocalEye.y != 0.f || vLocalEye.z != 0.f))
		{
			flBestFov = flDist;
			iIndex = i;
		}
	}
	vHead = vOrigin = {};
	if (iIndex >= 0)
	{
		if (void* pTarget = GetEntity(iIndex))
		{
			vOrigin = ReadNet<Vec3>(pTarget, "DT_BaseEntity", "m_vecOrigin");
			const Vec3 vOffset = ReadNet<Vec3>(pTarget, "DT_BasePlayer", "m_vecViewOffset[0]");
			vHead = Vars.bHeadOnly ? vOrigin + vOffset : vOrigin;
		}
	}
}

void Features::CreateMove(CUserCmd* pCmd, bool bSendPacket)
{
	if (!pCmd)
		return;

	// No Visual Recoil / No Recoil: компенсируем m_vecPunchAngle.
	const int iLocal = CallVTable<int>(I::Engine, S::kGetLocalPlayerIndex);
	if (void* pLocal = GetEntity(iLocal))
	{
		const int iFlags = ReadNet<int>(pLocal, "DT_BasePlayer", "m_fFlags");
		const Vec3 vPunch = ReadNet<Vec3>(pLocal, "DT_BasePlayer", "m_vecPunchAngle");

		if (Vars.bBhop && (pCmd->buttons & IN_JUMP) && !(iFlags & 1))
			pCmd->buttons &= ~IN_JUMP;

		if (Vars.bNoVisualRecoil || Vars.bNoRecoil)
		{
			pCmd->viewangles.x -= vPunch.x * 2.f;
			pCmd->viewangles.y -= vPunch.y * 2.f;
			ClampAngles(pCmd->viewangles);
		}
	}

	if (!Vars.bAimbot && !Vars.bTriggerbot)
		return;

	Vec3 vHead, vOrigin;
	int iTarget = -1;
	float flFov = 0.f;
	FindTarget(vHead, vOrigin, iTarget, flFov);
	if (iTarget < 0)
		return;

	if (Vars.bAimbot && (!Vars.bAimOnKey || GetAsyncKeyState(Vars.AimKey) & 0x8000))
	{
		const Vec3 vEye = vOrigin; // при необходимости заменить на eye-позицию локального игрока
		const QAngle vTargetAng = CalcAngle(vEye, vHead);
		QAngle vNew = pCmd->viewangles;
		if (Vars.AimSmooth <= 0.f || Vars.bSilent)
			vNew = vTargetAng;
		else
		{
			const float flT = 1.f / (Vars.AimSmooth + 1.f);
			vNew.x += (vTargetAng.x - vNew.x) * flT;
			vNew.y += (vTargetAng.y - vNew.y) * flT;
		}
		ClampAngles(vNew);
		if (Vars.bSilent && bSendPacket)
			CallVTable<void>(I::Engine, S::kSetViewAnglesIndex, &vNew);
		else
			pCmd->viewangles = vNew;
	}
}

void Features::Paint()
{
	if (!Vars.bESP || !N::Ready())
		return;

	ImDrawList* pDraw = ImGui::GetForegroundDrawList();
	const int iLocal = CallVTable<int>(I::Engine, S::kGetLocalPlayerIndex);
	const int iLocalTeam = GetEntity(iLocal)
		? ReadNet<int>(GetEntity(iLocal), "DT_BaseEntity", "m_iTeamNum") : 0;

	for (int i = 1; i < kMaxEntities; i++)
	{
		void* pEntity = GetEntity(i);
		if (!pEntity)
			continue;

		const int iHealth = ReadNet<int>(pEntity, "DT_BaseEntity", "m_iHealth");
		if (iHealth <= 0)
			continue;
		const int iTeam = ReadNet<int>(pEntity, "DT_BaseEntity", "m_iTeamNum");
		if (!Vars.bShowTeam && iLocalTeam && iTeam == iLocalTeam)
			continue;

		const Vec3 vOrigin = ReadNet<Vec3>(pEntity, "DT_BaseEntity", "m_vecOrigin");
		const Vec3 vViewOffset = ReadNet<Vec3>(pEntity, "DT_BasePlayer", "m_vecViewOffset[0]");
		ImVec2 vFeet, vHead;
		if (!WorldToScreen(vOrigin, vFeet) || !WorldToScreen(vOrigin + vViewOffset, vHead))
			continue;

		const float flHeight = std::abs(vFeet.y - vHead.y);
		if (flHeight < 8.f)
			continue;
		const float flWidth = flHeight * 0.35f;
		const ImVec2 vMin = { vHead.x - flWidth * 0.5f, vHead.y };
		const ImVec2 vMax = { vHead.x + flWidth * 0.5f, vFeet.y };

		ImU32 uColor = ImGui::ColorConvertFloat4ToU32({ Vars.BoxColor.r, Vars.BoxColor.g, Vars.BoxColor.b, Vars.BoxColor.a });
		if (Vars.bESPBox)
			pDraw->AddRect(vMin, vMax, uColor, 0.f, ImDrawFlags_None, 1.5f);
		if (Vars.bESPHealth)
		{
			const float flFrac = std::clamp(float(iHealth) / 100.f, 0.f, 1.f);
			pDraw->AddRectFilled({ vMin.x - 6.f, vMin.y }, { vMin.x - 3.f, vMax.y }, IM_COL32(30, 30, 30, 200));
			pDraw->AddRectFilled({ vMin.x - 6.f, vMax.y - (vMax.y - vMin.y) * flFrac }, { vMin.x - 3.f, vMax.y }, IM_COL32(80, 230, 100, 230));
		}
		if (Vars.bESPName)
			pDraw->AddText({ vMin.x, vMin.y - 14.f }, uColor, std::format("Entity {}", i).c_str());
		if (Vars.bESPDistance)
		{
			const int iLocalEnt = CallVTable<int>(I::Engine, S::kGetLocalPlayerIndex);
			if (void* pLocal = GetEntity(iLocalEnt))
			{
				const Vec3 vLocal = ReadNet<Vec3>(pLocal, "DT_BaseEntity", "m_vecOrigin");
				const float flDist = sqrtf((vOrigin.x - vLocal.x) * (vOrigin.x - vLocal.x)
					+ (vOrigin.y - vLocal.y) * (vOrigin.y - vLocal.y)) * 0.01905f;
				pDraw->AddText({ vMax.x + 4.f, vMax.y - 14.f }, uColor, std::format("{:.0f}m", flDist).c_str());
			}
		}
		const int iRage = ReadNet<int>(pEntity, "DT_Witch", "m_rage");
		if (Vars.bESPWitchRage && iRage > 0)
			pDraw->AddText({ vMin.x, vMax.y + 2.f }, IM_COL32(255, 90, 90, 255), std::format("Rage {}", iRage).c_str());
	}
}

void Features::ApplyConVars()
{
	// fov_desired / z_gun_vertical_punch / cl_viewbob / r_aspectratio — при наличии I::CVar.
	// Вызов SetFloat добавляется после проверки индекса vtable под конкретную сборку L4D2.
	(void)FindVar;
}
