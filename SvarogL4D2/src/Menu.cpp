#include "Menu.h"
#include "Variables.h"

namespace
{
	bool g_bOpen = false;
	bool g_bLastKey = false;
	int g_iTab = 0;

	ImVec4 Accent() { return { 1.f, 0.59f, 0.16f, 1.f }; }
	ImVec4 Bg() { return { 0.06f, 0.07f, 0.09f, 0.95f }; }

	void Toggle(bool& bVar, const char* sLabel)
	{
		ImGui::Checkbox(sLabel, &bVar);
	}
}

bool Menu::IsOpen()
{
	return g_bOpen;
}

void Menu::Render()
{
	const bool bKey = GetAsyncKeyState(Vars.MenuKey) & 0x8000;
	if (bKey && !g_bLastKey)
		g_bOpen = !g_bOpen;
	g_bLastKey = bKey;

	if (!g_bOpen)
		return;

	ImGui::SetNextWindowSize({ 560.f, 440.f }, ImGuiCond_FirstUseEver);
	ImGui::Begin("SvarogL4D2", &g_bOpen, ImGuiWindowFlags_NoCollapse);

	ImGui::PushStyleColor(ImGuiCol_Button, Accent());
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, { 1.f, 0.68f, 0.28f, 1.f });
	const char* aTabs[] = { "AIMBOT", "VISUALS", "MISC", "CONFIG" };
	for (int i = 0; i < 4; i++)
	{
		if (i) ImGui::SameLine();
		if (ImGui::Button(aTabs[i], { 130.f, 28.f }))
			g_iTab = i;
	}
	ImGui::PopStyleColor(2);
	ImGui::Separator();

	if (g_iTab == 0)
	{
		Toggle(Vars.bAimbot, "Aimbot");
		Toggle(Vars.bAimOnKey, "Aim on key");
		Toggle(Vars.bHeadOnly, "Head only");
		Toggle(Vars.bSilent, "Silent aim");
		Toggle(Vars.bIgnoreTeam, "Ignore team");
		ImGui::SliderFloat("FOV (px)", &Vars.AimFov, 2.f, 90.f);
		ImGui::SliderFloat("Smooth", &Vars.AimSmooth, 0.f, 10.f);
		ImGui::Separator();
		Toggle(Vars.bTriggerbot, "Triggerbot");
		ImGui::SliderInt("Trigger delay (ms)", &Vars.TriggerDelay, 0, 250);
		ImGui::SliderFloat("Trigger radius (px)", &Vars.TriggerRadius, 2.f, 40.f);
		Toggle(Vars.bNoRecoil, "No recoil");
	}
	else if (g_iTab == 1)
	{
		Toggle(Vars.bESP, "Enable ESP");
		Toggle(Vars.bESPBox, "Box ESP");
		Toggle(Vars.bESPName, "Name ESP");
		Toggle(Vars.bESPHealth, "Health bar ESP");
		Toggle(Vars.bESPDistance, "Distance ESP");
		Toggle(Vars.bESPWitchRage, "Witch rage ESP");
		Toggle(Vars.bShowTeam, "Show team");
		ImGui::ColorEdit4("Box color", &Vars.BoxColor.r);
		ImGui::Separator();
		Toggle(Vars.bNoVisualRecoil, "No visual recoil");
		ImGui::SliderFloat("Player FOV", &Vars.PlayerFov, 60.f, 120.f);
		ImGui::SliderFloat("Viewmodel FOV", &Vars.ViewmodelFov, 40.f, 100.f);
		ImGui::SliderFloat("Aspect ratio", &Vars.AspectRatio, 0.f, 2.f);
	}
	else if (g_iTab == 2)
	{
		Toggle(Vars.bBhop, "Bunny hop");
		Toggle(Vars.bSpeedHack, "SpeedHack");
		ImGui::SliderFloat("Speed multiplier", &Vars.SpeedValue, 1.f, 3.f);
		ImGui::TextUnformatted("Menu key: INSERT (default)");
	}
	else
	{
		if (ImGui::Button("Save config", { 140.f, 30.f }))
			Config::Save();
		ImGui::SameLine();
		if (ImGui::Button("Load config", { 140.f, 30.f }))
			Config::Load();
		ImGui::TextUnformatted("Config file: SvarogL4D2\\config.ini");
		ImGui::TextUnformatted("Patterns: SvarogL4D2\\signatures.ini");
		ImGui::TextUnformatted("Offsets: SvarogL4D2\\netvars.ini");
	}

	ImGui::End();
}
