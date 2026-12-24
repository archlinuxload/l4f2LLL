#include "Core.h"

static DWORD WINAPI MainThread(LPVOID hModule)
{
	g_Core.Load();
	g_Core.Loop();
	g_Core.Unload();
	FreeLibraryAndExitThread(static_cast<HMODULE>(hModule), 0);
	return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID)
{
	if (fdwReason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hinstDLL);
		if (HANDLE hThread = CreateThread(nullptr, 0, MainThread, hinstDLL, 0, nullptr))
			CloseHandle(hThread);
	}
	return TRUE;
}
