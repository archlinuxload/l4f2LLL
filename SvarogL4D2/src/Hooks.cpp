#include "Hooks.h"
#include "Interfaces.h"
#include "Signatures.h"
#include "Menu.h"

namespace
{
	using PresentFn = HRESULT(__stdcall*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
	using CreateMoveFn = void(__stdcall*)(void*, int, float, bool);
	using PaintTraverseFn = void(__stdcall*)(void*, unsigned int, bool, bool);

	PresentFn oPresent = nullptr;
	CreateMoveFn oCreateMove = nullptr;
	PaintTraverseFn oPaintTraverse = nullptr;

	WNDPROC oWndProc = nullptr;
	HWND hGameWindow = nullptr;
	bool bImGuiInit = false;

	HRESULT __stdcall HookedPresent(IDirect3DDevice9* pDevice, const RECT* pSrc, const RECT* pDst,
		HWND hWnd, const RGNDATA* pDirty)
	{
		if (!bImGuiInit)
		{
			ImGui::CreateContext();
			ImGui::StyleColorsDark();
			ImGui_ImplWin32_Init(hGameWindow ? hGameWindow : FindWindowA("Valve001", nullptr));
			ImGui_ImplDX9_Init(pDevice);
			bImGuiInit = true;
		}

		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		Menu::Render();
		Features::Paint();
		ImGui::EndFrame();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());

		return oPresent(pDevice, pSrc, pDst, hWnd, pDirty);
	}

	void __stdcall HookedCreateMove(void* pThis, int iSequence, float flFrametime, bool bActive)
	{
		// Для полного функционала здесь нужно получить CUserCmd* через IInput::GetUserCmd(iSequence).
		// Паттерн CreateMove и индекс GetUserCmd задаются в signatures.ini / Signatures.h.
		return oCreateMove(pThis, iSequence, flFrametime, bActive);
	}

	void __stdcall HookedPaintTraverse(void* pThis, unsigned int uPanel, bool bForceRepaint, bool bAllowForce)
	{
		oPaintTraverse(pThis, uPanel, bForceRepaint, bAllowForce);
		Features::ApplyConVars();
	}

	LRESULT __stdcall HookedWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		if (Menu::IsOpen())
		{
			ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
			if (ImGui::GetIO().WantTextInput)
				return 1;
		}
		return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);
	}

	template <typename T>
	bool Hook(void* pTarget, void* pDetour, T& pOriginal)
	{
		if (!pTarget)
			return false;
		if (MH_CreateHook(pTarget, pDetour, reinterpret_cast<void**>(&pOriginal)) != MH_OK)
			return false;
		return true;
	}
}

bool Hooks::Init()
{
	if (MH_Initialize() != MH_OK)
		return false;

	hGameWindow = FindWindowA("Valve001", nullptr);
	if (hGameWindow)
		oWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(hGameWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(HookedWndProc)));

	if (I::Device)
		Hook(static_cast<void**>(Memory::GetVTable(I::Device))[17], reinterpret_cast<void*>(&HookedPresent), oPresent);
	if (S::CreateMove)
		Hook(reinterpret_cast<void*>(S::CreateMove), reinterpret_cast<void*>(&HookedCreateMove), oCreateMove);
	if (S::PaintTraverse)
		Hook(reinterpret_cast<void*>(S::PaintTraverse), reinterpret_cast<void*>(&HookedPaintTraverse), oPaintTraverse);

	return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
}

void Hooks::Unload()
{
	if (bImGuiInit)
	{
		ImGui_ImplDX9_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
		bImGuiInit = false;
	}
	if (hGameWindow && oWndProc)
		SetWindowLongPtrA(hGameWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(oWndProc));
	MH_Uninitialize();
}
