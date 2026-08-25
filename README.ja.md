# companion-module-roland-VR6-HD

[English](README.md) | [日本語](README.ja.md)

**Roland VR-6HD** 映像スイッチャー用の Bitfocus Companion モジュールです。

このリポジトリは、ビルド済みモジュール（元は v1.0.1）を
[Bitfocus Companion](https://bitfocus.io/companion) にローカル/カスタムモジュールとして
インストールできる形でパッケージしたものです。本家プロジェクトである
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd)
（作者: [Joseph Adams](https://github.com/josephdadams) 氏、
[草間一人 (Kazuto Kusama)](https://github.com/jacopen) 氏）をベースにビルドされており、
さらにカメラのPress/Releaseアクションをこのリポジトリ側で独自に追加しています
（詳細は下記の
[Press/Release カメラアクション](#pressrelease-カメラアクション) を参照）。

## このモジュールが対応している機能

* Run Macro（マクロ実行）
* Assign Input（入力割り当て）
* Assign Output（出力割り当て）
* Assign Aux（Aux割り当て）
* PnP & Key Enable/Disable
* Set Transition Type（トランジションタイプ設定）
* Set Mix Type（ミックスタイプ設定）
* Set Wipe Type（ワイプタイプ設定）
* Set Wipe Direction（ワイプ方向設定）
* Set PnP & Key Source
* Set PnP & Key Type
* Set DSK Key Source
* Set DSK Fill Source
* Set DSK Key Type
* Select PGM Source（PGMソース選択）
* Select PVW Source（PVWソース選択）
* Load / Save / Initialize Memory Trigger（メモリのロード/セーブ/初期化）
* Camera Control - Pan / Tilt / Pan-Tilt Speed / Zoom / Focus / Auto Focus / Exposure
* Camera Control - Press (Don't Release) / Release / Press and Release
* Panel Switch - Press and Release（1つのアクションで325個のスイッチをカバー。詳細は下記の
  [Panel Switch アクション](#panel-switch-アクション) を参照）
* Panel Switch (0BH, Experimental/Unverified) - Press (Don't Release) / Release /
  Press and Release

### 接続設定

* 接続設定でVR-6HDのIPアドレスを入力してください。
* デバイスはTCPポート `8023` で制御されます。

## ダウンロード

gitやGitHubの知識は不要です。すぐ使える形のパッケージをそのままダウンロード
できます:

**➡️ [roland-vr6hd-companion-v1.2.0.tgz をダウンロード](https://raw.githubusercontent.com/kajisho5/companion-module-roland-VR6-HD/HEAD/dist/roland-vr6hd-companion-v1.2.0.tgz)**

上のリンクをクリックすると`.tgz`ファイルがそのままダウンロードされます
（リポジトリの中を見て回る必要はありません）。ダウンロード後の使い方は下記の
[Companionへのインストール方法](#companionへのインストール方法) を見てください。

## Companionへのインストール方法

Companion（v3以降）は、Companionのモジュールストアを経由せずに、ローカルフォルダから
直接モジュールを読み込むことができます。これは「local/dev module（ローカル/開発モジュール）」
と呼ばれます。

1. Companionの module-local-dev ディレクトリを探します:
   * **Windows:** `%AppData%\companion\module-local-dev\`
   * **macOS:** `~/Library/Application Support/companion/module-local-dev/`
   * **Linux:** `~/.local/share/companion/module-local-dev/`
2. 上の[ダウンロード](#ダウンロード)から`.tgz`をダウンロードし、展開します
   （Windows/macOSならダブルクリック、Linuxなら`tar xzf
   roland-vr6hd-companion-v1.2.0.tgz`）。展開すると`roland-vr6hd`という
   フォルダができます。
3. その`roland-vr6hd`フォルダを、手順1のmodule-local-devディレクトリの中に
   移動します。
4. Companionを再起動します（お使いのCompanionのバージョンが対応していれば、
   Connectionsタブの「Rescan for developer modules」でも構いません）。
5. 新しい接続を追加し、「Roland VR-6HD」を検索して選択、デバイスのIPアドレスを
   設定します。

## Press/Release カメラアクション

標準のモジュールでは、Pan/Tilt/Zoom/Focusは「値を1つ設定する」だけのアクション
（例: Direction: Left/Stop/Right）としてしか用意されていません。そのため、
V-160HDやV-120HDのような「押している間だけ動き、離すと止まる」ボタンを作るには、
Companionのボタン側でPress用アクションとRelease用アクションを別々に2つ設定する
必要がありました。

このビルドでは、V-120HD/V-160HDの「Panel Switch」の命名に合わせた便利アクションを
3つ追加しています。内部的にはVR-6HDの同じプロトコルコマンドを使っており、Rolandの
公式ドキュメント
[VR-6HD Remote Control Guide](https://static.roland.com/assets/media/pdf/VR-6HD_Control_eng02_W.pdf)
（アドレス `02H xxH 22H–26H`。Pan/Tilt/Zoom/Focusそれぞれに明示的な `STOP` 値がすでに
定義されている）を確認した上で実装しています:

* **Camera Control - Press (Don't Release)** — 連続移動を開始します（例: Pan Left）。
  ボタンの **Press** 側のアクションに割り当てます。
* **Camera Control - Release** — 選択した軸のStop値を送信します。
  同じボタンの **Release** 側のアクションに割り当てます。
* **Camera Control - Press and Release** — 移動コマンドを送信し、設定可能な
  Hold Time（ms）だけ待ってからStopを送信します。押しっぱなしボタンではなく、
  ワンタップの「バンプ」操作をしたい場合に便利です。

3つのアクションはすべて共通の「Control」ドロップダウンを持ち、Pan Left/Right、
Tilt Up/Down、Zoom Wide/Tele（Slow/Fast）、Focus Near/Farをカバーしています。

## Panel Switch アクション

RolandのV-120HD/V-160HDモジュールには、「Press and Release Panel Switch」という、
パネル上のあらゆる物理ボタン（PGM/A SW、AUX SW、CUT SW、トランジション/モードボタンなど）
を1つのドロップダウンで網羅するアクションがあります。これはV-120HD/V-160HDのプロトコルが、
どの物理ボタンでも「押下」を直接シミュレートできる仕組みを持っているためです。

一方VR-6HDの公式プロトコル（Rolandの
[VR-6HD Remote Control Guide](https://static.roland.com/assets/media/pdf/VR-6HD_Control_eng02_W.pdf)
より）には、そのような汎用の「パネルボタン」コマンド体系はありません。各機能（PGM/PVW/Aux
ソース選択、Transition/Mix/Wipeタイプ、Wipe Direction、Macro、Memoryのロード/セーブ/初期化）
はそれぞれ個別アドレスの「値を1つセットする」直接コマンドであり、Companion側もボタンを1回
押せばそのアクションが1回実行される仕組みなので、追加の仕掛けは元々不要でした。

**Panel Switch - Press and Release** は、これらの単発・単一パラメータのコマンドをすべて
1つのアクション、1つの「Switch」ドロップダウンにまとめたものです（325項目:
`PGM: ...`、`PVW: ...`、`AUX: ...`、`Transition: ...`、`Mix Type: ...`、
`Wipe Type: ...`、`Wipe Direction: ...`、`Macro 1`〜`Macro 100`、
`Memory 1`〜`Memory 32: Load/Save/Initialize`）。V-120HD/V-160HDのように1箇所から選んで
割り当てる操作感を再現しています。中身はモジュールに既存の専用アクション（例:
`Select PGM Source`）と全く同じコマンドを再利用しているだけで、新規の未検証コマンドは
一切含まれていません。2つのパラメータを持つマトリクス系アクション（Assign Input/Output、
PnP & Key Source/Type、DSK Source/Fill/Type）は、単一の「スイッチ」として表現できないため
含まれていません。

### ⚠️ 実験的・未検証な0BHスイッチについて

ベンダリングした`main.js`には、V-120HD/V-160HDのパネルボタン一覧とほぼ一致する
（PGM/A、PST/B、AUX、CUT、AUTO、MODE、SPLIT、PinP位置、DSK、MENU、SEQUENCERなど）
未使用の`CHOICES_SWITCHES`というリスト（アドレス`0B0000`〜`0B0052`）が残っていました。
しかしこれはどのアクションからも参照されておらず、**Roland公式のVR-6HDアドレスマップには
そもそも`0BH`というエリア自体が存在しません**（公式に文書化されているのは
`00H`/`01H`/`02H`/`0AH`/`0CH`/`10H`〜`4FH`/`60H`のみ）。開発時にV-60HD/V-120HD/V-160HD系の
姉妹モジュールからコピーされ、そのまま放置されたデータである可能性が高いです。

**`Panel Switch (0BH, Experimental/Unverified)`** は、それでもこのデータを使えるように
公開したアクションです（Press / Release / Press and Release。値は`01`=press、`00`=release
という推測に基づく規約を使用）。実機で動く可能性はありますが、**公式ドキュメントで
裏付けが取れていません**。実際のVR-6HD実機でよく確認してから使ってください。一部または
全部が何も起こさない可能性があります。

## リポジトリの内容

このリポジトリには、ビルド済みモジュールの出力（Companionが実行時に読み込むのと
同じ形式）が入っており、ビルドツールチェーン自体は含まれていません:

* `main.js` — バンドルされたモジュールのエントリポイント。
* `main.js.LICENSE.txt` — バンドルされた依存ライブラリのサードパーティライセンス表記。
* `package.json` — モジュールのパッケージメタデータ。
* `companion/manifest.json` — Companionモジュールマニフェスト（id、バージョン、
  ランタイム情報など）。
* `companion/HELP.md` — Companion内で表示されるヘルプテキスト。

## クレジット・ライセンス

MITライセンス。オリジナルの作者は
[Joseph Adams](https://github.com/josephdadams) 氏、
[草間一人 (Kazuto Kusama)](https://github.com/jacopen) 氏で、
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd)
プロジェクトの一部として公開されています。オリジナルモジュールの功績はすべてお二人に
帰属します。このリポジトリはお二人のビルドをパッケージし、上記のPress/Release・
Panel Switchアクションを追加しているだけです。詳細は [LICENSE](LICENSE) を
参照してください。
