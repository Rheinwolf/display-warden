<!-- translation: ACCESSIBILITY.md 05662709cde6a27b -->
# アクセシビリティ

<!-- languages -->
[English](../../ACCESSIBILITY.md) · [简体中文](../zh-Hans/ACCESSIBILITY.md) · [हिन्दी](../hi/ACCESSIBILITY.md) · [Español](../es/ACCESSIBILITY.md) · [العربية](../ar/ACCESSIBILITY.md) · [Français](../fr/ACCESSIBILITY.md) · [বাংলা](../bn/ACCESSIBILITY.md) · [Português](../pt/ACCESSIBILITY.md) · [Русский](../ru/ACCESSIBILITY.md) · [Bahasa Indonesia](../id/ACCESSIBILITY.md) · [اردو](../ur/ACCESSIBILITY.md) · [Deutsch](../de/ACCESSIBILITY.md) · **日本語** · [Italiano](../it/ACCESSIBILITY.md) · [Polski](../pl/ACCESSIBILITY.md) · [Nederlands](../nl/ACCESSIBILITY.md)
<!-- /languages -->

> [!NOTE]
> この翻訳は AI の助けを借りて作成されました。正式な内容は[英語の原文](../../ACCESSIBILITY.md)です。

Display Warden は、できるだけ多くの人が使えるようにしたいと考えています。このページでは、現在サポートしていること、既知の制限、障壁の報告方法を説明します。

## できること

- **Windows 標準のメニューと通知:** タスクトレイのメニューとメッセージは標準の Windows コントロールなので、ナレーターや NVDA などのスクリーン リーダーが読み上げ、Windows の文字サイズやコントラスト テーマにも従います。(メニューは、従来の多くの Windows メニューと同じく、ダークモードでも明るいままです。)
- **キーボード:** すべてのメニュー項目に下線つきの文字があります。マウスなしでアイコンに移動するには、**Win + B** を押し、矢印キーでアイコンを選び (必要なら **Enter** で隠れているアイコンを開きます)、**Enter**、**Shift + F10**、またはメニューキーを押します。
- **記号だけでなくテキスト:** メニューには、何が保存されているかが言葉で表示され (「保存済み: Monitor = TV (ミラーリング)」)、項目の横のチェックマークも「オン」と読み上げられます。
- **時間のプレッシャーなし:** すばやい反応が必要なことはありません。メッセージは自動的に消えますが、Display Warden が行ったことはログファイルにも書かれています。
- **驚きを減らす:** **通知を表示** をオフにすると、Display Warden は静かに動作し、問題が起きたときだけ知らせます。
- **コマンドライン:** `--save` と `--restore` は、ショートカット、ホットキー、マクロキーに割り当てられるので、タスクトレイのアイコンはまったく不要です。
- **言語:** プログラムは Windows の表示言語に従います。`--lang` で別の言語を選べます。

## 既知の制限

- タスクトレイのアイコン自体は小さく、絵が表示されるだけです。名前と状態は、マウスを重ねると表示されます。
- レイアウトを復元するとき、ディスプレイの設定を変更するときと同様に、画面が一瞬真っ暗になります。これは避けられません。気になる場合は **自動で復元** をオフにして、都合のよいときに **今すぐレイアウトを復元** を使ってください。

## 障壁を報告する

使いにくい、または使えない部分があれば、[Issue](https://github.com/Rheinwolf/display-warden/issues/new/choose) を作成し、何を試したか、どのような支援技術を使っているかを書いてください。アクセシビリティに関する報告は、バグと同じように扱われます。
