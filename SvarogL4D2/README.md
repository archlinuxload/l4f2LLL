# SvarogL4D2 (универсальный)

**Win32 (x86) internal DLL** для **Left 4 Dead 2**: универсальный **бхоп**, **аим** и **WH/ESP**, работающие через интерфейсы движка и автоматический поиск сетевых переменных — **без ручной правки оффсетов под версию игры**.

## Как работает универсальность

- **Netvars** ищутся автоматически: `IBaseClientDLL::GetAllClasses()` → обход `ClientClass`/`RecvTable` с рекурсивным суммированием `m_Offset`. Никаких захардкоженных адресов; при желании `netvars.ini` может переопределить конкретный оффсет.
- **Бхоп + аим** ставятся на виртуальный метод `IClientMode::CreateMove` (индекс 27), чей указатель находится по одному проверенному паттерну `client.dll` (`89 04 B5 ? ? ? ? E8`). В `CUserCmd*` приходят реальные кнопки и углы.
- **WH/ESP** рисуется в `IEngineVGui::Paint` (индекс 14) через `IMatSystemSurface`, а проекция world→screen берётся из `IVDebugOverlay::ScreenPosition` (индекс 11) — **матрица вида и D3D9-устройство не нужны**.
- ImGui-меню включается опционально, если находится `IDirect3DDevice9`.

## Функции

- **BHOP** (универсальный, по флагу `FL_ONGROUND` из netvars) — `F1`;
- **AIM** (FOV по экрану, smooth/silent, head/body, ignore team, aim on key) — `F2`;
- **WH/ESP** (бокс, имя, здоровье, дистанция, ярость ведьмы) — `F3`;
- **Triggerbot** (радиус вокруг прицела) и **No Visual Recoil**;
- меню на **INSERT**, настройки сохраняются в `SvarogL4D2\config.ini`, выгрузка по **F11**.

## Сборка

VS2022 (`v143`, C++20, Win32): открыть `SvarogL4D2.sln` → Build Release|Win32 → `bin\SvarogL4D2.dll`. CI проверяет сборку через GitHub Actions.

## Запуск

1. В папке L4D2 должны быть бинарники (`left4dead2.exe`, `bin\client.dll`, `bin\engine.dll`, `bin\vgui2.dll`, `bin\shaderapidx9.dll`); при отсутствии — `steam://validate/550`.
2. Ввести `SvarogL4D2.dll` в процесс `left4dead2.exe` любым Win32-инжектором.
3. В игре: `F1` — бхоп, `F2` — аим, `F3` — WH, `INSERT` — статус/меню.
4. Проверить `SvarogL4D2\load.log`: `clientmode=ok netvars(auto)=ok hooks=ok`.

Папка `config_template\` опциональна: содержит шаблоны `config.ini`, `signatures.ini`, `netvars.ini` для ручной переопределённой настройки.
