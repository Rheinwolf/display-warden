<!-- translation: CONTRIBUTING.md 6dc0f0f6e7b44021 -->
# コントリビュート

<!-- languages -->
[English](../../CONTRIBUTING.md) · [简体中文](../zh-Hans/CONTRIBUTING.md) · [हिन्दी](../hi/CONTRIBUTING.md) · [Español](../es/CONTRIBUTING.md) · [العربية](../ar/CONTRIBUTING.md) · [Français](../fr/CONTRIBUTING.md) · [বাংলা](../bn/CONTRIBUTING.md) · [Português](../pt/CONTRIBUTING.md) · [Русский](../ru/CONTRIBUTING.md) · [Bahasa Indonesia](../id/CONTRIBUTING.md) · [اردو](../ur/CONTRIBUTING.md) · [Deutsch](../de/CONTRIBUTING.md) · **日本語** · [Italiano](../it/CONTRIBUTING.md) · [Polski](../pl/CONTRIBUTING.md) · [Nederlands](../nl/CONTRIBUTING.md)
<!-- /languages -->

> [!NOTE]
> この翻訳は AI の助けを借りて作成されました。正式な内容は[英語の原文](../../CONTRIBUTING.md)です。

手伝ってくださるとのこと、ありがとうございます！Display Warden は小さな趣味のプロジェクトなので、バグ報告、翻訳の修正、アイデアのどれも歓迎です。

Issue、ディスカッション、Pull request では、[行動規範](CODE_OF_CONDUCT.md)を守ってください。

## バグを報告する

**Bug report** フォームで [Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) を作成し、次の内容を書いてください。

- Display Warden のバージョン (ウィンドウのタイトルの横に表示されます。またはタスクトレイのアイコンにマウスを重ねても表示されます)、
- セットアップでインストールしたか、`DisplayWarden-<version>-portable.exe` を単体で使っているか、
- Windows のバージョンとグラフィックスカード、
- ディスプレイの構成と接続方法 (たとえば「4K モニターは DisplayPort、テレビは AV レシーバー経由で HDMI」)、
- 何をしたか、何が起きたか、何を期待していたか。見た目がおかしい場合はスクリーンショットがあると助かります、
- ログファイルの該当行 (ウィンドウの **ログファイルを開く**、またはアイコンを右クリック → **ログファイルを開く**)。

キーボードやスクリーン リーダーなどで使いにくい、または使えない場合は、**Accessibility barrier** (障壁の報告) フォームを使ってください。[ACCESSIBILITY.md](ACCESSIBILITY.md) を参照してください。すべてのフォームは、ご自身の言語で記入してかまいません。

> [!NOTE]
> ログには、ディスプレイの名前とグラフィックスカードのデバイスパスが含まれますが、個人情報は含まれません。それでも、投稿する前に一度目を通してください。

セキュリティの問題は、公開の Issue ではなく、[SECURITY.md](SECURITY.md) にある非公開の方法で報告してください。

## 翻訳

プログラムは Windows の言語で表示され、フォールバックは英語です。すべてのテキストは [`src/strings.c`](../../src/strings.c) にあり、言語ごとに 1 ブロックで、基準として英語が最初に置かれています。

- すべてのテキストを残してください。足りないものは英語になり、下のチェックも失敗します。
- プレースホルダー (`%s`) は、そのままの形と順序で残してください。
- メニューの文字を示す `&` を残し、メニュー内で重複しない文字を選んでください。
- ASCII 以外の文字は `\x` エスケープで書いてください (ä は `\x00e4`)。こうするとファイルは純粋な ASCII のままになります。エスケープの直後に文字や数字が続く場合は、新しい文字列の断片として始める必要があります: `L"\x00e4" L"hle"`。
- その言語で Windows 自身がディスプレイ設定に使っている言葉を使ってください。

### ドキュメント

