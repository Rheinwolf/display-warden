<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# 无障碍

<!-- languages -->
[English](../../ACCESSIBILITY.md) · **简体中文** · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · [日本語](../ja/ACCESSIBILITY.md) · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](../../ACCESSIBILITY.md)为准。

Display Warden 应该能被尽可能多的人使用。本页说明它目前支持什么、已知的局限是什么，以及如何报告障碍。

## 它能做什么

- **Windows 自带的菜单和通知：** 托盘菜单和提示都是标准的 Windows 控件，所以讲述人或 NVDA 这样的屏幕阅读器可以朗读它们，它们也会跟随 Windows 的文字大小和对比度主题。（在深色模式下菜单仍是浅色，和许多经典的 Windows 菜单一样。）
- **键盘：** 每个菜单项都有一个带下划线的字母。不用鼠标就能到达图标：按 **Win + B**，用方向键选中图标（需要时按 **Enter** 展开隐藏的图标），然后按 **Enter**、**Shift + F10** 或菜单键。
- **文字，而不只是符号：** 菜单用文字说明保存了什么（“已保存：Monitor = TV (镜像)”），菜单项旁边的勾选标记也会被朗读为“已选中”。
- **没有时间压力：** 没有什么需要快速反应。提示会自行消失，但 Display Warden 做过的事也都写在日志文件里。
- **更少的意外：** 关闭 **显示通知** 后，Display Warden 会静默工作，只在出问题时才出声。
- **命令行：** `--save` 和 `--restore` 可以放到快捷方式、热键或宏键上，这样完全不需要托盘图标。
- **语言：** 程序会跟随 Windows 的显示语言；`--lang` 可以选择另一种。

## 已知的局限

- 托盘图标本身很小，只显示一幅图；把鼠标悬停在上面可以看到它的名称和状态。
- 恢复布局时屏幕会短暂变黑，和在显示设置中做任何改动时一样。这无法避免；如果它让你不舒服，可以关闭 **自动恢复**，并在方便时使用 **立即恢复布局**。

## 报告障碍

如果有什么东西你用起来很困难或根本用不了，请提交一个 [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)，并描述你尝试了什么，以及你使用什么辅助技术。无障碍方面的报告会和错误一样对待。
