# RISCVVR — интерактивно VR ръководство за RISC-V микроархитектура

*Interactive VR guide to the single-cycle RISC-V datapath, built in Unreal Engine 5.7.4.*

Практическа част към дипломна работа (КСТ, бакалавър, 2026) — Андон Станимиров Андонов.

## Какво прави проектът

Single-cycle RISC-V датапат е изграден като 3D модел във виртуална реалност. От менюто на VR контролера потребителят избира тип инструкция: **R-Type, Load, Store, Branch**. След избора:

- блоковете и частите от жиците, нужни за тази инструкция, се **издигат** (+40 cm по Z) и **светят** в цвят, специфичен за операцията;
- върху стената се изписва името и кратко описание на операцията;
- бутонът **Back** връща датапата в изходно състояние.

Има и главно меню (`L_MainMenu`) с видео фон, бутони **Start** и **Quit**.

## Изисквания

| | |
|---|---|
| Unreal Engine | 5.7.4 |
| Платформа | Windows 11 |
| Компилатор | Visual Studio 2022 (workload „Game development with C++“, MSVC v143 + Windows SDK) |
| VR | Oculus Rift S / Meta, през OpenXR |
| Git | Git + **Git LFS** (ресурсите `.uasset`, `.umap`, `.mp4` са в LFS) |

## Как да го стартираш

```bash
git lfs install
git clone https://github.com/Andoniss/RISCVVR.git
cd RISCVVR
```

1. Щракни с десен бутон на `RISCVVR.uproject` → **Generate Visual Studio project files**.
2. Отвори `RISCVVR.uproject`. Ако редакторът поиска компилиране на модула, потвърди (или направи Build от VS2022, при затворен редактор).
3. Включи VR устройството (OpenXR runtime да е активен) и пусни **VR Preview**.
4. Картите:
   - `L_MainMenu` — главно меню (начална карта);
   - `VRTemplateMap` — самата датапата.

## Управление

- Лазер от двата контролера (Widget Interaction) за натискане на бутоните в менюто.
- Бутон **B** — отваря/затваря менюто с операциите.
- Бутон за избор (Trigger) — клик върху бутон от менюто.
- Телепорт за придвижване.

## Архитектура

Данни и състояние са в C++, визуалните ефекти — в Blueprint.

**C++ (`Source/RISCVVR`)**
- `DatapathTypes.h` — `EInstructionType` и структура `FInstructionPath` (тип инструкция, активни компоненти и жици, цвят, текст).
- `ADatapathComponentActor` — един блок/жица; има `ComponentID` и `SetActivated(...)`, който вика Blueprint събитието `OnActivatedChanged`.
- `ADatapathManager` — при старт регистрира всички компоненти по `ComponentID`; `PlayInstructionPath(Type)` чете реда от таблицата и активира нужните компоненти; `ResetDatapath()` ги изключва.

**Данни**
- `DT_InstructionPaths` (Data Table по `FInstructionPath`) — кои компоненти са активни за коя инструкция. Имената в таблицата трябва да съвпадат точно (case-sensitive) с `ComponentID`.

**Blueprint**
- `BP_DatapathComponent` — динамичен материал (`EmissiveColor`, `EmissiveStrength`), Timeline `LiftTimeline` (0,5 s) за издигането.
- `BP_DatapathManager` — извежда текста на стената и цвета му (`OnPathInfoReady`, `ClearInfo`).
- `WBP_Menu` — бутони R-Type / Load / Store / Branch / Back / Exit.
- `WBP_MainMenu` — Start (отваря `VRTemplateMap`) и Quit.
- `BP_XRPawn` — Enhanced Input, Widget Interaction върху двата контролера, мерник (reticle) при посочване на 3D меню.

## Известни особености

- 3D менюто работи само ако Widget компонентът има колизия **3D Widget = Block**.
- Предупрежденията за NavMesh/lighting rebuild и „overlapping UVs“ са безобидни.
- В `L_MainMenu` може да излиза `Accessed None` от `WBP_Menu` (там няма manager).

## Структура на хранилището

```
Config/      настройки на проекта
Content/     карти, Blueprint-и, материали, таблици
Source/      C++ модул RISCVVR
RISCVVR.uproject
main_menu_shaders_loop.mp4   видео фон на главното меню
```

`Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/` се генерират локално и не са в хранилището.

## Blueprint схеми

### BP_DatapathComponent
Активиране (цвят на светене, издигане/спускане чрез Timeline):

![OnActivatedChanged](docs/bp_component_activated.png)

Инициализация (динамичен материал, начална позиция, етикет от `ComponentID`):

![BeginPlay](docs/bp_component_beginplay.png)

### BP_DatapathManager
Показване на името на операцията и цвета ѝ на стената:

![OnPathInfoReady](docs/bp_manager_pathinfo.png)

Нулиране на текста:

![ClearInfo](docs/bp_manager_clearinfo.png)

### Менюта
Главно меню (Start / Quit):

![WBP_MainMenu](docs/wbp_mainmenu.png)

Меню с операциите (R-Type, Load, Store, Branch, Back):

![WBP_Menu бутони](docs/wbp_menu_buttons.png)

Бутон за връщане към главното меню:

![ExitButton](docs/wbp_menu_exit.png)

### BP_XRPawn
Клик с двата контролера (Press / Release Pointer Key):

![Input](docs/bp_xrpawn_click.png)

Мерник (reticle) при посочване на 3D меню:

![Reticle](docs/bp_xrpawn_reticle.png)

## Автор

Андон Станимиров Андонов — дипломна работа, 2026.