README、このファイル、[SECURITY.md](SECURITY.md)、[ACCESSIBILITY.md](ACCESSIBILITY.md)、[CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md)、そして [`wiki/`](../../wiki) の Wiki ページは翻訳されています。翻訳は AI の助けを借りて作られており、英語が主となるバージョンです。ドキュメントの翻訳は [`translations/`](..) にあり、言語ごとに 1 フォルダーで、ファイル名は英語と同じです。ある言語の Wiki ページは `wiki/<code>/` にあり、その言語コードで終わる名前です (例: `FAQ-de.md`)。

- 翻訳の修正は、そのファイルだけを変更する Pull request で行ってください。
- 1 行目 (`<!-- translation: ... -->`)、言語バー、リンクはそのままにしてください。
- 1 行目には、翻訳の元になった英語テキストのチェックサムが入っています。英語のテキストが変わると、すべての翻訳が追いつくまで下のチェックが失敗するので、翻訳が取り残されることはありません。英語のドキュメントを変更した場合は Pull request でそう伝えてください。自分で翻訳する必要はありません。
- Issue、ディスカッション、Pull request は、ご自身の言語で書いてかまいません。

## コード

プログラム全体は、Windows API を使った素の C で、フレームワークも他のライブラリもありません。ウィンドウは Windows に含まれる GDI+ で描画します。

| ファイル | 内容 |
|---|---|
| [`src/topology.c`](../../src/topology.c) | データとしてのレイアウト: 比較、説明、どのディスプレイがあるかの確認、ファイルへの保存と読み戻し、そしてウィンドウ用にディスプレイを小さな地図にしたもの。Windows の呼び出しがないので、どこでもテストできます。 |
| [`src/display.c`](../../src/display.c) | Windows とのやり取り: `QueryDisplayConfig`、`SetDisplayConfig`、`DisplayConfigGetDeviceInfo`。 |
| [`src/main.c`](../../src/main.c) | タスクトレイのアイコン、メニュー、イベント (`WM_DISPLAYCHANGE`、モニターの接続と取り外し、スリープ復帰、ロック解除)、ログ、設定。 |
| [`src/window.c`](../../src/window.c) | Display Warden のウィンドウ: `main.c` から渡されたものを表示し、何がクリックされたかを `main.c` に伝えます。 |
| [`src/setup.c`](../../src/setup.c) | セットアップとアンインストーラー (`DisplayWarden-setup.exe`。中に `DisplayWarden.exe` を抱えています。[`res/setup.rc`](../../res/setup.rc) を参照)。 |
| [`src/ui.c`](../../src/ui.c) | 2 つのウィンドウが共有する見た目: 色、フォント、本物の Windows コントロールの上に描いたボタンとスイッチ、拡大縮小、右から左への表示。 |
| [`src/strings.c`](../../src/strings.c) | プログラムとセットアップのすべてのテキスト (言語別)。 |
| [`tests/test_topology.c`](../../tests/test_topology.c) | 架空のレイアウトを使った `topology.c` のテスト。 |
| [`tests/preview.c`](../../tests/preview.c) | 2 つのウィンドウをすべての状態で画像として描画します (`build/preview.exe <フォルダー> [倍率]`)。何もインストールしません。 |

大事なルール:

- **純粋なロジックは `topology.c` に置きます。** そうすれば実際のディスプレイなしでテストできます。
- **ネットワークアクセスなし、新しいプログラムなし、管理者権限なし。** それ以外には非常に正当な理由と、README のプライバシーの節および SECURITY.md の更新が必要です。
- **ハードウェアに合わないレイアウトを Windows に送らないこと。** 迷ったら何もせず、理由をログに書いてください。
- コードのコメント、ログの行、コミットメッセージ、ドキュメントは**英語**です。ソースファイルは純粋な ASCII です。

### ビルド

