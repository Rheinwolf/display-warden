<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# 参与贡献

<!-- languages -->
[English](../../CONTRIBUTING.md) · **简体中文** · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · [日本語](../ja/CONTRIBUTING.md) · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](../../CONTRIBUTING.md)为准。

感谢你愿意帮忙！Display Warden 是一个小小的业余项目，所以每一份错误报告、每一处翻译修正和每一个想法都受欢迎。

在 Issue、讨论和 Pull request 中，请遵守[行为准则](CODE_OF_CONDUCT.md)。

## 报告错误

用 **Bug report** 表单提交一个 [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)，并写明：

- Display Warden 的版本（在窗口标题旁边，或把鼠标悬停在托盘图标上），
- 你是用安装程序安装的，还是单独使用 `DisplayWarden-<version>-portable.exe`，
- 你的 Windows 版本和显卡，
- 你的屏幕以及它们是怎么连接的（例如“4K 显示器通过 DisplayPort，电视通过 AV 功放用 HDMI 连接”），
- 你做了什么、发生了什么、你原本期望什么；如果显示不对，附上截图会有帮助，
- 日志文件中的相关行（窗口中的 **打开日志文件**，或右键单击图标 → **打开日志文件**）。

如果有什么东西很难用或根本用不了，例如用键盘或屏幕阅读器时，请用 **Accessibility barrier**（报告障碍）表单提交，见 [ACCESSIBILITY.md](ACCESSIBILITY.md)。所有表单都可以用你自己的语言填写。

> [!NOTE]
> 日志中包含你的屏幕名称和显卡的设备路径，没有任何个人信息。不过在发布之前，还是请你先看一眼。

安全问题请走 [SECURITY.md](SECURITY.md) 中的私密渠道，不要发公开的 Issue。

## 翻译

程序使用 Windows 的语言，英语作为后备。它所有的文字都在 [`src/strings.c`](../../src/strings.c) 中，每种语言一个块，英语在最前面作为参照：

- 保留每一条文字。缺少的会退回到英语，而且下面的检查会失败。
- 完全按原样、按相同顺序保留占位符（`%s`）。
- 保留标记菜单快捷字母的 `&`，并选一个在菜单中唯一的字母。
- ASCII 之外的字符请写成 `\x` 转义（`\x00e4` 代表 ä），这样文件仍然是纯 ASCII。紧跟在转义后面的字母或数字必须另起一个字符串片段：`L"\x00e4" L"hle"`。
- 使用 Windows 自己在显示设置中用你的语言所用的词。

### 文档

README、本文件、[SECURITY.md](SECURITY.md)、[ACCESSIBILITY.md](ACCESSIBILITY.md)、[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) 以及 [`wiki/`](../../wiki) 中的 Wiki 页面都有翻译。这些翻译是在 AI 的帮助下完成的，英语仍然是主版本。文档的翻译放在 [`translations/`](..) 中，每种语言一个文件夹，文件名与英文相同。某种语言的 Wiki 页面放在 `wiki/<code>/` 中，并以它的语言代码结尾，例如 `FAQ-de.md`。

- 修正翻译请提交只改动该文件的 Pull request。
- 请保持第一行（`<!-- translation: ... -->`）、语言栏和链接原样不动。
- 第一行包含这份翻译所依据的英文文本的校验值。英文文本一变，下面的检查就会失败，直到每份翻译都跟上，所以它们不会落后。如果你修改了某个英文文档，请在你的 Pull request 中说明；你不必自己去翻译它。
- Issue、讨论和 Pull request 可以用你自己的语言来写。

## 代码

整个程序是使用 Windows API 的纯 C，没有框架，也没有其他库。窗口用 GDI+ 绘制，它是 Windows 的一部分：

| 文件 | 内容 |
|---|---|
| [`src/topology.c`](../../src/topology.c) | 作为数据的布局：比较、描述、检查哪些屏幕在线、保存到文件并读回，以及为窗口准备的屏幕小地图。不含 Windows 调用，因此在哪里都能测试。 |
| [`src/display.c`](../../src/display.c) | 与 Windows 对话：`QueryDisplayConfig`、`SetDisplayConfig`、`DisplayConfigGetDeviceInfo`。 |
| [`src/main.c`](../../src/main.c) | 托盘图标、菜单、各种事件（`WM_DISPLAYCHANGE`、显示器接入与移除、唤醒、解锁）、日志、设置。 |
| [`src/window.c`](../../src/window.c) | Display Warden 窗口：显示 `main.c` 交给它的内容，并告诉 `main.c` 点击了什么。 |
| [`src/setup.c`](../../src/setup.c) | 安装程序和卸载程序（`DisplayWarden-setup.exe`，里面带着 `DisplayWarden.exe`，见 [`res/setup.rc`](../../res/setup.rc)）。 |
| [`src/ui.c`](../../src/ui.c) | 两个窗口共用的外观：颜色、字体、画在真正的 Windows 控件之上的按钮和开关、缩放、从右到左。 |
| [`src/strings.c`](../../src/strings.c) | 程序和安装程序的所有文字，按语言划分。 |
| [`tests/test_topology.c`](../../tests/test_topology.c) | 用虚构布局对 `topology.c` 做的测试。 |
| [`tests/preview.c`](../../tests/preview.c) | 把两个窗口在所有状态下画成图片（`build/preview.exe <文件夹> [缩放]`），无需安装任何东西。 |

