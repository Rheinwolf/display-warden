<!-- translation: README.md f2afd3d2c1f3562e -->
<img src="../../res/app.ico" width="64" alt="Display Warden 图标">

# Display Warden

<!-- languages -->
[English](../../README.md) · **简体中文** · [हिन्दी](../hi/README.md) · [Español](../es/README.md) · [العربية](../ar/README.md) · [Français](../fr/README.md) · [বাংলা](../bn/README.md) · [Português](../pt/README.md) · [Русский](../ru/README.md) · [Bahasa Indonesia](../id/README.md) · [اردو](../ur/README.md) · [Deutsch](../de/README.md) · [日本語](../ja/README.md) · [Italiano](../it/README.md) · [Polski](../pl/README.md) · [Nederlands](../nl/README.md)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](../../README.md)为准。

**Version 0.2.2** · MIT 许可证 · [更新日志](../../CHANGELOG.md) · [安全](SECURITY.md) · [参与贡献](CONTRIBUTING.md) · [无障碍](ACCESSIBILITY.md) · [Wiki](../../wiki/zh-Hans/Home-zh-Hans.md)

这是一个适用于 Windows 的小型托盘程序，它会记住你的屏幕布局（包括镜像），并在关闭过的显示器或电视重新开启时把布局恢复原样。

<img src="../../docs/window.png" width="480" alt="Display Warden 窗口：以屏幕小地图显示的已保存布局、状态、三个开关，以及“重新保存”和“立即恢复”按钮">

> [!NOTE]
> **早期版本。** 程序逻辑有自动测试覆盖，但目前只在少数真实环境中试用过。如果它在你的环境中不能正常工作，请[提交一个 Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)，并附上日志文件中的相关行。

## 问题所在

你有一台显示器镜像到电视上，旁边也许还有第二台显示器。你关掉显示器，在电视上玩游戏；或者关掉电视，在桌前工作。屏幕关闭的那一刻，它会撤掉自己的*热插拔*信号，Windows 就以为它被拔掉了，于是重新整理桌面：镜像被关闭，主屏幕被换掉，窗口被挪走。再把屏幕打开，布局依然是乱的。

