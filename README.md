# Kerosene-zh (fork) · v0.13.1-alpha-edit-1

<p align="center">
  <img src="https://github.com/user-attachments/assets/eb4a60bf-39e7-4843-a749-6da4acd803c0" alt="Kerosene.gg" width="55%">
</p>

<p align="center">
  <img src="https://github.com/user-attachments/assets/aadce566-5bf6-4934-87b0-90f92bcfca14" alt="Kerosene 0.13.0 menu: Main Menu, Search All, Favorites, Give Weapons and Item Spawner" width="100%">
</p>

<p align="center">
  <a href="https://www.youtube.com/watch?v=_8GTZNQ_laI"><b>▶ Watch the Kerosene 0.9.0 showcase</b></a>
</p>

A community fork of **[ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene)** focused on **Simplified Chinese**, a **Frequently Used** page and a **Remembered** page for the switches you turn on. Upstream remains the official project at [kerosene.gg](https://kerosene.gg).

Releases here are named `0.13.1-alpha-edit-N`: the base is the upstream release `0.13.1-alpha`, and `N` counts fork builds on that base (`edit-1` is the first). The git tag is `v0.13.1-alpha-edit-N`. When the fork moves to a new upstream release, the base changes and `N` starts again at 1. This keeps the fork aligned with the upstream version at a glance. Upstream's own **Favorites** (a manual shortlist, `=`) and **Search All** are kept as they are; Frequently Used is separate: it counts one-shot actions by how often you run them.

<p align="center">A free, open-source story-mode menu for <b>GTA VI</b>, built on the <b>ViceHook</b> SDK.</p>

**[Download the latest release](https://github.com/woq/Kerosene-zh/releases/latest)** · [CI builds](https://github.com/woq/Kerosene-zh/actions) · [Upstream](https://kerosene.gg/download/) · [kerosene.gg](https://kerosene.gg) · **Source:** this fork on [GitHub](https://github.com/woq/Kerosene-zh), upstream at [ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene)

<p align="center">
  <b>Community:</b> <a href="https://discord.gg/sDN7XhsYy7">Discord</a> · <a href="https://fluxer.gg/FzUNNmdM">Fluxer</a> · <a href="https://www.youtube.com/@GetKerosene">YouTube</a> · <a href="https://x.com/KEROSENEGG">X</a>
</p>

Which download: Kerosene runs on GTA VI 1.0.2.1, the Xbox Series build. Find your emulator below.
| Your build | You download |
|---|---|
| **VIctory**, **foxhound**, **Ocean Drive**, **darner** | [`Kerosene-<version>-victory-darner.zip`](https://github.com/woq/Kerosene-zh/releases/latest) |
| **larp** (CNF) and its forks: GIMZZY's build, **larp-amd**, **larp-more-better**, **Nerr**, **MiniXS**, LarpCity, **bandaid**; also **Vodka**, **vodka-rdna** and **SHADDER** | `Kerosene-<version>-larp.zip` from [this fork's releases](https://github.com/woq/Kerosene-zh/releases/latest) |

Not sure? Download either one and run `install.bat`: it finds your game and tells you if it's the wrong zip.

## Kerosene-zh 本地修改清单（相对上游 0.13.1-alpha）

基线：上游 [ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene) `main`（0.13.1-alpha，`b18f3ea`）。下表只列 **本 fork 独有或改动过的东西**；Favorites、Search All、Customize Weapons、Vehicle Pictures、Fix Game Weather、SHADDER / vodka-rdna / larp-more-better 支持等都是上游原有功能，不在此列（与 fork 页面的接法见「Favorites / Search All 接入」一行）。合并前的旧 fork 代码备份在 `backup/zh-0.12.1-edit-2-before-upstream-0.13.1` 分支。

| 修改 | 说明 | 文件 / 配置 |
|---|---|---|
| **默认简体中文** | 全新安装（`settings.ini` 无 `language`）默认 `zh-CN`；Menu Settings > Language 可切回 English (US) | `src/settings.cpp`、`src/i18n.cpp`、`src/core.h`（`Settings.language`） |
| **常用 / Frequently Used** | 主菜单第一页；只记二十五个最常用的一次性动作（治疗、立即维修等；开关、多步流程、Set/Add/Give/Apply 类不记），点按直接执行，**Clear List** 两次确认清空。在 Favorites / Search All 里执行动作时按 `Item::ref` 计到原页 | `src/frequent.cpp`、`Kerosene\frequent.txt`；接入点 `src/ui.cpp`、`src/main.cpp`；列表上限 25（0.13.1-alpha-edit-1 起，原 10） |
| **记忆 / Remembered 页** | 主菜单第二页（常用下面）：列出翻过的开关（开和关的都显示，关的标为关闭），选中翻转；关掉仍保留在列表里并标记为关闭。列表按最近翻过的排最前（开和关同一列表），总上限 25 条，超过就淘汰最久没翻过的条目。每翻一次开关都记入 `Kerosene\remembered.txt`；下次启动恢复开着的开关只走上游的「记住选项 / Remember Options」（玩家可操控后应用，`noSave` 行如 Freeze Player 不恢复），本页只管列表本身。**Clear List** 一次全部关掉并清空列表（回到默认值后 Remember Options 会自动忘掉对应值）；「关闭全部效果」和 Unload 同样清空列表。旧版 `remembered.txt`（最久的在前、没有开/关标记）首次启动自动改排为最近用过的在前并补标记。edit-2 起删除 fork 旧 prefs（`player_*`/`weapon_*`/`spawn_*`/`vehicle_*`）与「记忆功能开关」：旧键首次启动自动迁成 `remember.*` 并从 `settings.ini` 删除（`remember_mods=0` → `remember_options=0`），见 CHANGELOG。**不记忆**：Noclip、Detached Freecam、Ghost Observer、First Person、`noSave` 行、菜单设置页的开关 | `src/remembered.cpp`、`Kerosene\remembered.txt`；钩子在 `src/ui.cpp` 的 `adjust()`；一次性迁移在 `src/remembered.cpp` 的 `migrate()`；上限 25（0.13.1-alpha-edit-1 起，原 30；0.12.1-alpha-edit-2） |
| **Favorites / Search All 接入** | 上游 Favorites（手动钉选，`=`，含开关/车辆/武器等）与常用并存：常用页只自动统计一键动作。副本行（Favorites/Search All 上的行是原页副本）在 `src/ui.cpp` 的 `adjust()`/`activate()` 里先经 `Item::ref` 解析回原页再记入常用/记忆，绝不记到副本页名下；Favorites 的 **All Switches On/Off** 绕过 `adjust()`，在 `src/favorites.cpp` 里补记到原页开关。常用/记忆两页标记 `noSearch`，不被 Search All 重复索引（其菜单链接仍可搜索到） | `src/ui.cpp`、`src/favorites.cpp`、`src/frequent.cpp`、`src/remembered.cpp` |
| **传送到导航点快捷键** | 功能未删：「Teleport & Bookmarks → Teleport to Waypoint」菜单项及 `bookmarks::waypoint()` 还在；fork 新增全局快捷键 `waypoint_key`（主循环直达）。键位：全层默认 **Num .**（小键盘 Enter 左边的 `.` 键，9.10.3-zh 起；各层都没占用、菜单导航也不用它，此前 VIctory/darner 默认 F4、larp 系默认 Home/End/F9；0.13.1 新增的 SHADDER、larp-more-better、vodka-rdna 同样是 Num .）。旧存档带 `waypoint_key=F4` 的在 larp 系自动迁回「auto」(Num .) 并通知。想改回 F4 或其他键：Menu Settings > Hotkeys 把「Teleport to Waypoint」设为想要的键（冲突时原自动键自动挪位并提示），或直接改 `settings.ini` 的 `waypoint_key`。`Num .` 也可作为任意快捷键在 Hotkeys 页选取（写入 `waypoint_key=Num .` 等）；无小键盘的键盘请在 Hotkeys 里绑一次常用键 | `src/bookmarks.cpp`、`src/main.cpp`、`src/ui.cpp`（热键表）、`src/settings.cpp`（迁移/保存） |
| **独立版本号 0.13.1-alpha-edit-N** | `0.13.1-alpha-edit-1` = 上游基线 0.13.1-alpha + 本 fork 在该基线上的第 1 次构建；N 在同一基线上累加，换上游基线时归 1，tag 为 `v0.13.1-alpha-edit-N`。旧 zh 版 0.10.1~0.10.4-alpha、9.10.2~9.10.5-zh 与 0.12.1-alpha-edit-1/2 见 CHANGELOG | `src/version.h`、`CHANGELOG.md` |
| **GitHub Actions 发布** | 从上游 0.13.1-alpha 包拉取 ViceHook/loader，跑 `release.bat` 打两个安装包＋`SHA256SUMS`（`update.bat` 需要），tag `v*` 或手动 publish 触发 Release；`build.bat`/`release.bat` 在 CI 下不暂停 | `.github/workflows/build.yml` |
| **测试适配** | sim 默认场景预置 `language=en-US`（否则 fork 的默认中文会让英文标签导航全失效）；新增导航点键位与记忆记录断言，各层键位检查都在 sim 里；NEW 标签场景里先选中 Search All（fork 两页在它上面） | `tests/sim/sim.cpp` |
| **文档与翻译补充** | 本清单、CHANGELOG 的 fork 条目、`docs/FEATURES.md`/`docs/DEVELOPING.md` 中的 `frequent.txt`/`remembered.txt` 说明、本地化新增字符串（记忆页等）的 en-US/zh-CN 条目；上游 0.13.0/0.13.1 新增文案的 zh-CN 翻译上游尚未补齐，本 fork 暂英文回退（见 Languages 节） | `README.md`、`CHANGELOG.md`、`docs/`、`data/locales/*.ini` |

> 每次发布前请同步更新本表：新增 fork 修改就加一行，移除的功能就删一行，保证清单与代码一致。

## New in 0.13.1

- **Jason and Lucia stay themselves:** no more faceless or invisible leads after a restart. A broken load repairs
  itself (**Repair Automatically**), Restore Original Character brings back every piece, and autosaves wait while
  you're a model (**Hold Saves While a Model**, can be switched off).
- **Wear Their Look holds and can be changed:** Lucia keeps the look's face and body, also when you switch looks.
  Change a look in the Wardrobe, with the weapon wheel or in the game's wardrobe, clothes included, and it's kept
  (#219, #238).
- **Wear Their Clothes:** NPC Inspector > Clothing puts a ped's outfit on you, with no model change.
- **Wearing Now** lists everything you have on and updates by itself.
- **Become Jason or Lucia is the real character swap** (#177, #187), and Swap Character works from a model.
- **Spawning works everywhere in the story:** vehicles, animals and model changes no longer fail in some chapters
  (Settings > Advanced > Diagnostics > Spawning).
- **Controllers and keyboards:** RB and d-pad Left work in the pause menu, map and photo mode again (#258), two-button
  actions aren't held back (#251), and a key stuck in Windows no longer runs the menu (#260, #252).
- **Fix Game Weather no longer lags** (#255).
- **Take Off Everything stays off**, and **Vehicle Pictures** need no game folder.
- **No stray spawns:** a slow spawn no longer leaves extra animals or people appearing later.
- **Search All** no longer lands on About, which now lists only what powers Kerosene.
- **Notifications in the menu's look:** they wrap instead of running off the screen, and warnings and errors are
  off by default (Settings > Appearance > Warning & Error Notifications).
- **Out of EXP:** Take Off Everything, Character Looks, Body Layers, Extra Pieces, NPC clothing, Remove All Ammo,
  Unique Variants, Explosive Landing and more, all checked in game.
- **Confirmed support for vodka-rdna, larp-more-better and SHADDER** (they most likely worked already; now it's
  confirmed): the installer and updater find each by name, the menu is on F4, and Kerosene keeps off their own keys.
  vodka-rdna is the AMD fork of Vodka; larp-more-better and SHADDER load Kerosene from their own `mods` folder, no
  loader needed (under larp-more-better First Person is End).

## New in 0.13.0

<p align="center">
  <img src="https://github.com/user-attachments/assets/f4b73b41-b11e-4e50-8d3f-709381cae1ff" alt="Kerosene 0.13.0: Vehicle Pictures and Customize Weapons" width="100%">
</p>

- **Customize Weapons:** every part, finish, color and camo the game has, on 85 guns, with what each does to Handling,
  Accuracy and Range, and the 639 Game Builds the game gives its own guns. **Saved Weapons** and **Saved Loadouts**,
  200 each, 1:1. **No Spread** and **No Recoil** with spread and bloom sliders (Gamen0ut, #242).
- **Every weapon in the game:** 130 from its own item catalog, by category or maker, and all 130 **Unique Variants**
  (The Silver 1922, Raul's 1922, FIB SM-69...).
- **Item Spawner:** any of 1,627 items (every STAKS card, treasure, magazine and story item), with **Missing Only** for
  what you missed (king-linxi, #17).
- **Search All** (**/** on any page) and **Favorites** (**=** on any row): the whole menu by name as you type, and your
  own shortlist of options, pages and things.
- **Vehicle Pictures:** each vehicle's own picture from the game beside the menu, read from your game's files.
- **Fix Game Weather** (EXP): the season follows your story out of winter on 1.0.2.1, and weather a mission left behind
  lets go.
- RB + Left no longer puts you in cover, text boxes type like text boxes, and ViceHook 0.10.1 is in both zips.

Every change, with credits, is in the [changelog](CHANGELOG.md).

## Install

1. Download the zip for your build (the table at the top) from [this fork's releases](https://github.com/woq/Kerosene-zh/releases/latest).
2. Extract it and double-click **`install.bat`**: **[1]** finds your game, or **[2]** drag in your emulator's .exe
   (`victory.exe`, `darner.exe`, `larp.exe`, `vodka.exe`, `Shadder.exe`...). It backs up what it replaces and needs no
   admin rights.
3. Start the game and press the menu key:

| Emulator | Menu key |
|---|---|
| VIctory, foxhound, Ocean Drive | **F7** |
| darner | **F6** |
| larp, GIMZZY's build, larp-amd, larp-more-better, LarpCity, MiniXS, bandaid, Vodka, vodka-rdna, SHADDER | **F4** |
| Nerr | **F5** |
| Any, on a pad | **RB + d-pad left** (R1 + left) |

**Updating:** close the game and run **`update.bat`** (in the zip and in your `Kerosene` folder). It keeps your settings
and saves. **Linux (Wine, Proton, Steam Deck):** the same zips; run **`bash install.sh`** and later **`bash update.sh`**.

Installing by hand, which .exe to drag in, Linux details and troubleshooting: the
[docs](https://kerosene.gg/docs/#install), or [release/INSTALL.txt](release/INSTALL.txt) (larp and its forks:
[release/INSTALL-larp.txt](release/INSTALL-larp.txt)), also in each zip. Keep only **one** copy of Kerosene in the mods
folder.

## Features

- **Player:** God Mode, health regeneration, armour, No Ragdoll, No Vehicle Ejection, Run Speed up to 5x, Super Jump (and Explosive Landing), Unlimited Focus,
  invisibility, wanted level (6 stars, lock), Heat, Criminal Profile, Training Levels and Relationship, Swap Character,
  Noclip, First Person, cash and BuckMe (with locks)
- **Model Changer:** become any of 2,540 peds in 27 categories (304 animals, with controls to attack, jump, call and fly), Wear Their
  Look, Play as / Copy Nearest NPC, Saved NPCs, Saved Character Looks, Restore Character (Failsafe)
- **Wardrobe:** the game's whole 6,311-piece catalog for Jason, Lucia and any ped, plus 10,001 NPC pieces (police,
  SWAT and military gear, novelty masks, animal costumes), outfits 1:1 that keep everything worn, Character Looks, Take
  Off Everything, Body Layers, Body Shape (EXP)
- **Weapons:** every weapon in the game (130, from its own item catalog, by category or maker, with the 130 unique variants), Customize Weapons (every part, finish, color and camo, with stats, setups and the game's own builds), Saved Weapons (200, 1:1), No Spread and No Recoil with spread and bloom sliders, infinite ammo, Remove All Ammo, Aim Assist (silent aim), explosive / incendiary rounds, one-hit kills, Loadouts (200 saved, 1:1)
- **Vehicles:** all 327 models by their real names with each one's own picture from the game, every version and preset (police, taxi, lifeguard, special kits),
  a Mod Shop with every slot and part, Wheels & Tires, Saved Vehicles (1:1, up to 200), Brake Power, repair and
  performance, custom paint, nitrous, Police Siren, Auto Drive, Grip, Vehicle Jump, fuel and keys, no trackers
- **Spawner:** vehicles, peds and bodyguards that follow you and fight for you; Spawn by Hash: any vehicle, ped, object,
  clothing piece, vehicle part, weapon, preset or inventory item by its hash or name (Ctrl+V pastes); Item Spawner: 1,627
  items (every STAKS card, treasure, magazine, book, membership, valuable and story item) into your inventory, Missing Only
- **Teleport:** waypoint, undo, saved spots, 1,414 named places, coordinates; always lands on the ground
- **World:** time and every weather type, falling snow (EXP), Fix Game Weather (the game's stuck weather on 1.0.2.1), Clear Area, Reveal Map, traffic and ped density, riots, gravity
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
- **Menu:** Search All (the whole menu, vehicles, peds, weapons, places and animations by name, as you type), Favorites
  (50 options and pages of your own, and lists of your favorite vehicles, peds, weapons, items, places and animations), Remember Options, Key Bindings, hotkeys on keyboard or pad, 9 languages,
  custom themes, addons, Reset Kerosene (settings and characters back to how they were)
- **Kerosene-zh additions:** **Frequently Used**, the first page on the main menu: your twenty-five most-used one-shot
  actions, one click away, saved in `Kerosene\frequent.txt` (switches and multi-step commands such as Set Cash aren't
  kept here; pin those yourself with Favorites if you want them). **Remembered**, right under it: the switches you have
  turned on or off (select one to flip it), most recently used first, on and off together, capped at 25 total (past the
  cap the least recently used disappears). Switching one off keeps it listed, marked off; with **Remember Options** on
  the ones left on come back on the next launch, and this page is only the list. **Clear List** switches them all off
  and forgets them at once. Noclip, freecam, first person and Menu Settings switches aren't remembered. Flipping a
  switch on Favorites or in Search All counts under its own page, here.

Every feature, with its status, is in [docs/FEATURES.md](docs/FEATURES.md) and on [kerosene.gg](https://kerosene.gg/#status).

**Badges:** no badge = checked in the game; **EXP** = built on natives not yet confirmed in game (Settings >
Experimental Options locks them); **N/A** = no native for it in 1.0.2.1 yet (the row names the alternative).
*Settings > Advanced > Diagnostics* checks the natives live.

## Languages

Kerosene-zh ships in **Simplified Chinese** by default, plus English (US) and upstream's other languages: English,
简体中文, Français, Deutsch, Polski, Español (Latinoamérica), Português (Brasil), Русский and Türkçe:
**Settings > Language**, then reload the plugins. Clothing, vehicle, weapon and item names are the game's own in each
language; anything not translated yet (0.13.0's and 0.13.1's new rows, for now) shows in English. To translate:
[docs/TRANSLATING.md](docs/TRANSLATING.md).

## Controls

| | Keyboard | Pad (Xbox / PlayStation) |
|---|---|---|
| Open / close | F7 / F6 / F4 / F5 (see Install)* | RB + d-pad left (R1 + left)* |
| Move / change value | Arrows (or Num 8 2 4 6) | d-pad |
| Select / Back | Enter (Num 5) / Backspace or - (Num 0) | A / B (cross / circle) |
| Search All / Favorites | / on any page / = on any row (Shift+= the page) | Main Menu > Search All / Favorites > Add Favorite |
| Teleport to Waypoint (Kerosene-zh) | Num . (numpad '.', every layer)* | |
| Noclip, freecam | WASD, Space/E up, Ctrl/Q down, Shift fast, Alt slow | sticks, triggers |
| Hotkeys and Key Bindings | keys you pick* | two buttons you pick* |

In Kerosene-zh, Teleport to Waypoint's automatic key is **Num .** on every layer (`waypoint_key` in `settings.ini`).

\* Change them in **Settings > Hotkeys**. The automatic keys avoid each emulator's own; the full list, and the
Spooner's controls, are in the [docs](https://kerosene.gg/docs/#hotkeys). Xbox, PlayStation and Switch Pro pads work
over USB or Bluetooth with nothing to install, and WASD still drives while the menu is open.

## Addons

Other plugins can add pages under **Addons**, and since addon API 1.2 spawn vehicles, peds and props through Kerosene:
drop the addon's `.asi` next to `Kerosene.asi`. Only install addons you trust. Making one takes a single C header and
two functions: [docs/ADDONS.md](docs/ADDONS.md) and `examples\` (addon API by [NaVAWU](https://github.com/NaVAWU), #30;
spawning by [Kyuhl](https://github.com/Kyuhl), #102).

## Known limits (alpha)

Playing a single animation clip and skipping a mission have no native in 1.0.2.1 yet. While you play as another model
the story can't find Jason or Lucia (use Wear Their Look instead). Cash is for build 1.0.2.1 only. The full list, with
reasons: [docs/KNOWN-LIMITS.md](docs/KNOWN-LIMITS.md).

## Building from source

Install Visual Studio 2022+ (or the Build Tools) with **Desktop development with C++** and double-click `build.bat`: it
writes `build\Kerosene.asi` (the ViceHook SDK ships in `sdk\vicehook`). `release.bat` makes the two zips and their
SHA-256 list in `dist\`. On Linux or macOS, `make` builds the same `Kerosene.asi` with clang-cl and
[xwin](https://github.com/Jake-Shadle/xwin) (saucecode's #118). Details, the code layout and the research notes:
[docs/DEVELOPING.md](docs/DEVELOPING.md).

GitHub Actions (`.github\workflows\build.yml`, Windows + MSVC) validates locales, pulls the tested ViceHook /
larp loader from upstream Kerosene 0.13.1-alpha, runs `release.bat`, and uploads both install zips as artifacts.
Pushing a `v*` tag (or running the workflow with **publish_release**) creates a GitHub Release with those zips —
no local Visual Studio required. The version lives in `src\version.h`: it is `0.13.1-alpha-edit-N` (N counts fork
builds on the 0.13.1-alpha base; reset N to 1 when the base changes), and every build needs a `CHANGELOG.md` entry.

## Credits

- [ViceHook](https://github.com/0x000NULL/vicehook) (MIT): the script hook Kerosene runs on (the zip's build is the
  [`larp-support`](https://github.com/ACDevkit/vicehook/tree/larp-support) branch). ScriptHook VI's GTA VI NativeDB
  (CC BY 4.0): native names. ViceViewerVI / OpenVI-CE name list (MIT): model names. vicerpf: the data scripts' archive
  tool. [bcpack-rs](https://github.com/Ahmet-Dedeler/bcpack-rs) by Ahmet Dedeler (MIT OR Apache-2.0): Vehicle
  Pictures' reader of the game's texture store (`src/ttpf.cpp` is a C++ port), with Microsoft's
  [silicon-rans](https://github.com/microsoft/silicon-rans) (MIT) rANS tables. [GTA VI Landmarks Data](https://map.gtadb.org) (CC BY 4.0) by gtadb.org and contributors: the positions in
  `locations.txt` (reformatted, regions and categories added).
- Everyone who sent code, research, translations and reports, and the research Kerosene builds on:
  **[docs/CREDITS.md](docs/CREDITS.md)**. Thank you.

`release\THIRD-PARTY.txt` has the details and licences. Not affiliated with Rockstar Games or Take-Two. Story mode
only; Kerosene never touches online play. This repository contains no game files: the scripts in `tools/` read your own
copy.

## Licence

Kerosene is MIT-licensed (`LICENSE`), copyright (c) 2026 ACDevkit and the Kerosene contributors. The official source is
[github.com/ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene) (mirrored at [git.kerosene.gg/ACDevKit/Kerosene](https://git.kerosene.gg/ACDevKit/Kerosene)) and the official site is [kerosene.gg](https://kerosene.gg).
Forks and rebuilds are welcome under the MIT terms (this repository, `woq/Kerosene-zh`, is one): keep the copyright and permission notice in `LICENSE`, and keep the
third-party credits above and in `release\THIRD-PARTY.txt`, which carry their own terms (the NativeDB and the landmarks
data need attribution under CC BY 4.0). Third-party parts keep their own licences.
