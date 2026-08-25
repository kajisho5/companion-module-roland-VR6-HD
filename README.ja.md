# companion-module-roland-VR6-HD

[English](README.md) | [日本語](README.ja.md)

**Roland VR-6HD** 映像スイッチャー用の Bitfocus Companion モジュールです。

このリポジトリは、ビルド済みモジュール（元は v1.0.1）を
[Bitfocus Companion](https://bitfocus.io/companion) にローカル/カスタムモジュールとして
インストールできる形でパッケージしたものです。本家プロジェクトである
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd)
をベースにビルドされており、さらにカメラのPress/Releaseアクションをこのリポジトリ側で
独自に追加しています（詳細は下記の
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

### 接続設定

* 接続設定でVR-6HDのIPアドレスを入力してください。
* デバイスはTCPポート `8023` で制御されます。

## Companionへのインストール方法

Companion（v3以降）は、Companionのモジュールストアを経由せずに、ローカルフォルダから
直接モジュールを読み込むことができます。これは「local/dev module（ローカル/開発モジュール）」
と呼ばれます。

1. Companionの module-local-dev ディレクトリを探します:
   * **Windows:** `%AppData%\companion\module-local-dev\`
   * **macOS:** `~/Library/Application Support/companion/module-local-dev/`
   * **Linux:** `~/.local/share/companion/module-local-dev/`
2. そこにサブフォルダを作成します（例: `roland-vr6hd`）。
3. このリポジトリの中身（`main.js`, `main.js.LICENSE.txt`, `package.json`,
   `companion/` フォルダ）をそのサブフォルダにコピーします。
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

MITライセンス。オリジナルの作者は Joseph Adams、Kazuto Kusama で、
[cloudnativedaysjp/companion-module-roland-vr6hd](https://github.com/cloudnativedaysjp/companion-module-roland-vr6hd)
プロジェクトの一部として公開されています。詳細は [LICENSE](LICENSE) を参照してください。
