# VODKA v0.7.1 — RTX 3070 Ti 8GB 流畅优先配置

机器：RTX 3070 Ti 8GB / Ryzen 7 9700X / 32GB RAM（同 `2026-12-10-larp-v1.3.0-map-freeze-rtx3070ti.md`）。
目标：**优先流畅，可接受明显画质损失**。适用于 VODKA v0.7.1（2026-12-14）。

> 顺序很重要：**先把设置全部改好，再跑着色器编译**。任何影响着色器的键（超分、后处理开关）改了都会触发重新翻译。
> 不确定某个键是否存在时，以 launcher 的 GUI 选项为准（下面每块都给了对应位置）。

## 一、先在 launcher 里设（GUI 优先）

1. **Runtimes** 安装：`D3D12`、`DLSS`、`Streamline`、`MFG`、`FSR`、`SDL3`
   （MFG = 内置 MFG-Unlocker，3070 Ti 靠它才能用原生 DLSS 帧生成）。
2. **PC Setup → Apply all recommended**：页面文件、NVIDIA shader cache profile、双显卡选择、HAGS、驱动检查一次做完。
3. **Game & Paths**：主机配置选 **Series S**（比 Series X 的 4K 基线轻很多）。
4. **Play → Graphics**：
   - Resolution：`1920x1080`
   - Upscaler：`DLSS`
   - Upscaler mode：`Ultra Performance`（最流畅；嫌糊就升到 `Performance`）
   - Frame generation：`2x`
   - Frame generator：`DLSS`（不是 FSR，画质更好且 3070 Ti 经 MFG-Unlocker 可用）
   - Reflex：`On`
   - Motion Blur：`Off`
5. **Settings → Advanced → Shader preparation**：选 **Full**，编译完再进游戏。缓存放 SSD。

## 二、settings.ini（VODKA data 目录）

便携安装时在 `vodka.exe` 旁边的 `data\`；否则在 `%LOCALAPPDATA%\larp\data\`。
F10 实时保存也写这个文件。

```ini
resolution = 1920x1080
upscaler = dlss
upscaler_mode = ultra performance
frame_generator = dlss
frame_generation = 2x
reflex = on
texture_detail = 2 levels down
motion_blur = off
```

进一步牺牲画质、只求稳（这些是 v0.7.0 加的实验开关，**改完必须重新编译着色器**）：

```ini
depth_of_field = 0
vignette = 0
aim_vignette = 0
dark_edges = 0
heat_haze = 0
```

## 三、options.ini（同 data 目录）

```ini
frame_rate = 30
stream_budget = 2500
```

- `frame_rate = 30` 是游戏自身上限，配合 2x 帧生成显示 60；比强撑 60 帧稳得多。
- `stream_budget = 2500` 来自 8GB 卡排查记录：别留 `default`（旧版会自动降到 2416MB 把菜单/地图饿死），也别填 ≥3977（等于没改，且高预算有溢出崩溃的另一侧故障）。
- **若你的 VODKA 版本没有 `stream_budget` 这个键，跳过**——v0.5.3 已经专门修过 8GB 卡 15–20 分钟后帧率崩塌（`D3D12_RESIDENCY_PRIORITY_HIGH` 对 <10GiB 卡默认开），别乱加不存在的键。

## 四、可选（只在还卡时再加，一次改一个）

```ini
; 限制进入世界后的着色器管线 worker，减少 CPU 抢占（8 核影响不大）
LARP_IN_WORLD_PIPELINE_WORKERS=2
; 诊断长帧，设置在 Advanced → GPU crash details 或命令行
LARP_HITCH_MS=100
```

不要开：Lazy Pipeline Compilation、Fast streaming、`LARP_LAZY_PIPELINES=1`（首次进新场景会卡）。

## 五、编译后怎么验证

- 进游戏按 **F9** 看实际渲染/输出分辨率，确认 DLSS 档位生效。
- 日志搜 `hitch: frame interval`：>65ms 间隔会列出来；`DLSS frame generation: paused` 说明帧生成被打断。
- 同一存档同一路段跑两分钟，比较改前/改后的帧时间中位数与 95 分位。
- 还卡就按这个顺序单步退：Ultra Performance → Performance → 关帧生成 → `frame_rate=30` 不变先查显存。
- 出现 device removed 或地图卡死，回退到上一版设置再报 issue。

## 六、Kerosene

VODKA v0.7.x 的 launcher 有原生 **Mods** 页：把 `Kerosene.asi` 放进 `vodka.exe` 旁边的 `mods\`，看它有没有被识别。
本 fork 的 `install.bat` 是按老版 VODKA（需要 `xinput1_4.dll` loader）写的，新版本可能不再需要；菜单键 **F4**。
