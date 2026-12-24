#include "Hooks.h"
#include "Interfaces.h"
#include "Signatures.h"

namespace
{
	using CreateMoveFn = bool (__fastcall*)(void*, void*, float, CUserCmd*);
	using PaintFn      = void (__fastcall*)(void*, void*, int);
	using DrawFn       = void (__thiscall*)(void*);

	CreateMoveFn oCreateMove = nullptr;
	PaintFn oPaint = nullptr;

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
		if (S::StartDrawing)
			reinterpret_cast<DrawFn>(S::StartDrawing)(I::Surface);
		Features::Paint(iMode);
		if (S::FinishDrawing)
			reinterpret_cast<DrawFn>(S::FinishDrawing)(I::Surface);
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

	// Только два проверенных vtable-хука: clientmode и enginevgui.
	if (I::ClientMode)
		Hook(static_cast<void**>(Memory::GetVTable(I::ClientMode))[VTable::ClientModeCreateMove],
			reinterpret_cast<void*>(&HookedCreateMove), oCreateMove);
	if (I::EngineVGui)
		Hook(static_cast<void**>(Memory::GetVTable(I::EngineVGui))[VTable::Paint],
			reinterpret_cast<void*>(&HookedPaint), oPaint);

	return MH_EnableHook(MH_ALL_HOOKS) == MH_OK;
}

void Hooks::Unload()
{
	MH_Uninitialize();
}
