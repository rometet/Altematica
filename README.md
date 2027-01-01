# Altematica（アルテマティカ）

## 木材から階段へ。持ち替えは簡単設置におまかせ。

屋根を組むとき、板材を置いた次は階段、その次はハーフブロック。Altematica の簡単設置なら、設計図の置きたい場所を狙うと、必要なブロックを手持ちから自動で選び、向き合わせも補助します。

階段やドアは、持ち替える前に支えになる面を確認。ツルハシや食料の枠は保護しておけば、材料の自動交換に使われません。

Minecraft Bedrock（Windows）向け。**設置支援はサーバー側 Mod 不要**です。

[**日本語版 ZIP**](https://github.com/rometet/Altematica/releases/download/v26.60.3/Altematica-client-windows-x64-jp.zip) · [**English ZIP**](https://github.com/rometet/Altematica/releases/download/v26.60.3/Altematica-client-windows-x64-en.zip) · [リリースノート](https://github.com/rometet/Altematica/releases/tag/v26.60.3) · [導入方法](#導入方法) · [基本操作](#基本操作) · [English](docs/README_EN.md) · [简体中文](docs/README_ZH_CN.md)

Windows x64 · Minecraft Bedrock 1.26.60.05 · LeviLamina Client 26.60.8

## 細かな組み立てから、広い床の施工まで

| 設置モード | こんな場面で |
| --- | --- |
| **簡単設置** | 普段の建築に。材料や向きが変わる屋根や階段を、設計図に沿って一つずつ設置。 |
| **高速設置** | 同じ材料の壁や床に。条件が合えば、同じホットバー枠から1 tickに最大4回の設置要求を送信。 |
| **範囲設置** | 周囲の置き残しに。範囲内で設計図に足りないブロックを補います。 |

まずは簡単設置から。まとまった面を作るときだけ、高速設置に手動で切り替えられます。

設置支援は実験機能です。送信上限と実際に置ける数は異なります。サーバーのルールに従って使用してください。

### 高速設置の動作例

![高速 Easy Place で同じ材料を使って連続設置する仕組み](docs/images/fast-easy-place.gif)

*動作をゆっくり示した模式図です。実際の設置速度はブロックの種類や通信状況によって変わります。*

### 材料の補充とレイヤー操作

- **材料取得**では、収納から取り出す際に既存のスタックを優先して補充します。
- **8方向ラジアルメニュー**では、キーを長押しして方向を選び、離すと表示レイヤーの切り替えなどを実行できます。

## LHolo と Altematica の選び方

[本家 LHolo](https://github.com/MarmieQi/LHolo/tree/f4c11d7871c0c73c5745833ec11cd350680347cb) と Altematica は、どちらも `.mcstructure` と `.litematic` の投影・検証に対応しています。次の表は用途別のおすすめです。

| やりたいこと | おすすめ | 理由 |
| --- | --- | --- |
| 材料の持ち替えを減らしながら建てる | **Altematica** | [高速設置と保護枠を考慮した材料選択](src/place/FastPlacementExecutor.inl) |
| 設計図と材料の HUD をまとめて調整する | **Altematica + [Praxis](https://github.com/rometet/praxis)** | HUD 配置とキー割り当てを Praxis で管理 |
| 仲間と同じ設計図・配置を共有する | **Altematica + [LHoloSyncServer](docs/LHoloSync.md)** | 共有機能のみサーバーへの追加導入が必要 |
| 地図絵を作る、建築タスクを OreUI で管理する | **本家 LHolo** | [地図絵ツールとタスク管理画面](https://github.com/MarmieQi/LHolo/tree/f4c11d7871c0c73c5745833ec11cd350680347cb/src/oreui) |

## 主な機能

| 機能 | できること |
| --- | --- |
| **設計図の投影** | Bedrock の `.mcstructure` と Java Litematica の `.litematic` を表示 |
| **配置・変形** | 投影の移動、回転、反転、レイヤー表示、複数の配置管理 |
| **建築の検証** | 未設置・ブロック違い・向き／状態違い・余分なブロックを確認 |
| **材料管理** | 必要な材料、設置済み・不足数、材料 HUD の表示 |
| **表示の調整** | 投影の透明度、比較表示、境界線、各種 HUD |
| **建築支援（実験的）** | 手動設置、通常のEasy Place、明示的に選ぶ高速Easy Place（複数設置）、範囲設置、クリエイティブ時の投影ゴースト中央ボタン取得 |
| **構造の書き出し** | 指定範囲を `.mcstructure` として保存 |

### 比較表示の色

| 色 | 意味 |
| --- | --- |
| 🔵 青 | まだ設置していないブロック |
| 🔴 赤 | ブロックの種類が違う |
| 🟡 黄 | 向き・ブロック状態が違う |
| 🟣 紫 | 設計図にない余分なブロック |

## 導入方法

**旧 LHolo から移行する場合**　Minecraft を終了し、旧 `mods/LHolo` を丸ごと `mods` の外へ退避してください。新しい ZIP を 1 つだけ展開し、旧フォルダーから `config` と `schematics` を `mods/Altematica/` へコピーします。旧 DLL や manifest はコピーしないでください。

v26.60.0 から更新する場合は、ゲームを終了して `mods/Altematica/LHolo.dll` を退避し、新版の `Altematica.dll` と `manifest.json` を一緒に導入してください。Praxis 連携には [Praxis v0.1.7-rc.5](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) 以降が必要です。

両版の違いは初回の表示言語だけです。既存の言語設定は維持されます。ゲーム内で変更できます。チャット入力は `Altematica` と旧名 `LHolo` の両方に対応します。

| 配布版 | Minecraft Bedrock | LeviLamina Client | OS |
| --- | --- | --- | --- |
| [v26.60.3](https://github.com/rometet/Altematica/releases/tag/v26.60.3) | 1.26.60.05 | 26.60.8 | Windows x64 |

別バージョンの Minecraft をお使いの場合は、[リリース一覧](https://github.com/rometet/Altematica/releases)で対応するビルドを確認してください。

1. 対応する **Minecraft Bedrock（Windows）** と **LeviLamina Client** を用意します。
2. [Releases](https://github.com/rometet/Altematica/releases) から、使用するバージョンに対応した **Windows x64 クライアント用 ZIP** をダウンロードします。
3. Minecraft を終了し、既存の `mods/Altematica` があればバックアップします。更新時は既存の `config` と `schematics` を残してください。ZIP 内の `Altematica` フォルダーを、対象の Minecraft インスタンスの `mods/` に配置します。
4. Minecraft を起動してワールドに入り、**`Insert`** で Altematica メニューを開きます。

配置後に `mods/Altematica/Altematica.dll` があることを確認してください。

> [!NOTE]
> 設計図の投影はクライアント側の表示機能で、サーバーへの Mod 導入は不要です。ただし、実際のブロック設置やアイテム移動はワールド／サーバー側の制限を受けます。

## 基本操作

1. ワールド内で **`Insert`** を押す（またはチャット欄に `Altematica` と入力）。
2. メニューの **「ファイル」** から `参照` で設計図を選び、読み込みます。
3. **「配置」・「変形」** で投影位置、回転、反転を調整します。
4. **「検証」・「材料」** で建築の進捗や不足ブロックを確認します。

| 操作 | 初期設定 |
| --- | --- |
| メニューを開閉 | `Insert` |
| 水平移動 | `Ctrl + 矢印キー` |
| 上下移動 | `Shift + ↑ / ↓` |
| 表示レイヤー切り替え | `Alt + ↑ / ↓` |
| 視線方向へ投影を移動 | `Alt + マウスホイール`（修飾キーは変更可、既定 Alt） |

キー割り当ては各機能ページの「割当」「初期化」「解除」から変更できます。保存済みの設定がある場合は、現在のゲーム内設定が優先されます。

詳しい操作は以下のガイドを参照してください。 [日本語ガイド](docs/README_JA.md) · [Praxis / Altematica 操作ガイド](docs/OPERATION_GUIDE_JA.md)

## 実験的機能について

設置支援などの実験的機能は、内容を確認してから有効にしてください。サーバーのルールや保護機能に抵触する場合があります。

**サイレント材料取得（ja.12 以降）**

- メニューの **「実験的機能」** からサイレント材料取得を ON にします。新規導入時は OFF です。
- 設計図の不足材料がある状態で、対象の材料を入れたチェストを **`Alt + 右クリック`** すると、必要なアイテムの取得を試みます。
- チェストの通常操作に戻すときは OFF にしてください。サーバー側アドオンや設定用マーカーファイルは不要です。
- 一部のチェストやサーバーは未検証のため、最初は失っても困らないアイテムで試してください。

詳細: [ja.12 リリースノート](docs/dev/RELEASE_JA12_MATERIAL_GRAB_UI_20261026.md)

## 注意事項・互換性

- **Vibrant Visuals（鮮やかなビジュアル）** は投影描画と競合する場合があるため、使用中は OFF を推奨します。
- rometet 版は日本語を初期言語とし、中央パネル形式の UI を採用しています。他の言語への切り替えも可能です。
- プレリリースには動作未確認の組み合わせや既知の制約があります。重要なワールドやインベントリはバックアップしてから試してください。
- 旧バージョンのスクリーンショットや技術検証の記録は、現行 UI・現行バージョンでの動作保証ではありません。

## ドキュメント

- [更新履歴](CHANGELOG.md) / [リリース一覧](https://github.com/rometet/Altematica/releases)
- [ドキュメント索引](docs/README.md) / [日本語の操作ガイド](docs/README_JA.md)
- [ビルド・ソース情報](SOURCE_BUILD.md) / [開発者向けドキュメント](DEVELOPMENT.md)
- [ライセンス](LICENSE) / [サードパーティの通知](THIRD_PARTY_NOTICES.md)

## 来歴とライセンス

原作は [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo) です。原作者とすべての貢献者に感謝します。rometet による変更内容と日付は[更新履歴](CHANGELOG.md)に記載しています。本プロジェクトは [GNU GPL v3](LICENSE) で配布しています。[第三者の著作物に関する表示](THIRD_PARTY_NOTICES.md)もご確認ください。
