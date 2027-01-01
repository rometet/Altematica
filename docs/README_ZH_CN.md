![Altematica](images/logo.png)

[日本語](README_JA.md) · [English](README_EN.md) · [GitHub](https://github.com/rometet/Altematica)

# 在基岩版里照着 Java 版投影搭建

在 Windows 版 Minecraft 基岩版中加载 Litematica 的 `.litematic` 或基岩版的 `.mcstructure` 文件。瞄准投影中的下一个方块，**简易放置（Easy Place）** 会从背包中选出对应材料，并辅助调整朝向。投影和辅助放置无需安装服务端模组。

[**下载 Windows x64 英文版**](https://github.com/rometet/Altematica/releases/download/v26.60.5/Altematica-client-windows-x64-en.zip) · [日文版](https://github.com/rometet/Altematica/releases/download/v26.60.5/Altematica-client-windows-x64-jp.zip) · [v26.60.5 更新说明](https://github.com/rometet/Altematica/releases/tag/v26.60.5)

Minecraft 基岩版 **1.26.60.05** · LeviLamina 客户端 **26.60.8**

![庄园左半边为木结构建筑，右半边为蓝色投影](images/alderwick.png)

*左半边已经建好，右半边的蓝色投影标出了剩余方块的位置。*

## 搭屋顶、铺地板、补空缺

| 场景 | 模式 | 用法 |
| --- | --- | --- |
| 屋顶交替使用木板、楼梯和台阶 | **简易放置** | 瞄准后逐个放置。锁定工具和食物所在的快捷栏槽位，避免自动替换。 |
| 用同一种材料砌墙或铺地 | **高速放置** | 手动切换。条件允许时，每游戏刻最多从同一槽位发送 4 次放置请求。 |
| 补上附近漏放的方块 | **范围放置** | 根据投影补齐范围内缺少的方块。 |

辅助放置属于实验性功能。实际成功放置的数量受世界或服务器限制，请遵守服务器规则。

## 边建造，边查看进度和缺少的材料

![日文界面左下角显示建造进度，右侧列出各类材料的缺口](images/alderwick-hud.png)

这座庄园已完成 **52%**，还缺 **14 种材料，共 4,971 个方块**。右侧清单显示，光是云杉木板就需要 1,063 个，也就是 16 组零 39 个。截图使用日文界面。

## 安装并放置第一个方块

1. 确认 Minecraft 和 [LeviLamina 客户端](https://github.com/LiteLDev/LeviLamina) 的版本与上方一致。其他版本请查看[发布列表](https://github.com/rometet/Altematica/releases)。升级前请先阅读下方的迁移说明。
2. 退出游戏，选择一个 ZIP 解压至当前实例的 `mods/` 目录，确认存在 `mods/Altematica/Altematica.dll`。两个安装包仅首次启动的界面语言不同，可在菜单中更改。
3. 进入世界，按 **`Insert`** 或在聊天栏输入 `Altematica` 或 `LHolo`。在「原理图文件」中加载投影文件。
4. 在「配置与变换」中调整位置、旋转或镜像，在「投影与图层」中选择显示范围，再查看「材料」中的缺口。
5. 阅读实验性功能提示，选择简易放置，锁定需要保留的槽位，瞄准投影并按下放置键。

## 检查建造成果

打开验证界面查看差异。🔵 蓝色表示缺少方块，🔴 红色表示类型错误，🟡 黄色表示朝向或状态错误，🟣 紫色表示多余方块。

可调整透明度或只显示一层，也可管理多个投影，将选区导出为 `.mcstructure`。若投影显示异常，请尝试关闭 **Vibrant Visuals**。

| 操作 | 默认快捷键 |
| --- | --- |
| 水平移动 | `Ctrl + 方向键` |
| 上下移动 | `Shift + ↑ / ↓` |
| 切换显示层 | `Alt + ↑ / ↓` |
| 沿视线方向移动 | `Alt + 鼠标滚轮` |

已保存的按键设置优先。

## 补充材料与联机

- **无界面材料获取** 默认关闭。在实验性功能中开启后，按住 `Alt` 并右键点击箱子，尝试取出缺少的材料，优先补满已有物品堆。建议先用普通物品测试，关闭后即可恢复正常开箱操作。
- 只有[共享投影和位置](LHoloSync.md)需要安装 LHoloSyncServer。可搭配 [Praxis v0.1.7-rc.5 或更高版本](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) 调整 HUD 和快捷键。

## 更新与迁移

**从 v26.60.6 开始**，退出游戏，在同一 LeviLauncher 实例中禁用旧模组并保留旧文件。从 Altematica v26.60.5 或更早版本升级时，请先导入 `Altematica-client-windows-x64-upgrade.zip`。迁移前覆盖同名模组可能导致数据丢失。从 LHolo 迁移也可使用普通日文版或英文版 ZIP。仅启用新模组，进入世界后按 `Insert` 检查配置和原理图。

首次启动时会将设置、已保存的放置和原理图复制到实例内的 `AltematicaData/`。若两个旧模组都有数据，优先使用 Altematica。后续可使用普通 ZIP 更新并继续使用此目录。不同实例之间不会自动迁移。

### v26.60.5 及更早版本

退出游戏并备份原目录。保留 `config` 和 `schematics`，已有的语言设置优先。

- **从 LHolo 迁移** — 将 `mods/LHolo` 整个移到 `mods` 之外。安装 Altematica 后，仅将原来的 `config` 和 `schematics` 复制到 `mods/Altematica/`。
- **从 v26.60.0 升级** — 将 `mods/Altematica/LHolo.dll` 移到 `mods` 之外，同时安装新版 `Altematica.dll` 和 `manifest.json`。

本项目基于 [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo)，由 rometet 维护。

[更新记录](../CHANGELOG.md) · [源码构建](../SOURCE_BUILD.md) · [GPL v3](../LICENSE) · [第三方声明](../THIRD_PARTY_NOTICES.md)
