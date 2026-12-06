<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# 故障排除

<!-- languages -->
[English](Troubleshooting) · **简体中文** · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · [日本語](Troubleshooting-ja) · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> 本翻译在 AI 的帮助下完成。以[英文原文](Troubleshooting)为准。

大多数答案都在日志里：右键单击托盘图标 → **打开日志文件**。每一行都以时间开头，所以请找到事情发生的那一刻。

## 屏幕重新开启后什么都没发生

- 图标在吗？把鼠标悬停在上面时，它写的是 *监控中* 吗？*已暂停* 表示 **自动恢复** 是关闭的。
- 那个时间点日志里有 `Event: display changed` 吗？如果没有，说明 Windows 没有报告变化。请试试 **立即恢复布局**。
- 日志里出现 `Layout differs (attempt 3)`，之后就没有了：三次尝试都没能保持住，所以 Display Warden 会等待所连接屏幕的下一次变化。`is:` 和 `should be:` 这两行显示有什么不同，`SetDisplayConfig:` 显示 Windows 的回答。

## “并非所有屏幕都已连接”

Windows 看不到已保存布局中的某个屏幕。中间有 AV 功放时，功放可能比电视多需要几秒钟。如果屏幕确实是开着的却仍然缺失，请重新保存布局：它可能插在了与之前不同的端口上。

## “恢复失败”

请在日志里找 `SetDisplayConfig:` 这一行。常见的回答：

| 数字 | 含义 | 该怎么做 |
|---|---|---|
| 87 | Windows 不接受这个布局 | 打开所有屏幕后重新保存布局 |
| 31 | 显卡驱动拒绝了它 | 更新驱动，然后重新保存 |
| 5 | 拒绝访问 | 发生在锁屏界面或远程桌面会话中；你回来之后会再次尝试 |

`A graphics card of the saved layout is not there` 表示显卡被更换了，或被移到了另一个插槽：请重新保存布局。

## 恢复布局时屏幕会闪烁

这是正常的，在 Windows 设置中改动布局时也会这样。每次恢复会发生一次，连续最多 3 次。

## Windows SmartScreen 或我的杀毒软件对 exe 发出警告

这个 exe 没有代码签名，所以 Windows 还不认识它。请对照发布页面核对 SHA256 校验值（见 SECURITY.md），然后选择 **更多信息 → 仍要运行**。

## 还是没解决？

用错误报告表单提交一个 [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose)，并粘贴日志中的相关行。
