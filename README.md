# Kerosene-zh (fork) · v0.12.1-alpha-edit-1

<p align="center">
  <img src="https://github.com/user-attachments/assets/eb4a60bf-39e7-4843-a749-6da4acd803c0" alt="Kerosene.gg" width="55%">
</p>

<p align="center">
  <img src="https://github.com/user-attachments/assets/4e467427-6c80-4aa6-a0ea-96f444bb047e" alt="Kerosene menu: main menu, Player, Vehicle Mods, Vehicle Spawner and Menu Settings" width="100%">
</p>


<p align="center">
  <a href="https://www.youtube.com/watch?v=_8GTZNQ_laI"><b>▶ Watch the Kerosene 0.9.0 showcase</b></a>
</p>

A community fork of **[ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene)** focused on **Simplified Chinese**, a **Frequently Used** page, a **Remembered** page for the switches you turn on, and **Remember Mod Toggles**. Upstream remains the official project at [kerosene.gg](https://kerosene.gg).

Releases here are named `0.12.1-alpha-edit-N`: the base is the upstream release `0.12.1-alpha`, and `N` counts fork builds on that base (`edit-1` is the first). The git tag is `v0.12.1-alpha-edit-N`. When the fork moves to a new upstream release, the base changes and `N` starts again at 1. This keeps the fork aligned with the upstream version at a glance.

A story-mode menu for **GTA VI** (Xbox Series build **1.0.2.1**) running under **VIctory**, **foxhound**, **darner**,
**larp** (CNF, and its forks: GIMZZY's build, larp-amd, Nerr, MiniXS, LarpCity, bandaid), **Ocean Drive** or **Vodka**,
built on the **ViceHook** SDK. Offline only.

**[Download the latest release](https://github.com/woq/Kerosene-zh/releases/latest)** · [CI builds](https://github.com/woq/Kerosene-zh/actions) · [Upstream](https://kerosene.gg/download/) · [kerosene.gg](https://kerosene.gg) · **Source:** this fork on [GitHub](https://github.com/woq/Kerosene-zh), upstream at [ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene)

**Community:** [Discord](https://discord.gg/sDN7XhsYy7) · [Fluxer](https://fluxer.gg/FzUNNmdM) · [YouTube](https://www.youtube.com/@GetKerosene) · [X](https://x.com/KEROSENEGG)

## Kerosene-zh 本地修改清单（相对上游 0.12.1-alpha）

基线：上游 [ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene) `main`（0.12.1-alpha，合并提交 `0a9d20d`）。下表只列 **本 fork 独有或改动过的东西**；Vehicle Mods、手柄系统、WASD 菜单打开、darner 修复、新安装器/`update.bat`、MiniXS/bandaid 等都是上游原有功能，不在此列。合并前的旧 fork 代码备份在 `backup/zh-0.10.4-before-upstream-0.10.2` 分支。

| 修改 | 说明 | 文件 / 配置 |
|---|---|---|
| **默认简体中文** | 全新安装（`settings.ini` 无 `language`）默认 `zh-CN`；Menu Settings > Language 可切回 English (US) | `src/settings.cpp`、`src/i18n.cpp`、`src/core.h`（`Settings.language`） |
| **常用 / Frequently Used** | 主菜单第一页；只记十个最常用的一次性动作（治疗、立即维修等；开关、多步流程、Set/Add/Give/Apply 类不记），点按直接执行，**Clear List** 两次确认清空 | `src/frequent.cpp`、`Kerosene\frequent.txt`；接入点 `src/ui.cpp`、`src/main.cpp` |
| **记忆 / Remembered ＋ 记忆功能开关** | 主菜单第二页（常用下面）：列出记住的开关（开和关的都显示，关的标为关闭），选中翻转；关掉仍保留在列表里并标记为关闭，下次启动只恢复开着的、关着的保持关闭，再打开下次启动也恢复，**Clear List** 一次全部关闭并清空。列表按最近用过的排最前（开和关同一列表），总上限 15 条，超过就淘汰最久没用过的条目。打开过的开关记入 `Kerosene\remembered.txt`，开启「记忆功能开关」（默认开）后下次启动自动恢复（等玩家实体出现后才应用）；Player/Weapons/Vehicle 的开关状态另存 `settings.ini`（`player_*`、`weapons_*`、`spawn_*`、`vehicle_*`），关掉时 prefs 也存为关闭，两套一致；旧 prefs 首次自动迁入列表；旧版 `remembered.txt`（最久的在前、没有开/关标记）首次启动自动改排为最近用过的在前，并按 prefs 给 prefs 页条目标注开/关（其他页默认标开），标关的只保留显示不恢复；「关闭全部效果」和 Unload 同时清空记忆。**不记忆**：Noclip、Detached Freecam、Ghost Observer、First Person、菜单设置页的开关 | `src/remembered.cpp`、`Kerosene\remembered.txt`；钩子在 `src/ui.cpp` 的 `adjust()`；`src/settings.cpp`、`player.cpp`、`weapons.cpp`、`vehicles.cpp` 的 prefs 存取 |
| **传送到导航点快捷键** | 功能未删：「Teleport & Bookmarks → Teleport to Waypoint」菜单项及 `bookmarks::waypoint()` 还在；fork 新增全局快捷键 `waypoint_key`（主循环直达）。键位：全层默认 **Num .**（小键盘 Enter 左边的 `.` 键，9.10.3-zh 起；各层都没占用、菜单导航也不用它，此前 VIctory/darner 默认 F4、larp 系默认 Home/End/F9）。旧存档带 `waypoint_key=F4` 的在 larp 系自动迁回「auto」(Num .) 并通知。想改回 F4 或其他键：Menu Settings > Hotkeys 把「Teleport to Waypoint」设为想要的键（冲突时原自动键自动挪位并提示），或直接改 `settings.ini` 的 `waypoint_key`。`Num .` 也可作为任意快捷键在 Hotkeys 页选取（写入 `waypoint_key=Num .` 等）；无小键盘的键盘请在 Hotkeys 里绑一次常用键 | `src/bookmarks.cpp`、`src/main.cpp`、`src/ui.cpp`（热键表）、`src/settings.cpp`（迁移/保存） |
| **独立版本号 0.12.1-alpha-edit-N** | `0.12.1-alpha-edit-1` = 上游基线 0.12.1-alpha + 本 fork 在该基线上的第 1 次构建；N 在同一基线上累加，换上游基线时归 1，tag 为 `v0.12.1-alpha-edit-N`。旧 zh 版 0.10.1~0.10.4-alpha、9.10.2~9.10.5-zh 见 CHANGELOG | `src/version.h`、`CHANGELOG.md` |
| **GitHub Actions 发布** | 从上游 0.12.1-alpha 包拉取 ViceHook/loader，跑 `release.bat` 打两个安装包＋`SHA256SUMS`（`update.bat` 需要），tag `v*` 或手动 publish 触发 Release；`build.bat`/`release.bat` 在 CI 下不暂停 | `.github/workflows/build.yml` |
| **测试适配** | sim 默认场景预置 `language=en-US`（否则 fork 的默认中文会让英文标签导航全失效）；新增导航点键位与记忆记录断言，各层键位检查都在 sim 里 | `tests/sim/sim.cpp` |
| **文档与翻译补充** | 本清单、CHANGELOG 的 9.10.2-zh 条目、`docs/FEATURES.md`/`docs/DEVELOPING.md` 中的 `frequent.txt`/`remembered.txt` 说明、本地化新增字符串（记忆页、记忆功能开关等）的 en-US/zh-CN 条目 | `README.md`、`CHANGELOG.md`、`docs/`、`data/locales/*.ini` |

> 每次发布前请同步更新本表：新增 fork 修改就加一行，移除的功能就删一行，保证清单与代码一致。

| Your build | You download |
|---|---|
| **VIctory**, **foxhound**, **Ocean Drive**, **darner** | [`Kerosene-<version>-victory-darner.zip`](https://github.com/woq/Kerosene-zh/releases/latest) |
| **larp** (CNF) and its forks: GIMZZY's build, **larp-amd**, **Nerr**, **MiniXS**, LarpCity, **bandaid**; also **Vodka** | `Kerosene-<version>-larp.zip` from [this fork's releases](https://github.com/woq/Kerosene-zh/releases/latest) |

Not sure? Download either one and run `install.bat`: it finds your game and tells you if it's the wrong zip.

## New in 0.12.1

**Saved outfits keep what you put on with Wear by Hash.** A piece worn by its hash that isn't in the Wardrobe's own
lists (gloves, a balaclava, anything else the game has) was saved with the outfit but left off when you wore it again,
with "except 2 pieces the game wouldn't change". Now it goes back on with the rest, and outfits you saved with 0.12.0
work as they are. Picking such a piece in the Wardrobe also no longer says it's on when it isn't.

**Animal costumes are a set with their heads.** A suit's head now goes on in place of any mask, balaclava or hat,
switching costumes takes the old head off (or swaps it), and taking the suit off puts back what it replaced. Restore
Story Outfit no longer puts gloves or a haircut on you, and the NEW dot on Settings > Hotkeys no longer comes back after
every restart (Maksim1235678901's #172).

**Clear Wanted Level ends the chase and the heat in one press.** In a chase the police used to keep the crime and come
back, and the red heat stars stayed. Now the stars are held at 0 for a second so the police drop it, then the heat is
cleared, and the notification says what was cleared. From Syarx's #85.

**Wardrobe > Body Layers** (EXP). Every layer of Jason's or Lucia's body that isn't clothing (pubic and body hair,
brows, lashes, skin details) on its own row: select one to take it off, again to put it back, or Put All Back. What you
take off stays off, through changes of clothes, saved outfits and restarts. From Syarx's #66, the idea from worldsmith.

**Super Jump: Explosive Landing.** Land a super jump with an explosion at your feet, bigger the higher you jump, with a
ring of blasts from 8 m; you stay unhurt and on your feet. From Gamen0ut's #138, asked for in Randomx6hype's #126.

**Remove All Ammo works.** It empties every gun you carry (0 / 0, magazine included; throwables stay), and Refill All
Ammo fills them again. No ammo native lowers the ammo on 1.0.2.1, so it writes the game's own ammo records. From
Gamen0ut's #120 (#115).

**No Vehicle Ejection.** Stay on your motorcycle or bicycle in a crash, as rider or passenger (Player > Health &
Abilities). From TRYINGTHINGSYO's #161, first proposed by menger288 (#107).

**Addons can spawn things** (addon API 1.2): vehicles, peds and props through Kerosene's own spawner, without carrying
a copy of it. See [docs/ADDONS.md](docs/ADDONS.md). From Kyuhl's #102.

**简体中文 covers everything 0.12.0 added**: the Spooner, the Sandbox, Training Levels, Spawn by Hash and the rest, now
with Spooner > Controls and Ped Spawner's categories too. From ReSerendipity's #189. Spooner > Controls' camera rows are
now Fly Forward, Fly Back and so on (your keys are kept), and its key names read as on the key in every language.

**Polski.** Kerosene in Polish (Settings > Language > Polski), from An0th3r's #141: every menu text, with the game's
own Polish names for 6,263 clothing pieces, weapons, vehicles, places and animals, and the animations translated. An
animation search now finds the names as your language shows them, in every language.

**Weapons > Aim Assist.** Silent aim, off by default: your shots go to the person nearest your crosshair inside a
circle round it, wherever the gun points, as a bullet of your own weapon or as direct damage, at the head or chest.
Filters for who can be locked (people fighting you, also police and gangs, or anyone; never your bodyguards or anyone
in your car), a maximum distance, a line-of-sight check, and the circle and lock shown on screen. From selebate's #29.

**Linux: `bash install.sh` and `bash update.sh`.** Kerosene has always run under Wine and Proton; now the same two zips
install it there too. `install.sh` finds your layer's folder in your Wine prefixes (Steam, Lutris, Heroic, Bottles,
umu) and does everything install.bat does, and `update.sh` updates every copy, checked against the release's SHA-256.
From herabel's #42. In game, Kerosene turns off Wine's UseTakeFocus under Gamescope so the menu gets your keys and
clears its last picture there when it closes (To0wnn's #38), and tells you once what to do when Wayland hides the menu
(#22, #87). saucecode's #118 builds Kerosene on Linux (`make`).

**Also fixed:** Everyone Ignores You and Police Ignore You no longer let people spot you and start a fight
(justAnameIG's #207), and Auto Repair no longer makes the phone and hand jump in a parked car (TimxSan's #186).

## New in 0.12.0

- **Training Levels** (Player > Jason & Lucia): strength, cardio and focus for Jason and Lucia, with locks, Max Out
  Training, and max health and stamina that follow the level. From Daniel210191's #134, codeApe-7's #160 and Syarx's
  #100; asked for by EgoHeroic (#168).
- **Spooner:** place objects, vehicles and peds from a free camera, with an object browser and full controller
  support. By [Kyuhl](https://github.com/Kyuhl) (#106).
- **Sandbox:** 24 toys for the world around you: Tornado, Black Hole, Vehicle Gun, Super Punch, Ground Slam and more.
  By [Gamen0ut](https://github.com/Gamen0ut) (#174), asked for by Randomx6hype (#126).
- **Spawn by Hash:** any vehicle, ped, object, clothing piece, part or weapon by its hash or name; Ctrl+V pastes into
  every text box (Gamen0ut's #121).
- **Every piece NPCs wear, in the Wardrobe:** 10,001 pieces (police, SWAT and military gear, novelty masks, animal
  costumes), masks that stay on, and outfits that keep everything worn. Peds in 27 categories.
- **Restore Character (Failsafe):** a restore point that brings back an invisible Jason or Lucia when nothing else does
  (#149, discussion #140).
- **Swap Character**, and no more getting stuck as the other lead after Match Body.
- **BuckMe money you can spend** (#53): from realKarasu's #98 and Størm's #125.
- **Reset Kerosene:** every setting, and both characters, back as they were (#101).
- **No more walking on the spot** in the Spooner, the freecam, Ghost Observer and Noclip.

Every change, with credits, is in the [changelog](CHANGELOG.md).

## Install

1. Download the zip for your build (the table at the top) from [kerosene.gg/download](https://kerosene.gg/download/).
2. Extract it and double-click **`install.bat`**: **[1]** finds your game, or **[2]** drag in your emulator's .exe
   ([which one?](#which-exe-do-i-drag-in)). It backs up what it replaces, needs no admin rights and nothing from the
   internet.
3. Start the game and press the menu key:

| Emulator | Menu key |
|---|---|
| VIctory, foxhound, Ocean Drive | **F7** |
| darner | **F6** |
| larp, GIMZZY's build, larp-amd, LarpCity, MiniXS, bandaid, Vodka | **F4** |
| Nerr | **F5** |
| Any, on a pad | **RB + d-pad left** (R1 + left) |

### Which .exe do I drag in?

**1. Find it.** Start the game, press **Ctrl+Shift+Esc**, go to **Details** and find your emulator's .exe (the table
below says which one).

2. Download `Kerosene-<version>-victory-darner.zip` from [this fork's releases](https://github.com/woq/Kerosene-zh/releases/latest)
   (under larp / CNF, GIMZZY's build, larp-amd, Nerr, MiniXS or Vodka: `Kerosene-<version>-larp.zip`, see below).
3. Open your emulator's mods folder (paste the path into Explorer's address bar):
   - VIctory, foxhound or Ocean Drive: `%LOCALAPPDATA%\victory\mods` (Ocean Drive loads mods from there, not from its own folder)
   - darner: `%LOCALAPPDATA%\darner\mods`
4. Copy everything in the zip's `mods` folder into it, replacing files:
   - `ViceHook.dll`: ViceHook (the `larp-support` build, reports 0.3.2), the script hook Kerosene runs on
   - `Kerosene.asi`
   - the folder `Kerosene` (`banner.png`, the `.txt` lists, `pricedown\`, `themes\` and `locales\`)


<p align="center">
  <img src="https://github.com/user-attachments/assets/5c43d157-2083-472a-81ad-18f623a956c4" alt="Task Manager's Details tab with larp.exe selected" width="100%">
</p>

**2. Open its folder.** Right-click it and pick **Open file location**: a folder opens with the .exe selected. Leave
that folder open and close the game.

<p align="center">
  <img src="https://github.com/user-attachments/assets/2d5fd303-1e26-4acd-b3f0-8b48de2f9c75" alt="Right-click larp.exe, Open file location: its folder opens with larp.exe selected" width="100%">
</p>

**3. Drag it in.** Run `install.bat`, press **2**, drag that .exe onto the window and press **Enter**.
<p align="center">
  <img src="https://github.com/user-attachments/assets/3d3e0033-87cf-4ef2-8147-54eb56b41ba0" alt="install.bat: press 2, drag larp.exe in, press Enter" width="100%">
</p>

| Your build | Drag in | Zip |
|---|---|---|
| larp (CNF), GIMZZY's build, larp-amd, LarpCity, Nerr | `larp.exe` | larp |
| Vodka | `vodka.exe` | larp |
| bandaid | `bandaid.exe` | larp |
| MiniXS | `MiniXS.exe` | larp |
| VIctory | `victory.exe` | victory-darner |
| foxhound | `foxhound.exe` | victory-darner |
| Ocean Drive | `OceanDrive.exe` | victory-darner |
| darner | `darner.exe` | victory-darner |

Not a launcher (`vodka-launcher.exe`, `larp-launcher.exe`, `Nerr Launcher.exe`) and not the game's own .exe.

**Updating:** close the game and double-click **`update.bat`** (in the zip and in your `Kerosene` folder). It finds
every copy, checks the download against the release's SHA-256 list and keeps your settings. Installing by hand, per
emulator, uninstalling and troubleshooting: [release/INSTALL.txt](release/INSTALL.txt) (larp and its forks:
[release/INSTALL-larp.txt](release/INSTALL-larp.txt)), also in each zip. Keep only **one** copy of Kerosene in the mods
folder.

**Linux (Wine, Proton, Steam Deck):** the same two zips. Extract yours, open a terminal there and run
**`bash install.sh`** (and later **`bash update.sh`**): it finds the layer's folder in your Wine prefixes and asks
first, like install.bat. Menu black on Wayland? Play borderless (Alt+Enter) or add `PROTON_ENABLE_WAYLAND=1` to the
launch options. Under Gamescope Kerosene sets Wine's `UseTakeFocus=N` itself (restart once). The Linux section of
INSTALL.txt has the rest.

## Features

- **Player:** God Mode, health regeneration, armour, No Ragdoll, No Vehicle Ejection, Run Speed up to 5x, Super Jump (and Explosive Landing), Unlimited Focus,
  invisibility, wanted level (6 stars, lock), Heat, Criminal Profile, Training Levels and Relationship, Swap Character,
  Noclip, First Person, cash and BuckMe (with locks)
- **Model Changer:** become any of 2,540 peds in 27 categories (304 animals, with controls to attack, jump, call and fly), Wear Their
  Look, Play as / Copy Nearest NPC, Saved NPCs, Saved Character Looks, Restore Character (Failsafe)
- **Wardrobe:** the game's whole 6,311-piece catalog for Jason, Lucia and any ped, plus 10,001 NPC pieces (police,
  SWAT and military gear, novelty masks, animal costumes), outfits 1:1 that keep everything worn, Character Looks, Take
  Off Everything, Body Layers (EXP), Body Shape (EXP)
- **Weapons:** every weapon by name, infinite ammo, Remove All Ammo, Aim Assist (silent aim), explosive / incendiary rounds, one-hit kills, Loadouts
- **Vehicles:** all 327 models by their real names, every version and preset (police, taxi, lifeguard, special kits),
  a Mod Shop with every slot and part, Wheels & Tires, Saved Vehicles (1:1, up to 200), Brake Power, repair and
  performance, custom paint, nitrous, Police Siren, Auto Drive, Grip, Vehicle Jump, fuel and keys, no trackers
- **Spawner:** vehicles, peds and bodyguards that follow you and fight for you; Spawn by Hash: any vehicle, ped, object,
  clothing piece, vehicle part, weapon or preset by its hash or name (Ctrl+V pastes)
- **Teleport:** waypoint, undo, saved spots, 1,414 named places, coordinates; always lands on the ground
- **World:** time and every weather type, Clear Area, Reveal Map, traffic and ped density, riots, gravity
- **Director tools:** freecam, Ghost Observer, Clean Recording Mode, slow motion, speedometer, ESP and minimap blips,
  1,424 animations, NPC Inspector
- **Spooner:** place, drag, rotate, freeze and attach objects, vehicles and peds from a free camera (Spooner Mode has
  its own hotkey), an object browser in the camera with search, about 4,800 object names plus every vehicle and ped;
  every key can be changed, and it all works on a controller
- **Sandbox:** 24 toys: Tornado, Black Hole, Vehicle Gun, Super Punch, Ground Slam, Telekinesis, Shockwave, Force Field,
  Gravity Inverter, Car / Ped Rain, Meteor Shower, Earthquake, Low-Gravity Cars, Freeze / Gravity / Ragdoll / Money
  Guns, Ejector Seat, Dash, Fire Trail, Ignition Touch, Chain Explosions, Zombie Mode
- **Training Levels (game 1.0.2.1):** each character's strength, cardio and focus level, points and workouts, locks
  that hold between sessions, Max Out Training, and max health and stamina (+10 per level, as the game's workouts
  give). Save and reload after a strength change to see the new body.
- **Menu:** Remember Options, Key Bindings, hotkeys on keyboard or pad, 9 languages, custom themes, addons, Reset
  Kerosene (settings and characters back to how they were)

**Kerosene-zh additions:**
- **Frequently Used:** the first page on the main menu; your ten most-used one-shot actions, one click away,
  saved in `Kerosene\frequent.txt`. Switches and multi-step commands (Set Cash, text boxes) aren't kept here
- **Remembered:** right under Frequently Used; the switches you have turned on or off (select one to flip it),
  most recently used first, on and off together, capped at 15 total (past the cap the least recently used
  disappears). Switching one off keeps it listed, marked off, so it stays off on the next launch; only the
  ones left on come back. Recorded in `Kerosene\remembered.txt`; with **Remember Mod Toggles** (Menu
  Settings, on by default) they come back on the next launch, as do the Player / Weapons / Vehicle switches
  kept in `settings.ini`; **Clear List** switches them all off and forgets them at once. Noclip, freecam,
  first person and Menu Settings switches aren't remembered

Every feature, with its status, is in [docs/FEATURES.md](docs/FEATURES.md).

**Badges:** no badge = checked in the game; **EXP** = built on natives not yet confirmed in game (Settings >
Experimental Options locks them); **N/A** = no native for it in 1.0.2.1 yet (the row names the alternative).
*Settings > Advanced > Diagnostics* checks the natives live.

## Languages

Kerosene-zh ships in **Simplified Chinese** (简体中文) by default, plus English (US), translated by
[xuanwoa](https://github.com/xuanwoa) (0.10.0, [pull request #15](https://github.com/ACDevkit/Kerosene/pull/15)).
To switch, open **Settings > Language**, pick English (US) and restart the game (saved as `language=en-US` or
`language=zh-CN` in `Kerosene\settings.ini`). Menus, descriptions, notifications, ESP and overlay labels and the
names of vehicles, peds, weapons, places, animations and wardrobe items are translated; anything that isn't yet
shows in English.

Simplified Chinese (default in this fork), 简体中文 (by [xuanwoa](https://github.com/xuanwoa); 0.12.0's additions by
[ReSerendipity](https://github.com/ReSerendipity)), Français, Deutsch, Polski (by
[An0th3r](https://github.com/An0th3r)), Español (Latinoamérica), Português (Brasil), Русский and Türkçe: **Settings >
Language**, then reload the plugins (saved as `language=fr-FR` and so on in `Kerosene\settings.ini`). Clothing,
vehicle and weapon names are the game's own in each of its languages; anything not translated yet shows in English. To
translate: [docs/TRANSLATING.md](docs/TRANSLATING.md).

## Controls

| | Keyboard | Pad (Xbox / PlayStation) |
|---|---|---|
| Open / close | F7 / F6 / F4 / F5 (see Install)* | RB + d-pad left (R1 + left)* |
| Move / change value | Arrows (or Num 8 2 4 6) | d-pad |
| Select / Back | Enter (Num 5) / Backspace or - (Num 0) | A / B (cross / circle) |
| Ghost Observer / Noclip / First Person / Clean recording | F9 / F11 / F5 / F8 under VIctory* | two buttons you pick* |
| Teleport to Waypoint (Kerosene-zh) | Num . (numpad '.', every layer)* | |
| Any row of the menu (Key Bindings) | a key or combination you pick | two buttons you pick |
| Noclip, freecam | WASD, Space/E up, Ctrl/Q down, Shift fast, Alt slow | sticks, triggers |
| Spooner Mode on / off | F6 (F12 under darner, Home under larp, End under Nerr, F9 under MiniXS, F1 under Vodka)* | two buttons you pick* |
| In Spooner Mode | WASD, Space/E up, Q down, mouse look; left click select (hold to drag), right click deselect, wheel nearer / farther, Shift / Alt / Ctrl + wheel turn; G ground, F freeze, R level, C copy, V spawn again, T attach, Delete, Tab object browser. Change them on Spooner > Controls | left stick fly, right stick look, LT / RT down / up, A select (hold to drag), B deselect, LB / RB turn (hold + right stick: rotate freely), d-pad up / down nearer / farther, X ground, Start freeze, R3 level, d-pad left copy, d-pad right attach, View twice delete, Y object browser, L3 fast |

\* Change them in **Settings > Hotkeys** (press a row, then the key, or hold one pad button and press another; Esc
In Kerosene-zh, Teleport to Waypoint's automatic key is **Num .** on every layer (`waypoint_key` in `settings.ini`).
gives it no key). The automatic keys avoid each emulator's own; the full list is in
[release/INSTALL.txt](release/INSTALL.txt). Xbox, PlayStation and Switch Pro pads work over USB or Bluetooth with nothing
to install, and WASD still drives while the menu is open.

## Addons

Other plugins can add pages under **Addons**: drop the addon's `.asi` next to `Kerosene.asi`. Each can be switched off
in Settings > Advanced > Addon Settings, and one that keeps crashing is switched off for you. Only install addons you
trust. Making one takes a single C header and two functions: [docs/ADDONS.md](docs/ADDONS.md) and the examples in
`examples\` (addon API by [NaVAWU](https://github.com/NaVAWU), [pull request #30](https://github.com/ACDevkit/Kerosene/pull/30)).
Since 0.12.1 (addon API 1.2) an addon can also spawn vehicles, peds and props through Kerosene's own spawner (by
[Kyuhl](https://github.com/Kyuhl), [pull request #102](https://github.com/ACDevkit/Kerosene/pull/102)).

## Known limits (alpha)

Liveries and part upgrades, playing a single animation clip and skipping a mission have no native in 1.0.2.1 yet. While
you play as another model the story can't find Jason or Lucia (use Wear Their Look instead). Cash is for build 1.0.2.1
only. The full list, with reasons: [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

## Building from source

1. Install [Visual Studio](https://visualstudio.microsoft.com) 2022 or newer (Community is free) or the Build
   Tools, with the **Desktop development with C++** workload.
2. Double-click `build.bat`. It finds the compiler, builds against the ViceHook SDK in `sdk\vicehook`, and writes
   `build\Kerosene.asi`.

GitHub Actions (`.github\workflows\build.yml`, Windows + MSVC) validates locales, pulls the tested ViceHook /
larp loader from upstream Kerosene 0.12.1-alpha, runs `release.bat`, and uploads both install zips as artifacts.
Pushing a `v*` tag (or running the workflow with **publish_release**) creates a GitHub Release with those zips —
no local Visual Studio required.

Locally, `release.bat` does the same, then makes the two install zips in `dist\` (`Kerosene-<version>-victory-darner.zip`, and
`Kerosene-<version>-larp.zip` laid out for larp, which also covers Nerr and Vodka), each with `install.bat` and
`update.bat`, and `dist\Kerosene-<version>-SHA256SUMS.txt`, their SHA-256 list. Attach all three to the release
(`tools\publish_release.ps1`): `update.bat` only installs a release whose zips it can check against that list. It expects the `ViceHook.dll` to ship at `build\ViceHook.dll`, or `VICEHOOK_DLL`,
and ViceHook's loader at `build\xinput1_4.dll`, or `VICEHOOK_LOADER`. The loader already finds `mods\` beside
`vodka.exe`;
[`release/vicehook-vodka-loader.patch`](release/vicehook-vodka-loader.patch) (for ViceHook's `larp-support` checkout,
optional) also stops it from ever taking a `mods\ViceHook.dll` in the folder above Vodka's. To build against another
The version lives in `src\version.h`: it is `0.12.1-alpha-edit-N` (N counts fork builds on the 0.12.1-alpha base; reset N to 1 when the base changes), and every build needs a `CHANGELOG.md` entry.
and add a `CHANGELOG.md` entry for every build you hand out.

How the code is organised, the data files and the research notes are in [docs/DEVELOPING.md](docs/DEVELOPING.md). Writing your own menu pages as an addon: [docs/ADDONS.md](docs/ADDONS.md); the examples are in `examples\`.

Install Visual Studio 2022+ (or the Build Tools) with **Desktop development with C++** and double-click `build.bat`: it
writes `build\Kerosene.asi`. `release.bat` also makes the two zips and their SHA-256 list in `dist\`. `build.bat lab`
(or `build_lab.cmd`) builds in the developer lab (`lab.run` commands); release builds never have it. Every build carries
its version info (Properties > Details), made from `src/version.h`. On Linux (or macOS), `make` builds the same
`Kerosene.asi` into `build-linux/` with clang-cl and Microsoft's runtime and SDK from
[xwin](https://github.com/Jake-Shadle/xwin) (`make LAB=1` for the lab; from saucecode's #118). Details, the code layout
and the research notes: [docs/DEVELOPING.md](docs/DEVELOPING.md).

## Credits

- [ViceHook](https://github.com/0x000NULL/vicehook) (MIT): the script hook Kerosene runs on (the zip's build is the
  [`larp-support`](https://github.com/ACDevkit/vicehook/tree/larp-support) branch). ScriptHook VI's GTA VI NativeDB
  (CC BY 4.0): native names. ViceViewerVI / OpenVI-CE name list (MIT): model names. vicerpf: the data scripts' archive
  tool. [GTA VI Landmarks Data](https://map.gtadb.org) (CC BY 4.0) by gtadb.org and contributors: the positions in
  `locations.txt` (reformatted, regions and categories added).
- Code and pull requests: [xuanwoa](https://github.com/xuanwoa) (#15, the translation system and Chinese),
  [ReSerendipity](https://github.com/ReSerendipity) (#189, the Chinese for everything 0.12.0 added),
  [An0th3r](https://github.com/An0th3r) (#141, Polish),
  [selebate](https://github.com/selebate) (#29, Aim Assist),
  [herabel](https://github.com/herabel) (#42, the Linux installer and its Wine prefix search),
  [saucecode](https://github.com/saucecode) (#118, building Kerosene on Linux),
  [wangziyi12939](https://github.com/wangziyi12939) (#15, CJK wrapping), [NaVAWU](https://github.com/NaVAWU) (#30, addons),
  [woxa99](https://github.com/woxa99) (#20, Vodka, Play as Nearest NPC, Saved Character Looks, Add Cash from $0),
  [Gamen0ut](https://github.com/Gamen0ut) (#54-#59, #62, #67, #70-#72, #109, #121: fuel and keys, Criminal Profile, Focus,
  Relationship, Wanted Level, locks, Remember Options, Heat, Super Jump, Police Siren, Grip, Vehicle Jump, Key Bindings;
  #114: Heat during a chase; #133: the game's part lists behind the Mod Shop; #121: Ctrl+V pastes; #174: the Sandbox; #138: Super Jump's Explosive Landing; #120: Remove All Ammo through the ammo records),
  [Daniel210191](https://github.com/Daniel210191) (#134, Training Levels),
  [TRYINGTHINGSYO](https://github.com/TRYINGTHINGSYO) (#161, No Vehicle Ejection) and [menger288](https://github.com/menger288)
  (#107, the same idea first),
  [realKarasu](https://github.com/realKarasu) (#98, BuckMe paid in through the game's own transaction) and
  [AC-Storm-YT](https://github.com/AC-Storm-YT) (#125, the same transaction's call details; reported in #53 by
  [fulltunn101](https://github.com/fulltunn101), with Dantasstic's report and Nihtmaere's Kerosene-VN notes),
  [codeApe-7](https://github.com/codeApe-7) (#160, max health and stamina and the reward per training level),
  [fraustiz](https://github.com/fraustiz) (#128, Full Upgrade and the part lists' method),
  [SixEyedVixen](https://github.com/SixEyedVixen) (#68, health regeneration and armour),
  [nathanielpj90-ctrl](https://github.com/nathanielpj90-ctrl) (#116, #117: the Wear Their Look stutter's diagnosis and first fix,
  and the nail job that kept Restore from finishing), [GoodSmarts](https://github.com/GoodSmarts) (#124, no guard after a
  look of your own model), [Syarx](https://github.com/Syarx) (#66, fewer system calls per wardrobe read and Wardrobe > Body
  Layers; #100, the muscle and weight attributes and their setter behind Training Levels; #85, Clear Wanted Level ending
  the chase and the heat),
  [DeVerino-DVR](https://github.com/DeVerino-DVR) (#47: why the menu blacked out the game, and the fix),
  [akarakalp](https://github.com/akarakalp) (#94, #92, #51, #111, #112: Auto Drive, hotkeys, Turkish, Density None,
  deleting a vehicle), [urattems](https://github.com/urattems)
  (#80, French), Guilherme (#73, Brazilian Portuguese), [lixiangwuxian](https://github.com/lixiangwuxian) (#35,
  Criminal Profile), [Kyuhl](https://github.com/Kyuhl) (#48, Reveal Map; #106, the Spooner and the object create behind it and Spawn by Hash; #102, spawning for addons), [Marek-Codex](https://github.com/Marek-Codex)
  (#49, #23: larp keys, Vehicle Mods), [lemonteaau](https://github.com/lemonteaau) (#16, No Ragdoll),
  [dschmidt10](https://github.com/dschmidt10) (#26, Character Looks), [nvianin](https://github.com/nvianin) (#1, wardrobe
  for any ped), [arcalone](https://github.com/arcalone) (#13, Take Off Everything).
- Reports and ideas: [EgoHeroic](https://github.com/EgoHeroic) (#168, strength, stamina and focus levels),
  [To0wnn](https://github.com/To0wnn) (#38, Gamescope: UseTakeFocus and the overlay's last picture),
  [justAnameIG](https://github.com/justAnameIG) (#207, Everyone Ignores You) and [TimxSan](https://github.com/TimxSan)
  (#186, Auto Repair in a parked car),
  [CashKhonshu](https://github.com/CashKhonshu) and [ai-joe-git](https://github.com/ai-joe-git) (#22, the menu on
  Wayland), [progsunc](https://github.com/progsunc) (#87, niri),
  [Randomx6hype](https://github.com/Randomx6hype) (#126, the Sandbox's toys and Explosive Landing),
  [BrianFinch-1](https://github.com/BrianFinch-1) (#75), [Shametal](https://github.com/Shametal) (#25),
  [IAmZT90](https://github.com/IAmZT90) (#76), [xiaomingwa](https://github.com/xiaomingwa) (#89),
  [kleokaye-del](https://github.com/kleokaye-del) (#40), [0x4D6174](https://github.com/0x4D6174) and
  [joe85](https://github.com/joe85) (#41), [gtxyy](https://github.com/gtxyy) (#77, #78), [ryleymcc](https://github.com/ryleymcc)
  (#52), [lol9h](https://github.com/lol9h) (#47), [SgtBlade](https://github.com/SgtBlade) and
  [BlueRigby](https://github.com/BlueRigby) (#61), [PizzaTimeLOL](https://github.com/PizzaTimeLOL) (#135),
  [fentmonster](https://github.com/fentmonster) (#108), TreehunterAPP (Discord), TheAngryPenguin (the NPC gear, masks and
  costumes in the Wardrobe, and masks lost from outfits), [drako3333](https://github.com/drako3333) (#149) and
  [j4n3dyn4m1t3](https://github.com/j4n3dyn4m1t3) (discussion #140): invisible Jason and Lucia after Wear Their Look,
  [tomycrosound](https://github.com/tomycrosound) (#101, Reset Kerosene), a
  Fluxer community user (the Reload Plugins key), [Eisbrecher17](https://github.com/Eisbrecher17),
  [olegend965](https://github.com/olegend965) and [BryanHf2](https://github.com/BryanHf2) (#119),
  [Gage97022751](https://github.com/Gage97022751) (#123), [kellne](https://github.com/kellne) (#86, vehicle tuning and
  versions), [Maksim1235678901](https://github.com/Maksim1235678901) (#130, Auto Repair and turrets; #172, the Hotkeys NEW dot).
- Research (no code taken unless noted): [Modmee Character Editor](https://github.com/Modmee/modmee-character-editor)
  (GPL-3.0-or-later, used with permission; KLVS and Z-ROX's research) for Body Shape; SixNG by holdmysocks (body-control
  names); the [Protagonist Swap Mod](https://github.com/Sweet-Victory/protagonist-swap-mod) by Sweet-Victory; VISE by
  letilav0 and [KillianG/gta6-mod-sdk](https://github.com/KillianG/gta6-mod-sdk) (MIT); [VIper](https://github.com/viper-community/viper);
  [DurtyFree's GTA VI data dumps](https://github.com/DurtyFree/gta-vi-data-dumps) (also the check that all 327 vehicles are listed,
  and the ped categories);
  worldsmith by worldsmithh (also the idea of switching
  each layer of the body off and on and its list of the pubic hair items, behind Wardrobe > Body Layers, via #66);
  [first-person-native](https://github.com/ChuangHoward902/first-person-native) (MIT); [openrage](https://github.com/ragetools/openrage)
  (MIT); [oakboat/gta6master](https://github.com/oakboat/gta6master) (MIT); and the emulators' own sources (LarpCity,
  larp-amd, MiniXS, Vodka, larp-dilih, foxhound, kilo-nvidia, darner, Ocean Drive).

Each finding was checked against the game exe, and Kerosene's code is its own; `release\THIRD-PARTY.txt` has the
details and licences. Not affiliated with Rockstar Games or Take-Two. Story mode only; Kerosene never touches online
play. This repository contains no game files: the scripts in `tools/` read your own copy.

## Licence

Kerosene is MIT-licensed (`LICENSE`), copyright (c) 2026 ACDevkit and the Kerosene contributors. The official upstream
source is [github.com/ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene) (mirrored at [git.kerosene.gg/ACDevKit/Kerosene](https://git.kerosene.gg/ACDevKit/Kerosene)) and the official site is [kerosene.gg](https://kerosene.gg). This repository (`woq/Kerosene-zh`) is a public MIT fork: keep the copyright and
permission notice in `LICENSE`, and keep the
third-party credits above and in `release\THIRD-PARTY.txt`, which carry their own terms (the NativeDB and the landmarks
data need attribution under CC BY 4.0). Third-party parts keep their own licences.
