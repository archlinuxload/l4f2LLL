#pragma once
#include "Common.h"

class Core
{
public:
	void Load();
	void Loop();
	void Unload();
	bool ShouldUnload() const { return m_bUnload; }

private:
	bool m_bUnload = false;
};

inline Core g_Core;
