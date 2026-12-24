#include "Hooks.h"
#include "Interfaces.h"
#include "Signatures.h"
#include "Menu.h"

namespace
{
	using CreateMoveFn  = bool (__fastcall*)(void*, void*, float, CUserCmd*);
	using PaintFn       = void (__fastcall*)(void*, void*, int);
	using PresentFn     = HRESULT(__stdcall*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
	using DrawFn        = void (__thiscall*)(void*);

	CreateMoveFn oCreateMove = nullptr;
	PaintFn oPaint = nullptr;
	PresentFn oPresent = nullptr;
	DrawFn oStartDrawing = nullptr, oFinishDrawing = nullptr;

	WNDPROC oWndProc = nullptr;
	HWND hGameWindow = nullptr;
	bool bImGuiInit = false;

	void __fastcall HookedStartDrawing(void* pThis, void*) { oStartDrawing(pThis); }
	void __fastcall HookedFinishDrawing(void* pThis, void*) { oFinishDrawing(pThis); }

	bool __fastcall HookedCreateMove(void* pThis, void* pEdx, float flFrametime, CUserCmd* pCmd)
	{
		const bool bResult = oCreateMove(pThis, pEdx, flFrametime, pCmd);
		Features::CreateMove(pCmd);
		return bResult;
	}

	void __fastcall HookedPaint(void* pThis, void* pEdx, int iMode)
	{
		oPaint(pThis, pEdx, iMode);
		if (!(iMode & PAINT_UIPANELS))
			return;

		Features::HandleKeys();
		if (oStartDrawing) oStartDrawing(I::Surface);
		Features::Paint(iMode);
		if (oFinishDrawing) oFinishDrawing(I::Surface);
	}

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
		ImGui::EndFrame();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
		return oPresent(pDevice, pSrc, pDst, hWnd, pDirty);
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
		return MH_CreateHook(pTarget, pDetour, reinterpret_cast<void**>(&pOriginal)) == MH_OK;
	}
}

bool Hooks::Init()
{
	if (MH_Initialize() != MH_OK)
		return false;

	hGameWindow = FindWindowA("Valve001", nullptr);
	if (hGameWindow)
		oWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(hGameWindow, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(HookedWndProc)));

	if (S::StartDrawing)
		Hook(reinterpret_cast<void*>(S::StartDrawing), reinterpret_cast<void*>(&HookedStartDrawing), oStartDrawing);
	if (S::FinishDrawing)
		Hook(reinterpret_cast<void*>(S::FinishDrawing), reinterpret_cast<void*>(&HookedFinishDrawing), oFinishDrawing);

	// Универсальные хуки через vtable интерфейсов (без паттернов):
	if (I::ClientMode)
		Hook(static_cast<void**>(Memory::GetVTable(I::ClientMode))[VTable::ClientModeCreateMove],
			reinterpret_cast<void*>(&HookedCreateMove), oCreateMove);
	if (I::EngineVGui)
		Hook(static_cast<void**>(Memory::GetVTable(I::EngineVGui))[VTable::Paint],
			reinterpret_cast<void*>(&HookedPaint), oPaint);

	// Опциональный ImGui-менюхук на Present, если найден устройство D3D9.
	if (I::Device)
		Hook(static_cast<void**>(Memory::GetVTable(I::Device))[17],
			reinterpret_cast<void*>(&HookedPresent), oPresent);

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
