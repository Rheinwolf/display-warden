<!-- translation: SECURITY.md cb1d2cc008419ec7 -->
# セキュリティポリシー

<!-- languages -->
[English](../../SECURITY.md) · [简体中文](../zh-Hans/SECURITY.md) · [हिन्दी](../hi/SECURITY.md) · [Español](../es/SECURITY.md) · [العربية](../ar/SECURITY.md) · [Français](../fr/SECURITY.md) · [বাংলা](../bn/SECURITY.md) · [Português](../pt/SECURITY.md) · [Русский](../ru/SECURITY.md) · [Bahasa Indonesia](../id/SECURITY.md) · [اردو](../ur/SECURITY.md) · [Deutsch](../de/SECURITY.md) · **日本語** · [Italiano](../it/SECURITY.md) · [Polski](../pl/SECURITY.md) · [Nederlands](../nl/SECURITY.md)
<!-- /languages -->

> [!NOTE]
> この翻訳は AI の助けを借りて作成されました。正式な内容は[英語の原文](../../SECURITY.md)です。

## サポート対象のバージョン

修正が提供されるのは最新のリリースだけです。

| バージョン | サポート |
|---|---|
| 0.2.x | あり |
| それより古いもの | なし、更新してください |

## 問題を報告する

セキュリティの問題は、公開の Issue ではなく**非公開**で報告してください。Security タブの [Report a vulnerability](https://github.com/Rheinwolf/display-warden/security/advisories/new) を使ってください。できるだけ早くお返事しますが、趣味のプロジェクトなので数日かかることがあります。

## Display Warden が PC で行うこと

通常のユーザー権限で動く 1 つの exe です。管理者権限を求めることはなく、それはセットアップも同じです。

- Windows のディスプレイ設定が使うものと同じ Windows 関数 `QueryDisplayConfig`、`SetDisplayConfig`、`DisplayConfigGetDeviceInfo` で、ディスプレイのレイアウトを読み取り、設定します。
- `%APPDATA%\DisplayWarden` に 2 つのファイルを書き込みます。`layout.dat` (保存したレイアウト) と `log.txt` (最大 1 MB で、超えると新しいものを作り、前のものを `log.txt.old` として残します)。
- 設定は `HKEY_CURRENT_USER\Software\DisplayWarden` に保存します。自動起動のエントリは、あなたがオンにした場合に限り、`HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Run` に作ります。
- **ネットワーク接続は行わず**、他のプログラムも起動しません。ただし **ログファイルを開く** と **データフォルダーを開く** は、ファイルやフォルダーをいつも使っているプログラムで開くよう Windows に依頼すること、そしてウィンドウ内のリンクがこのプロジェクトのページをブラウザーで開くことは例外です。

## セットアップが行うこと

`DisplayWarden-<version>-setup.exe` はプログラムを内部に抱えていて、あなたの Windows アカウント専用にインストールします。

- `DisplayWarden.exe` と自分自身 (`uninstall.exe` として) を、`%LOCALAPPDATA%\Programs\Display Warden` または選んだフォルダーにコピーします (ドライブ文字のあるドライブ上のフォルダーに限ります。ネットワーク パス、`..`、変わった文字は拒否されます)。実行中の Display Warden は先に終了され、新しいプログラムは古いものの隣に書き込まれてから名前を引き継ぐので、更新に失敗しても書きかけのプログラムが残ることはありません。
- **設定 → アプリ** 用のエントリを `HKEY_CURRENT_USER\Software\Microsoft\Windows\CurrentVersion\Uninstall\DisplayWarden` に書き込みます。希望した場合は自動起動のエントリと、選んだショートカットも作ります。あなた自身のユーザー フォルダーとレジストリの外には何もしません。
- アンインストーラーは、セットアップが置いたファイルだけを削除し、自動起動のエントリはインストール先のフォルダーを指している場合にだけ削除します。**保存したレイアウトとログ ファイルも削除する** を選ぶと、`%APPDATA%\DisplayWarden` と設定も削除します。実行中のプログラムは自分自身を削除できないため、非表示の `cmd.exe` が 2 秒後に `uninstall.exe` と空になったフォルダーを削除します。
- ネットワーク接続は行わず、何もダウンロードしません。

## 自分自身を守る仕組み

- **DLL の差し込みなし:** Windows の DLL は `System32` からのみ読み込まれ、exe をダウンロードしたフォルダーからは決して読み込まれません。プログラムがインポートするのは、Windows が常に `System32` から取る DLL (「Known DLLs」) と、マニフェストが Windows の side-by-side ストアから取る共通コントロールだけで、それ以外の DLL はあとから `System32` からのみ読み込まれます。GitHub はプッシュのたびに、両方のプログラムのインポート一覧を確認します。
- **保存したレイアウトは使う前に検査される:** `layout.dat` は、サイズ、バージョン、構造体のサイズがぴったり正しく、中のすべての参照が有効な場所を指し、すべての名前に終端がある場合にだけ読み込まれます。壊れたファイルや差し込まれたファイルは無視され、一部だけ使われることはありません。`tests/` のテストは、わざと壊したファイルを読み込ませます。
- **ハードウェアに合わないレイアウトは使わない:** レイアウトは、その中のすべてのグラフィックスカードがデバイスパスで見つかった場合にだけ Windows に送られます。そうでなければ Display Warden は何もせず、理由をログに書きます。
- **ちらつきのループなし:** 定着しないレイアウトは最大 3 回まで試され、そのあと Display Warden は接続中のディスプレイが変わるまで待ちます。
- **安全な保存:** 新しいレイアウトは新しいファイルに書き込まれ、そのあとでそのファイルが名前を引き継ぎます。そのため、保存中にクラッシュしても、書きかけのレイアウトが残ることはありません。
- **テスト済みのインストール:** プッシュのたびに、GitHub は本物の Windows マシンでセットアップをサイレントでインストールし、すべてのファイル、レジストリ値、ショートカットを確認し、アンインストールして、何も残っていないことを確認します。
- **堅牢化したビルド:** 両方のプログラムは ASLR (ハイエントロピーを含む)、DEP、スタック保護、`_FORTIFY_SOURCE` を有効にしてビルドされ、警告はエラーとして扱われ、GitHub Actions は完全なコミットに固定されています。

## プログラムにはコード署名がありません

コード署名は毎年お金がかかるため、セットアップも exe も署名されておらず、Windows SmartScreen が警告を出すことがあります。すべてのリリースには、このリポジトリのコードから GitHub Actions がビルドしたセットアップとポータブル版 exe の SHA256 チェックサムが載っています。ダウンロードしたものを確認するには、PowerShell で次のようにします。

```powershell
Get-FileHash .\DisplayWarden-*-setup.exe -Algorithm SHA256
```

結果は、リリースにある `DisplayWarden-<version>-setup.exe` の行と同じでなければなりません (exe 単体の場合は `DisplayWarden-<version>-portable.exe`)。

## ログに含まれるもの

時刻、ディスプレイの名前 (ディスプレイが報告するとおりのもの)、グラフィックスカードのデバイスパス、数値で表したレイアウトです。ユーザー名、フォルダーのパス、ファイルやウィンドウに関する情報は含まれません。
