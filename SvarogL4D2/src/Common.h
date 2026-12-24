#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <d3d9.h>
#include <MinHook.h>

#include <imgui.h>
#include <imgui_impl_dx9.h>
#include <imgui_impl_win32.h>

#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

struct Vec3
{
	float x = 0.f, y = 0.f, z = 0.f;
	Vec3 operator+(const Vec3& o) const { return { x + o.x, y + o.y, z + o.z }; }
	Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
	Vec3 operator*(float f) const { return { x * f, y * f, z * f }; }
	float Length2D() const { return sqrtf(x * x + y * y); }
};

struct QAngle
{
	float x = 0.f, y = 0.f, z = 0.f;
};

// column-major, как float[16] в Source VMatrix
using VMatrix = float[4][4];

struct Color
{
	float r = 1.f, g = 0.59f, b = 0.16f, a = 1.f;
};

inline void ClampAngles(QAngle& a)
{
	a.x = std::clamp(a.x, -89.f, 89.f);
	while (a.y > 180.f) a.y -= 360.f;
	while (a.y < -180.f) a.y += 360.f;
	a.z = 0.f;
}

inline QAngle CalcAngle(const Vec3& vFrom, const Vec3& vTo)
{
	const Vec3 vDelta = vTo - vFrom;
	const float flDist = vDelta.Length2D();
	return { -atan2f(vDelta.z, flDist) * 57.2957795f, atan2f(vDelta.y, vDelta.x) * 57.2957795f, 0.f };
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