没有任何程序能阻止 Windows 做出反应，因为屏幕自己就在说“我不在了”。Display Warden 的做法是事后收拾：一旦已保存布局中的每个屏幕都回来了，它就把已保存的布局重新设置好。如果你想让 Windows 根本察觉不到，请看[不借助任何软件](#不借助任何软件)。

## 使用方法

1. 从[最新版本](https://github.com/Rheinwolf/display-warden/releases/latest)下载 `DisplayWarden-<version>-setup.exe`。因为这个程序没有代码签名，Windows SmartScreen 可能会发出警告：请选择 **更多信息 → 仍要运行**。发布页面上列出了 SHA256 校验值，你可以据此确认下载的文件就是由本仓库构建的（见 [SECURITY.md](SECURITY.md)）。
2. 安装程序会显示安装位置（仅为你的 Windows 账户安装：无需管理员权限，无需 .NET，无需联网）和三个开关：**随 Windows 启动**、**“开始”菜单项** 和 **桌面快捷方式**。点击 **安装**，然后点击 **启动 Display Warden**。
3. Display Warden 的窗口会打开，右下角的通知区域会出现一个带有两个屏幕的图标（可能藏在 **^** 后面）。
4. 打开所有屏幕，并在 Windows 的显示设置中把它们设置成你想要的样子。
5. 在窗口中点击 **保存布局**。

<img src="../../docs/setup.png" width="480" alt="安装程序：安装文件夹、开关“随 Windows 启动”“开始”菜单项和桌面快捷方式，以及“安装”按钮">

你也可以跳过安装程序：同一个发布页面上的 `DisplayWarden-<version>-portable.exe` 就是单独的程序。把它放进一个长期保留的文件夹，例如 `C:\Tools`，然后启动它；**随 Windows 启动** 这时是窗口中的一个开关。

从此以后：

- 某个屏幕关闭：只要已保存布局中有屏幕缺失，Display Warden 就会等待，什么也不改。
- 屏幕重新开启：大约 3 秒后，已保存的布局会被重新设置。短暂闪烁是正常的。
- 所有屏幕都开着时，你自己改了布局（旋转屏幕、换分辨率、Win+P）：同样会被恢复，并有一条通知告诉你。单击通知，一键就能保留你的改动，或者在你继续调整时暂停 Display Warden。
- 你在 Display Warden 没有运行时改了布局：下次启动时会恢复已保存的布局，同样可以通过通知保留你的改动。
- 某个游戏以独占全屏方式更改了分辨率：Display Warden 不会干预，直到游戏结束。

## 窗口

点击图标或它的某条通知会打开窗口；再次启动 Display Warden 也一样。窗口里显示：

- **已保存的布局**：以屏幕小地图的形式显示，并注明保存时间，旁边是 **重新保存**。
- **状态：** 一切与已保存的一致、正在等待屏幕、有差异、已暂停或出错。窗口打开时，“显示布局已恢复”这类提示会出现在这里。
- **三个开关：** 自动恢复、显示通知、随 Windows 启动。
- **打开日志文件**、**立即恢复**、一个语言菜单（会记住供下次使用）以及指向本页面的链接。
- 你的改动被撤销后：**保留我的改动** 会重新设置并保存它；**暂停** 会在你继续调整时停止监视，之后 **保存新布局** 会保存它并重新开始监视，或者 **取消** 把已保存的布局恢复回来。

关闭窗口（**×**、Esc 或 Alt+F4）只是把它隐藏：Display Warden 会继续在通知区域监视。要退出，请右键单击图标 → **退出**。

## 菜单

右键单击图标（或用键盘选中它，然后按 Shift+F10 或菜单键）。

| 菜单项 | 作用 |
|---|---|
| **打开 Display Warden** | 打开窗口。单击图标效果相同。 |
| **保存当前布局** | 记住现在的布局，并替换旧的。 |
| **立即恢复布局** | 立刻设置已保存的布局。双击图标效果相同。 |
| **自动恢复** | 关闭 = 暂停。如果你想暂时使用另一种布局，这会很方便。 |
| **显示通知** | 打开或关闭“显示布局已恢复”这类小提示。错误提示始终会显示。 |
| **随 Windows 启动** | 在你登录时启动 Display Warden（仅对你的用户生效）。 |
| **打开日志文件** | Display Warden 看到了什么、做了什么，附带时间。提交错误报告时请附上它。 |
| **打开数据文件夹** | `%APPDATA%\DisplayWarden`，里面有已保存的布局和日志。 |

只要自动恢复处于开启状态且所有屏幕都在，布局的**每一次**改动都会被撤销，你自己的改动也不例外：Display Warden 无法知道是谁做的改动。不过它会用一条通知告诉你；单击通知，然后选择 **保留我的改动**。或者改好之后，再次选择 **保存当前布局**。

## 保存和恢复的内容

包括：哪些屏幕处于开启状态、哪些屏幕镜像哪些屏幕、每个屏幕的位置、分辨率、刷新率、旋转方向以及主屏幕。它**不会**改动 HDR、颜色设置、缩放（DPI）以及你的窗口所在位置。

屏幕是根据显卡和所接的端口来识别的，而不是根据名称。把屏幕换到另一个端口，就算作另一个屏幕：重新接线后请再保存一次布局。

## 命令行

| 命令 | 作用 |
|---|---|
| `DisplayWarden.exe --save` | 保存当前布局并退出。 |
| `DisplayWarden.exe --restore` | 设置一次已保存的布局并退出（退出码 0 = 完成）。 |
| `DisplayWarden.exe --lang de` | 使用与 Windows 不同的语言启动（或使用在窗口中选择的语言）。 |
| `DisplayWarden.exe --autostart` | 在通知区域启动，不打开窗口。**随 Windows 启动** 使用的就是它。 |
| `DisplayWarden-<version>-setup.exe --quiet` | 不显示窗口地安装（退出码 0 = 完成）。按需添加 `--dir <文件夹>`、`--no-startup`、`--no-menu`、`--desktop` 或 `--lang <代码>`。 |
| `uninstall.exe --uninstall --quiet` | 在安装文件夹中：不显示窗口地移除 Display Warden。添加 `--purge` 可同时删除已保存的布局和日志。 |

## 不借助任何软件

没办法让 Windows 无视一个关闭的屏幕，但屏幕本身或一个小适配器可以让热插拔信号保持存在：

- **屏幕自带的菜单：** 许多显示器有类似 *Deep Sleep*、*Auto standby* 或 *DP/HDMI power saving* 的选项。把它**关闭**，通常能让 Windows 在屏幕关闭时仍然看得到它。
- **EDID 模拟器**（也叫 *HDMI 假负载* 或 *热插拔阻断器*）：接在电脑和屏幕之间的小适配器，它会始终告诉电脑“这里有一个屏幕”。这样 Windows 就永远不会重新整理任何东西。

Display Warden 和这两种办法可以很好地配合。

## 类似工具

| 工具 | 自动恢复 | 镜像 |
|---|---|---|
| [MonitorAnchor](https://github.com/guscatalano/MonitorAnchor) | 是 | 否 |
| [DisplayMagician](https://github.com/terrymacdonald/DisplayMagician) | 否，按快捷方式 | 是 |
| [Monitor Profile Switcher](https://monitorswitcher.sourceforge.io/) | 否，按点击 | 未提及 |
| [NirSoft MultiMonitorTool](https://www.nirsoft.net/utils/multi_monitor_tool.html) | 否，按命令 | 否 |
| [DisplayFusion](https://www.displayfusion.com/)（付费） | 通过触发器 | 是 |

之所以有 Display Warden，是因为它们都没能为它所针对的环境同时做到这两点。

## 隐私

Display Warden 不会向任何地方发送任何数据，也不建立任何网络连接，安装程序同样如此。它从 Windows 读取屏幕布局，并向 `%APPDATA%\DisplayWarden` 写入两个文件：已保存的布局和一个日志。它的设置（包括在窗口中选择的语言）保存在注册表的 `HKEY_CURRENT_USER\Software\DisplayWarden` 下，开机自启动项在 `...\CurrentVersion\Run` 下。

安装程序会把程序和 `uninstall.exe` 放进 `%LOCALAPPDATA%\Programs\Display Warden`（或你选择的文件夹），把你选择的快捷方式放进“开始”菜单和桌面，并把 **设置 → 应用** 所用的条目写入 `HKEY_CURRENT_USER\...\CurrentVersion\Uninstall\DisplayWarden`。这一切都只属于你的 Windows 账户。

## 移除方法

**通过安装程序安装的：** 设置 → 应用 → 已安装的应用 → Display Warden → **卸载**。卸载程序会移除程序、它的快捷方式和开机自启动项；勾选 **同时删除已保存的布局和日志文件**，就不会留下任何东西。

**只有 exe 的：** 右键单击 → 关闭 **随 Windows 启动** → **退出**。然后删除 exe 和文件夹 `%APPDATA%\DisplayWarden`。唯一剩下的是上面提到的设置项，你可以用注册表编辑器把它删除。

## 项目统计

Display Warden 现在有多大，请见[英文 README](../../README.md#project-statistics)（那里的数字会自动保持最新）。

## 自行构建

见 [CONTRIBUTING.md](CONTRIBUTING.md#构建)。简单来说：用 MinGW-w64 运行 `sh build.sh`。
