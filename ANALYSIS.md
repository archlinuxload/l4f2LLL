# Разбор `l4dx86_[unknowncheats.me]_.dll`

Исходный файл: `L4D2\l4dx86_base.dll` (x86 / Win32, 313 344 байта, 5 секций, без исходников, автор `@space785`, unknowncheats.me).
SHA256: `FC5625237F287F59A2D9D5CD4B9202E861F1CB46F9A76BF2D14272BAAFA0397D`.

## Что внутри (по строкам .rdata)

**Меню (ImGui, вкладки):** `Legit`, `Rage`, `Visuals`, `Misc`, `Aimbot`, `Settings`, `Config`, `MainMenu`, `Indicators`, `Radar`, `Colors Editor (WIP)`.

**Функции:**
- Aimbot: `Enabled`, `Auto`, `Head Only`, `Hitbox`, `Shotgun Mode`, `Smooth X/Y`, `Accuracy`, `No-Recoil`, `No-Spread`, `Position Adjustment`, `FOV Circle`, `Target`, `Priority Special`, `Hitscan`, `Ignore Team`, `Ignore Idle Witch`, `Silent Aim`, `Perfect Silent Aim`, `Auto Shove`, `Auto Melee`, `Prediction Fix`, keybind `LegitAimKey`;
- Triggerbot: `Triggerbot`, `Delay`, `Aim At Head`, `Aim At Body`;
- Hack vs Hack: `Fake Up`, `Fake Down`, `Fake Zero`, `Pitch`, `Backwards`, `Real Yaw`, `Desync Yaw`;
- Visuals: `Player ESP` (Name, Box, Distance, Health, HealthBar, Weapons, Ammo, Witch Rage Bar, Lines), `World ESP`, `Show names`, `Chams` (Player, Hand, XQZ, Model, Wireframe), `No Visual Recoil`, `FOV Changer`, `Player FOV`, `Viewmodel FOV`, `Aspect Ratio`;
- Misc/Movement: `Bunny Hop`, `SpeedHack`, `Air Stuck`, `Fake Lag (Choking)`, `Chat Spam`, `Advertise`, `Chat Jammer`, `Remove Vomit`, `Remove Fog`, `Full Bright`, `Thirdperson`;
- Exploits/Automation: `Invisible Jockey`, `Lag Exploit`, `Name Stealer`, `Reset Name`, `Server Lagger`, `No Fall Damage`, `Auto Pistol`, `Instant Weapon Switch`, `Instant Revive`, `Anti Smoker`, `Reach Smoker`;
- Защита от SMAC: `SMAC anti-cheat is installed!`, `No anti-cheat detected!`, `SMAC MODE IS DISABLED!`, `SMAC Mode`.

**Конфиги:** `C:\L4D2space\legit.ini`, `rage.ini`, `hvh.ini`, `imgui.ini`. Ключи в INI: `ENABLEAIMLEGIT`, `LegitAimKey`, `LegitAimHitbox`, `LegitAimHitboxMode`, `LegitShotgunMode`, `LEGITNORECOIL`, `LEGITNOSPREAD`, `LEGITAIMFOV`, `LEGITSMOOTHYAW`, `LegitLagComp`, `LegitIGNOREWITCH`, `LegitIgnoreTeam`, `LegitbHitscanMode`, `Legitpriorityspecial`, `LegitAutoShove`, `LegitAutoShoveFov`, `triggerbody`, `NoRecoil`, `NoSpread`, `EspToggle`, `EspShowTeam`, `EspDanger`, `EspName`, `EspBox`, `EspHealth`, `ESPHEALTH2`, `ESPWEAPON`, `ESPWEAPONSPAWN`, `ESPWEAPONSAMMO`, `ESPWITCHRAGEBAR`, `EspChams`, `CHAMSMATERIAL`, `CHAMSMATERIALHAND`, `NoVisRecoil`, `HealthBarESP`, `ColorPickerESP`, `ColorPickerChams`, `AccuracySpeed`, `chamscolor*`, `handchamscolor*`, `ChamsINFECTED`, `ChamsSURVIVOR`, `Handwpnchams`, `wpnchams`, `ChamsHands`, `CHAMSXQZ`, `SpeedhackVal`, `SpeedhackKey`.

**Сетевые таблицы / netvars (из `client.dll`):**
`DT_BaseEntity`, `DT_BasePlayer`, `DT_TerrorPlayer`, `DT_BaseCombatCharacter`, `DT_BaseAnimating`, `DT_BaseCombatWeapon`, `DT_Witch`, `DT_Infected`, `DT_WeaponSpawn`;
`m_vecOrigin`, `m_vecViewOffset[0]`, `m_vecVelocity[0]`, `m_vecPunchAngle`, `m_iHealth`, `m_iMaxHealth`, `m_iTeamNum`, `m_fFlags`, `m_nTickBase`, `m_hActiveWeapon`, `m_lifeState`, `m_isGhost`, `m_isIncapacitated`, `m_nSequence`, `m_rage`, `m_iClip1`, `m_flNextPrimaryAttack`, `m_flSimulationTime`, `m_flFallVelocity`, `m_isHangingFromTongue`, `m_usSolidFlags`, `m_mobRush`, `m_weaponID`, `m_vecMins`, `m_vecMaxs`.

**Консольные переменные / строки:**
`cl_updaterate`, `cl_interp_ratio`, `cl_interp`, `fov_desired`, `z_gun_vertical_punch`, `cl_viewbob`, `cl_viewmodelfovsurvivor`, `r_aspectratio`, `fog_override`, `fog_enable`, `mat_fullbright`, `z_view_distance`, `sv_showdebugtracers`, `deadflag`, `SharedRandomFloat`, `CTerrorGun::FireBullet HorizSpread`, `CTerrorGun::FireBullet VertSpread`, `models/infected`, `models/w_models/weapons`, `models/v_models`.

**Зависимости:** `KERNEL32`, `USER32`, `SHELL32`, `MSVCP140`, `VCRUNTIME140`, `IMM32`, `XINPUT1_3`.PDB-путь сборки: `C:\Users\void\Documents\xyz\cheats\l4d2 - UC\compiled\l4d2-x86.pdb`.

## Что сделано дальше

На основе этого разбора создан чистый проект **`SvarogL4D2/`** (Win32/x86, ImGui + MinHook):
- добавлены только базовые, рабочие функции: **Aimbot, Triggerbot, ESP (игроки/ведьма/оружие), No Visual Recoil, Bunny Hop, SpeedHack, FOV/Aspect, Config**;
- убраны сомнительные «эксплойты» и спам из исходной DLL (Lag Exploit, Server Lagger, Name Stealer, Chat Spam, SMAC-обход и т.п.);
- netvars ищутся **динамически через ClientClass/RecvTable** (без хардкода оффсетов), поэтому исходный `.dll` для работы не используется;
- адреса движковых функций выносятся в `src/Signatures.h` и должны быть заполнены под конкретную сборку L4D2 (бинарники игры сейчас отсутствуют в `D:\SteamLibrary\steamapps\common\Left 4 Dead 2`).
