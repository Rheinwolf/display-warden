<!-- translation: SECURITY.md 81516e1f855e91f8 -->
# 安全政策

<!-- languages -->
[English](../../SECURITY.md) · **简体中文** · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · [日本語](../ja/SECURITY.md) · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](../../SECURITY.md)为准。

## 受支持的版本

只有最新的发布版本会得到修复。

| 版本 | 是否受支持 |
|---|---|
| 0.0.x | 是 |
| 更旧的 | 否，请更新 |

## 报告问题

请**私下**报告安全问题，不要发公开的 Issue：请使用 Security 标签页上的 [Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new)。你会尽快得到答复；这是一个业余项目，所以可能需要几天。

## Display Warden 在你的电脑上做什么

它是一个以你的普通用户权限运行的 exe。它从不要求管理员权限。

- 它用 Windows 函数 `QueryDisplayConfig`、`SetDisplayConfig` 和 `DisplayConfigGetDeviceInfo` 读取和设置屏幕布局，这些正是 Windows 显示设置所使用的函数。
- 它向 `%APPDATA%\DisplayWarden` 写入两个文件：`layout.dat`（已保存的布局）和 `log.txt`（最大 1 MB，超过后会新建一个，并把上一个保留为 `log.txt.old`）。
- 它把设置保存在 `HKEY_CURRENT_USER\Software\DisplayWarden` 下，并且仅在你打开时，才在 `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run` 下写入一个开机自启动项。
- 它**不建立网络连接**，也不启动其他程序，只是 **打开日志文件** 和 **打开数据文件夹** 会请 Windows 用你常用的程序打开该文件或文件夹。

## 它如何保护自己

- **防止 DLL 植入：** Windows 的 DLL 只会从 `System32` 加载，绝不会从下载 exe 的那个文件夹加载。
- **已保存的布局在使用前会经过检查：** 只有当大小、版本和结构大小完全正确，其中每一个引用都指向有效位置，并且每个名称都有结尾时，才会读取 `layout.dat`。损坏的或被植入的文件会被忽略，绝不会只用一半。`tests/` 中的测试会故意给它喂入损坏的文件。
- **不会对你的硬件使用错误的布局：** 只有当其中每个显卡都能通过设备路径重新找到时，才会把布局发给 Windows。否则 Display Warden 什么也不做，并把原因写进日志。
- **没有闪烁循环：** 一个设置后不能保持的布局最多会尝试 3 次，然后 Display Warden 会等到所连接的屏幕发生变化。
- **安全保存：** 新布局会先写入一个新文件，然后由它接替原名，所以保存过程中即使崩溃，也不会留下写了一半的布局。
- **加固的构建：** exe 使用 ASLR（含高熵）、DEP、堆栈保护和 `_FORTIFY_SOURCE` 构建，警告按错误处理，GitHub Actions 固定到完整的提交。

## exe 没有代码签名

代码签名每年都要花钱，所以 exe 没有签名，Windows SmartScreen 可能会发出警告。每个发布版本都会列出 exe 和 zip 的 SHA256 校验值，它们由 GitHub Actions 根据本仓库中的代码构建。要检查你的下载，请在 PowerShell 中运行：

```powershell
Get-FileHash .\DisplayWarden.exe -Algorithm SHA256
```

结果必须与发布页面上 `DisplayWarden.exe` 那一行相同。

## 日志里有什么

时间、你的屏幕的名称（按屏幕自己报告的）、你的显卡的设备路径，以及用数字表示的布局。没有用户名，没有文件夹路径，也没有任何关于你的文件或窗口的内容。
