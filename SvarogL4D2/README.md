# SvarogL4D2

Чистый **Win32 (x86) internal DLL** для **Left 4 Dead 2**, написанный с нуля по разбору `l4dx86_[unknowncheats.me]_.dll` (см. `../ANALYSIS.md`). Никакого чужого бинарного кода внутри — свой ImGui + MinHook + исходники.

## Функции

- **Aimbot** (FOV, smooth, head/body, silent, aim on key, ignore team);
- **Triggerbot** (задержка);
- **ESP** (бокс, имя, здоровье, дистанция, ярость ведьмы) + настраиваемый цвет;
- **No Visual Recoil / No Recoil**, **Bunny Hop**, **SpeedHack**, FOV / Aspect;
- Меню на **INSERT**, конфиг `SvarogL4D2\config.ini` (Save/Load), выгрузка по **F11**.

Убраны сомнительные вещи из исходной DLL: Lag Exploit, Server Lagger, Name Stealer, Chat Spam, обход SMAC, Fake Lag и т.п.

## Сборка

Visual Studio 2022 (v143, C++20, Win32): открыть `SvarogL4D2.sln` → Build Release|Win32 → `bin\SvarogL4D2.dll`.
Проверка сборки в GitHub Actions (`msbuild SvarogL4D2.sln /p:Configuration=Release /p:Platform=Win32`).

## Подготовка под версию игры (обязательно!)

В установке L4D2 должны быть бинарники (`left4dead2.exe`, `bin\client.dll`, `bin\engine.dll`, `bin\vgui2.dll`, `bin\shaderapidx9.dll`); если их нет — `steam://validate/550`.

Скопируй `config_template\` в `<папка с left4dead2.exe>\SvarogL4D2\` и заполни:

1. **`netvars.ini`** — оффсеты entity из `client.dll` (можно снять через ReClass.NET / IDA / готовые оффсеты под свою версию). Пока оффсеты = 0, ESP/аимбот не читают память.
2. **`signatures.ini`** — паттерны (IDA-стиль) или абсолютные адреса:
   - `CreateMove` (`client.dll`),
   - `PaintTraverse` (`vgui2.dll`),
   - `ViewMatrix` (`engine.dll`, адрес `float[4][4]`),
   - `DevicePtr` (`shaderapidx9.dll`, адрес указателя на `IDirect3DDevice9`; если движок экспортирует `g_pD3DDevice`, необязательно),
   - `GetClientClasses` (`client.dll`, при желании для автопоиска netvars).

Если паттерн пустой — соответствующий хук просто не ставится, DLL не крашит игру. Статус инициализации пишется в `SvarogL4D2\load.log`.

## Загрузка

Internal-чит под Win32: ввести `SvarogL4D2.dll` в процесс `left4dead2.exe` любым стандартным Win32-инжектором (например, simple DLL injector / x64dbg / Manual Map). Без инжектора internal DLL в чужой процесс не попадёт.
