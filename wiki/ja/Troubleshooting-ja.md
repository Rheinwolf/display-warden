<!-- translation: Troubleshooting.md 3a3e48b7be534697 -->
# トラブルシューティング

<!-- languages -->
[English](Troubleshooting) · [简体中文](Troubleshooting-zh-Hans) · [हिन्दी](Troubleshooting-hi) · [Español](Troubleshooting-es) · [العربية](Troubleshooting-ar) · [Français](Troubleshooting-fr) · [বাংলা](Troubleshooting-bn) · [Português](Troubleshooting-pt) · [Русский](Troubleshooting-ru) · [Bahasa Indonesia](Troubleshooting-id) · [اردو](Troubleshooting-ur) · [Deutsch](Troubleshooting-de) · **日本語** · [Italiano](Troubleshooting-it) · [Polski](Troubleshooting-pl) · [Nederlands](Troubleshooting-nl)
<!-- /languages -->

> [!NOTE]
> この翻訳は AI の助けを借りて作成されました。正式な内容は[英語の原文](Troubleshooting)です。

答えの多くはログにあります。タスクトレイのアイコンを右クリック → **ログファイルを開く**。各行は時刻で始まっているので、それが起きた時刻を探してください。

## ディスプレイが戻っても何も起きない

- アイコンはありますか? マウスを重ねると *監視中* と表示されますか? *一時停止中* は、**自動で復元** がオフという意味です。
- その時刻のログに `Event: display changed` はありますか? ない場合、Windows が変更を通知しなかったということです。**今すぐレイアウトを復元** を試してください。
- ログに `Layout differs (attempt 3)` があり、その後は何もない場合: 3 回試しても定着しなかったので、Display Warden は接続中のディスプレイが次に変わるのを待っています。`is:` と `should be:` の行で何が違うかが分かり、`SetDisplayConfig:` で Windows の応答が分かります。

## 「すべてのディスプレイが揃っていません」

保存したレイアウトのディスプレイが Windows から見えていません。AV レシーバーが間に入っている場合、レシーバーはテレビより数秒長くかかることがあります。ディスプレイが本当にオンなのになお見つからない場合は、レイアウトをもう一度保存してください。以前とは別のポートに接続されているのかもしれません。

## 「復元できませんでした」

ログで `SetDisplayConfig:` の行を探してください。よくある応答:

| 番号 | 意味 | 対処 |
|---|---|---|
| 87 | Windows がそのままのレイアウトを受け付けない | すべてのディスプレイをオンにして、レイアウトを保存し直す |
| 31 | グラフィックスドライバーが拒否した | ドライバーを更新してから、保存し直す |
| 5 | アクセスが拒否された | ロック画面やリモート デスクトップのセッション中に起こります。あなたが戻ったときに再試行されます |

`A graphics card of the saved layout is not there` は、グラフィックスカードが交換されたか、別のスロットに移されたという意味です。レイアウトを保存し直してください。

## レイアウトの復元時に画面がちらつく

これは正常です。Windows の設定でレイアウトを変更したときにも同じことが起こります。復元 1 回につき 1 回、続けて最大 3 回起こります。

## Windows SmartScreen やウイルス対策ソフトが exe について警告する

exe にはコード署名がないため、Windows はまだこれを知りません。SHA256 チェックサムをリリースのものと照合し (SECURITY.md を参照)、**詳細情報 → 実行** を選んでください。

## それでも解決しませんか?

バグ報告フォームで [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) を作成し、ログの行を貼り付けてください。