要紧的规则：

- **纯逻辑放进 `topology.c`**，这样不用真实的屏幕也能测试。
- **不联网、不引入新程序、不要管理员权限。** 其他任何做法都需要非常充分的理由，并更新 README 的隐私部分和 SECURITY.md。
- **绝不要把与硬件不符的布局发给 Windows。** 拿不准时什么都不做，并把原因写进日志。
- 代码注释、日志行、提交信息和文档使用**英语**。源文件是纯 ASCII。

### 构建

使用 [MinGW-w64](https://www.mingw-w64.org/)，在 Linux 上（`sudo apt install gcc-mingw-w64-x86-64`），或在 Windows 上的 [MSYS2](https://www.msys2.org/) MinGW64 终端中（`pacman -S mingw-w64-x86_64-gcc`），或使用 [WinLibs](https://winlibs.com/)（把它的 `bin` 文件夹放进 `PATH`，例如在 Git Bash 中）：

```sh
sh build.sh
```

这会构建出 `build/DisplayWarden.exe`，然后是带着该程序的 `build/DisplayWarden-setup.exe`，以及 `build/test_topology.exe` 和 `build/preview.exe`。警告按错误处理。正式版本也是由 GitHub Actions 用同样的方式构建的。

### 测试

所有检查，在仓库文件夹中运行：

```sh
python3 .github/check.py      # repository, versions, texts, translations
sh tests/run.sh               # logic tests with AddressSanitizer (Linux or macOS)
build/test_topology.exe       # the same tests on Windows, after build.sh
build/preview.exe pictures    # both windows in all states as PNG files, to look at a design change
build/preview.exe --live      # the real windows, painted by Windows, must look like those pictures
```

`check.py` 以“All good”结束，或者指出哪里失败了。`python3 .github/check.py --fix-bars` 会在新增语言时重写语言栏。GitHub 在每次推送和 Pull request 时都会运行所有这些检查（见 [`.github/workflows/check.yml`](../../.github/workflows/check.yml)），其中 Windows 测试运行在真正的 Windows 机器上。在那里 GitHub 还会静默安装安装程序，检查每个文件、注册表值和快捷方式，再把它卸载，把真实的窗口与图片做比较，并把所有图片保留一周（构件 `pictures`）。

自动测试做不到的，是真正地把屏幕关掉再打开。所以如果你改动了 `display.c` 或 `main.c`，请在 Pull request 中说明你用哪些屏幕试过。如果你改动了窗口或安装程序，请完成 [ACCESSIBILITY.md](ACCESSIBILITY.md) 中的检查。

### 版本

`main` 上的每一次提交都是一个新版本，每个版本都会由 GitHub Actions（[`release.yml`](../../.github/workflows/release.yml)）自动获得以下全部内容：

- **Release：** 运行检查，构建程序，创建标签 `vX.Y.Z` 和发布页面，发布说明取自 `CHANGELOG.md` 中该版本的部分，并附上 `DisplayWarden-X.Y.Z-setup.exe`、`DisplayWarden-X.Y.Z-portable.exe` 及它们的 SHA256 校验值。缺少更新日志部分会让发布失败。
- **Package：** npm 包 `@rheinwolf/display-warden` 在 GitHub Packages 上的 X.Y.Z 版本，包含该标签的源代码和其发布页面中的 exe 和安装程序。缺失的版本会被补上，从不删除任何东西。
- **Deployment：** 发布运行就是一次向环境 `release` 的部署，并与发布页面关联，这样仓库的 *Deployments* 列表会显示每一个版本。
- **项目条目：** Pull request 会通过项目内置的 *Auto-add to project* 工作流进入 GitHub 项目 *Display Warden*。

Dependabot 负责让 GitHub Actions 保持最新。

每次发布都会在以下所有位置修改版本，`check.py` 会确保它们一致：

- `src/version.h`（四行）
- `README.md` 和 `translations/*/README.md` 中的 `**Version x.y.z**` 行
- `SECURITY.md` 及其翻译的表格中的受支持版本
- `CHANGELOG.md` 顶部的新条目

因为每个合并的 Pull request 都是一次发布，所以只要 Pull request 的版本不高于 `main` 上的版本，它的检查就会失败。如果你不确定该用哪个编号，就留着不动：维护者会在合并前设置。

## Pull request

保持小而专注于一件事，描述改了什么以及为什么，并填写模板中的检查清单。

每一项改动，包括维护者的，都以恰好一个提交的形式通过 Pull request 进入 `main`，每个合并的 Pull request 都会成为一个有独立版本号的发布。

提交贡献，即表示你同意你的作品以项目的 [MIT 许可证](../../LICENSE)发布，并遵守[行为准则](CODE_OF_CONDUCT.md)。