[MinGW-w64](https://www.mingw-w64.org/) を使います。Linux では (`sudo apt install gcc-mingw-w64-x86-64`)、Windows では [MSYS2](https://www.msys2.org/) の MinGW64 シェルで (`pacman -S mingw-w64-x86_64-gcc`) 行うか、[WinLibs](https://winlibs.com/) (その `bin` フォルダーを `PATH` に入れます。たとえば Git Bash で) を使います。

```sh
sh build.sh
```

これで `build/DisplayWarden.exe`、次にそれを中に入れた `build/DisplayWarden-setup.exe`、そして `build/test_topology.exe` と `build/preview.exe` がビルドされます。警告はエラーとして扱われます。リリースも GitHub Actions が同じ方法でビルドします。

### テスト

すべてのチェックは、リポジトリのフォルダーで実行します。

```sh
python3 .github/check.py      # repository, versions, texts, translations
sh tests/run.sh               # logic tests with AddressSanitizer (Linux or macOS)
build/test_topology.exe       # the same tests on Windows, after build.sh
build/preview.exe pictures    # both windows in all states as PNG files, to look at a design change
build/preview.exe --live      # the real windows, painted by Windows, must look like those pictures
```

`check.py` は「All good」で終わるか、失敗した項目を知らせます。`python3 .github/check.py --fix-bars` は、言語が追加されたときに言語バーを書き換えます。GitHub は、プッシュと Pull request のたびにこれらをすべて実行します ([`.github/workflows/check.yml`](../../.github/workflows/check.yml) を参照)。Windows のテストは本物の Windows マシンで実行されます。そこで GitHub はセットアップもサイレントでインストールし、すべてのファイル、レジストリ値、ショートカットを確認し、もう一度アンインストールし、本物のウィンドウと画像を比較して、すべての画像を 1 週間保存します (アーティファクト `pictures`)。

自動テストにできないのは、本物のディスプレイの電源を切ったり入れたりすることです。そのため `display.c` や `main.c` を変更する場合は、どのディスプレイで試したかを Pull request に書いてください。ウィンドウやセットアップを変更する場合は、[ACCESSIBILITY.md](ACCESSIBILITY.md) のチェックも行ってください。

### バージョン

`main` へのコミットはすべて新しいバージョンになり、どのバージョンも GitHub Actions ([`release.yml`](../../.github/workflows/release.yml)) によって次のすべてを自動的に受け取ります。

- **Release:** チェックが実行され、プログラムがビルドされ、タグ `vX.Y.Z` とリリースが作成されます。リリースノートには `CHANGELOG.md` のそのバージョンの節が使われ、`DisplayWarden-X.Y.Z-setup.exe`、`DisplayWarden-X.Y.Z-portable.exe`、それらの SHA256 チェックサムが付きます。変更履歴の節がないとリリースは失敗します。
- **Package:** npm パッケージ `@rheinwolf/display-warden` の X.Y.Z バージョンが GitHub Packages に作られます。そのタグのソースと、そのリリースの exe とセットアップが含まれます。そこにないバージョンは追加され、何かが削除されることはありません。
- **Deployment:** リリースの実行は環境 `release` へのデプロイメントで、リリースページにリンクされるため、リポジトリの *Deployments* 一覧にすべてのバージョンが表示されます。
- **プロジェクトの項目:** Pull request は、プロジェクトの組み込みワークフロー *Auto-add to project* によって、GitHub プロジェクト *Display Warden* に追加されます。

Dependabot が GitHub Actions を最新に保ちます。

リリースのたびに、次のすべての場所でバージョンが変更され、`check.py` がそれらの一致を確認します。

- `src/version.h` (4 行)
- `README.md` と `translations/*/README.md` の `**Version x.y.z**` の行
- `SECURITY.md` とその翻訳の表にあるサポート対象バージョン
- `CHANGELOG.md` の先頭の新しい項目

マージされた Pull request はすべてリリースになるため、Pull request のバージョンが `main` のバージョンより高くない間は、その Pull request のチェックは失敗します。どの番号にすればよいか分からない場合は、そのままにしてください。マージの前にメンテナーが設定します。

## Pull request

小さく、1 つのことに絞り、何をなぜ変更したかを説明し、テンプレートのチェックリストに記入してください。

すべての変更は、メンテナーのものも含めて、Pull request を通じてちょうど 1 つのコミットとして `main` に入り、マージされた Pull request はすべて、独自のバージョン番号を持つリリースになります。

コントリビュートすることで、あなたの成果物がプロジェクトの [MIT ライセンス](../../LICENSE)で公開されることに同意したものとし、[行動規範](CODE_OF_CONDUCT.md)に従うものとします。
