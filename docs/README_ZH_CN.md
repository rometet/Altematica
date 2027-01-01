# Altematica | 简体中文说明

## 从木板到楼梯，交给简易放置自动切换材料

瞄准投影中的目标方块，Easy Place 会从背包中选择材料并辅助调整朝向。工具和食物所在的快捷栏槽位可以锁定。建造辅助无需服务端模组，仅共享投影需要 LHoloSyncServer。

### 大面积铺设地板或墙面时，可手动切换至高速放置

条件允许时，同一槽位每 tick 最多发送 4 次放置请求，实际成功数量取决于服务器等因素。

![Fast Easy Place · illustration](images/fast-easy-place.gif)

> [v26.60.3](https://github.com/rometet/Altematica/releases/tag/v26.60.3) 是适用于 Windows x64、Minecraft Bedrock 1.26.60.05 和 LeviLamina Client 26.60.8 的正式版。请下载 [Altematica-client-windows-x64-en.zip](https://github.com/rometet/Altematica/releases/download/v26.60.3/Altematica-client-windows-x64-en.zip)。升级时请保留原有的 `config` 和 `schematics` 文件夹。

从 LHolo 迁移时，请退出游戏，将旧的 `mods/LHolo` 移到 `mods` 以外。只安装一个版本，将旧的 `config` 和 `schematics` 复制到 `mods/Altematica/`。从 v26.60.0 更新时，请退出游戏，将 `mods/Altematica/LHolo.dll` 移到 mods 目录以外，同时安装新版本的 `Altematica.dll` 和 manifest.json。联动需要 [Praxis v0.1.7-rc.5](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) 或更高版本。两个压缩包仅首次启动语言不同，已保存的语言设置优先。

[日本語 / 主页](../README.md) · [English](README_EN.md)

**Altematica** 是用于 Minecraft Bedrock Edition（Windows）的客户端结构投影与辅助建造 Mod，基于 [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo)。

支持读取 Bedrock `.mcstructure` 与 Java Litematica `.litematic` 文件。此版本默认使用**日语**和居中的 Praxis 风格菜单。

## 下载与安装

1. 安装与游戏版本匹配的 [LeviLamina Client](https://github.com/LiteLDev/LeviLamina)。
2. 从 [Releases](https://github.com/rometet/Altematica/releases) 下载对应版本的 Windows x64 客户端 ZIP。
3. 关闭游戏，将压缩包里的 `Altematica` 文件夹放入当前游戏实例的 `mods/` 文件夹；更新之前先备份原有文件。
4. 进入世界，按 **`Insert`** 或在聊天栏输入 `Altematica` 打开菜单。

## 主要功能

- **结构投影：** 加载 `.mcstructure` 和 `.litematic` 文件。
- **变换与图层：** 移动、旋转、镜像、分层显示及管理多个投影。
- **方块纠错：** 蓝色＝未放置，红色＝方块类型错误，黄色＝方向／状态错误，紫红色＝多余方块。
- **材料与 HUD：** 显示缺少的材料、建造进度、各类错误和相关信息。
- **建造辅助（实验性）：** 手动放置、Easy Place、范围放置等。
- **结构导出：** 将指定区域导出为 `.mcstructure`。

### 常用快捷键

| 功能 | 默认按键 |
| --- | --- |
| 打开／关闭菜单 | `Insert` |
| 水平移动投影 | `Ctrl + 方向键` |
| 上下移动投影 | `Shift + ↑ / ↓` |
| 切换图层 | `Alt + ↑ / ↓` |
| 沿视线方向移动 | `Alt + 鼠标滚轮`（修饰键可改，默认 Alt） |

进入世界后，在 **「ファイル」（文件）** 页面选择结构文件；在 **「配置」「変形」** 页面调整位置，在 **「検証」「材料」** 页面查看纠错和材料信息。也可以在菜单里切换界面语言和修改快捷键。

## 实验性：无界面材料获取

从 ja.12 开始，可以在 **「実験的機能」（实验性功能）** 中开启 Silent Material Grab（默认关闭）。当投影有缺少的材料时，对包含这些材料的箱子按住 **`Alt` 并右键**，即可尝试获取所需物品。无需服务器附加组件，也无需手动创建标记文件。关闭此选项即可恢复普通箱子操作。

此功能尚未在所有服务器及箱子类型上验证，请先用不重要的物品测试。实验性建造辅助也可能受到服务器规则限制。

## 注意事项

- 建议关闭 **Vibrant Visuals（灵动视效）**，以减少投影渲染兼容性问题。
- 投影本身只在客户端显示；实际方块放置和物品移动仍受服务器控制。
- 当前预览版可能存在已知限制，请备份重要世界和物品。
- 旧版截图不一定与当前界面一致。

[更新历史](../CHANGELOG.md) · [版本发布](https://github.com/rometet/Altematica/releases) · [许可证](../LICENSE)

此版本由 rometet 独立维护。仅[共享投影](LHoloSync.md)需要安装 LHoloSyncServer。
