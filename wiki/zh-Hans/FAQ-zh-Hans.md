<!-- translation: FAQ.md 75729e1df18dd423 -->
# FAQ

<!-- languages -->
[English](FAQ) · **简体中文** · [हिन्दी](FAQ-hi) · [Español](FAQ-es) · [العربية](FAQ-ar) · [Français](FAQ-fr) · [বাংলা](FAQ-bn) · [Português](FAQ-pt) · [Русский](FAQ-ru) · [Bahasa Indonesia](FAQ-id) · [اردو](FAQ-ur) · [Deutsch](FAQ-de) · [日本語](FAQ-ja) · [Italiano](FAQ-it) · [Polski](FAQ-pl) · [Nederlands](FAQ-nl)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](FAQ)为准。

## 为什么 Display Warden 不能一开始就阻止 Windows 重新整理？

因为是屏幕告诉 Windows 它不在了。关闭的屏幕会撤掉它的*热插拔*信号（HDMI 上这是一根针脚，第 19 脚），而在 Windows 看来，这和拔掉线缆一模一样。没有任何 Windows 设置或注册表项可以忽略它。有帮助的是让这个信号保持存在：在屏幕自带的菜单里关闭 *Deep Sleep* 或类似选项，或者使用 EDID 模拟器。请看 README 中的“不借助任何软件”一节。

## 我的一个屏幕可以随便关，另一个却不行。为什么？

屏幕之间的区别在于“关”到底有多彻底。有些会让电子部分保持清醒，对 Windows 仍然可见，另一些则完全断开。接在 AV 功放后面的显示器，甚至在显示器关闭时仍然可见，因为是功放替它应答的。

## 屏幕关闭期间它会改动我的布局吗？

不会。只要已保存布局中有屏幕缺失，Display Warden 就会等待，什么也不改。Windows 自己的排列会一直保持，直到屏幕回来。

## 我是故意改了布局，结果 Display Warden 又把它改回去了。

它本来就是干这个的。请保存新的布局（右键单击 → **保存当前布局**），或者暂时关闭 **自动恢复**。

## 我能有不同的布局吗，比如一个用来在电视上玩游戏的？

暂时还不行；这是后续版本的一个好主意。在那之前：把 `DisplayWarden.exe --save` 和 `--restore` 放到快捷方式上，或者再用一个像 DisplayMagician 这样的工具来做每个游戏的配置文件。

## 它需要管理员权限或网络吗？

都不需要。

## 它支持 AMD 和 Intel 显卡吗，而不只是 NVIDIA？

它只使用 Windows 自己的显示函数，这些函数对每种显卡的工作方式都一样。目前主要在 NVIDIA 上试用过。

## 它会拖慢我的电脑或游戏吗？

不会。它一直休眠，直到 Windows 报告显示发生变化，并且作为保险每 15 秒查看一次布局，这只需要不到一毫秒的一小部分时间。
