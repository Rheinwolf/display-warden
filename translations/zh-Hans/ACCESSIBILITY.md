<!-- translation: ACCESSIBILITY.md aa57179b2ffeab7f -->
# 无障碍

<!-- languages -->
[English](../../ACCESSIBILITY.md) · **简体中文** · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](../../ACCESSIBILITY.md)为准。

Display Warden 应该能被尽可能多的人使用。本页说明它目前支持什么、已知的局限是什么，以及如何报告障碍。

## 它能做什么

- **窗口和安装程序都可以用键盘操作：** **Tab** 和 **Shift + Tab** 按固定顺序依次经过每个按钮、开关和链接，**Space** 或 **Enter** 按下按钮或切换开关，**Alt** 加带下划线的字母的用法和任何 Windows 对话框一样，**Esc** 关闭。一旦你使用键盘，就会有一个黄铜色的框显示你所在的位置。
- **屏幕阅读器：** 窗口和安装程序中的按钮、开关和文字，在绘制效果的下面都是真正的 Windows 控件，所以讲述人或 NVDA 可以朗读它们的名称、开关是开还是关，以及状态文字。
- **Windows 自带的菜单和通知：** 托盘菜单和提示都是标准的 Windows 控件，所以屏幕阅读器可以朗读它们，它们也会跟随 Windows 的文字大小和对比度主题。（图标的菜单在深色模式下仍是浅色，和许多经典的 Windows 菜单一样。）
- **到达图标：** 按 **Win + B**，用方向键选中图标（需要时按 **Enter** 展开隐藏的图标），然后按 **Enter** 打开窗口，按 **Shift + F10** 或菜单键打开菜单。每个菜单项都有一个带下划线的字母。
- **文字，而不只是颜色：** 窗口中的状态始终有一个用文字写的标题（“正在等待屏幕”），其徽章的颜色只是重复这一点。菜单用文字说明保存了什么（“已保存：Monitor = TV (镜像)”），勾选标记也会被朗读为“已选中”。
- **在任何大小下都清晰：** 窗口和安装程序会跟随每台显示器的缩放比例（100 % 到 300 % 甚至更高），移到缩放比例不同的显示器时依然清晰。
- **从右到左：** 在阿拉伯语和乌尔都语中，窗口和安装程序会像 Windows 那样镜像显示。
- **不想要动效就没有动效：** 在 Windows 设置中关闭 **动画效果**（辅助功能 → 视觉效果）后，窗口出现时不再淡入。
- **没有时间压力：** 没有什么需要快速反应。提示会自行消失，但 Display Warden 做过的事也都写在日志文件里。
- **更少的意外：** 关闭 **显示通知** 后，Display Warden 会静默工作，只在出问题时才出声。
- **命令行：** `--save` 和 `--restore` 可以放到快捷方式、热键或宏键上，这样完全不需要托盘图标。
- **语言：** 程序会跟随 Windows 的显示语言；窗口中的语言菜单或 `--lang` 可以选择另一种。
- **不打开窗口安装：** `DisplayWarden-setup.exe --quiet` 使用默认设置安装，`uninstall.exe --uninstall --quiet` 移除它（见 README）。

## 已知的局限

- 窗口和安装程序有自己的深色配色：它们**不会**切换到 Windows 的对比度主题，它们的文字会随显示器缩放比例变大，但不会随 Windows 单独的 **文本大小** 设置变大。托盘菜单和提示两者都支持，而且窗口能做的一切在那里也都能做，只有选择语言除外（为此有 `--lang`）。
- 托盘图标本身很小，只显示一幅图；把鼠标悬停在上面可以看到它的名称和状态。
- 恢复布局时屏幕会短暂变黑，和在显示设置中做任何改动时一样。这无法避免；如果它让你不舒服，可以关闭 **自动恢复**，并在方便时使用 **立即恢复布局**。

## 报告障碍

如果有什么东西你用起来很困难或根本用不了，请提交一个 [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)，并描述你尝试了什么，以及你使用什么辅助技术。无障碍方面的报告会和错误一样对待。
