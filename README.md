![Altematica](docs/images/logo.png)

[English](docs/README_EN.md) · [简体中文](docs/README_ZH_CN.md) · [日本語ガイド](docs/README_JA.md)

# 設計図を重ねて、統合版で建てよう。

**Altematica（アルテマティカ）** は、Windows 版 Minecraft Bedrock のワールドに、Java 版 Litematica の `.litematic` や統合版の `.mcstructure` を投影する建築支援 Mod です。

**旧 Altematica（v26.60.5 以前）をお使いの方へ**　通常版で上書きする前に、[移行版 ZIP](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-upgrade.zip) を使ってください。[移行手順](#更新と移行)

[**日本語版をダウンロード**](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-jp.zip) · [English ZIP](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-en.zip) · [v26.60.6 の変更点](https://github.com/rometet/Altematica/releases/tag/v26.60.6) · [導入方法](#導入方法)

**Windows x64** · Minecraft Bedrock **1.26.60.05** · LeviLamina Client **26.60.8**

![洋館の左半分は木組みの外観、右半分は青い設計図](docs/images/alderwick.png)

*左は建築済みの部分。右の青い投影が、これから置くブロックです。*

## 屋根は一段ずつ、床はまとめて

板材の次は階段、その次はハーフブロック。屋根の投影を順に狙うと、**簡単設置（Easy Place）** が手持ちから材料を選び、向き合わせを手伝います。投影も設置支援も、サーバー側に Mod を追加せずに使えます。

| 建てたい場所 | 選ぶモード | 使い方 |
| --- | --- | --- |
| 階段やハーフブロックが混ざる屋根 | **簡単設置** | 次のマスを狙って一つずつ設置。ツルハシや食料の枠は自動交換から保護できます。 |
| 同じ材料が続く壁や床 | **高速設置** | 手動で切り替えて連続設置。条件が合うと同じ枠から 1 tick に最大 4 回の設置要求を送ります。 |
| 柱の裏や足元の置き残し | **範囲設置** | 周囲の設計図と見比べて、範囲内の足りないブロックを補います。 |

設置支援は実験機能です。実際に置ける数はワールドやサーバーの制限によって変わります。マルチプレイでは、利用先のルールを確認してください。

## 進捗と不足材料をその場で確認

![左下に進捗率、右側にブロック別の不足数を表示したゲーム画面](docs/images/alderwick-hud.png)

洋館の **52%** が完成し、残りは **14種類、4,971個**。右の材料一覧では、トウヒの板材があと1,063個、64個ずつなら16スタックと39個必要だと分かります。

## 導入方法

1. 上記のバージョンに合う [LeviLamina Client](https://github.com/LiteLDev/LeviLamina) を用意します。別の Minecraft バージョンを使う場合は[リリース一覧](https://github.com/rometet/Altematica/releases)で対応版を確認してください。
2. ZIP を一つ選び、Minecraft を終了します。日本語版と英語版の違いは初回の表示言語だけです。**更新・移行する場合は先に[移行手順](#更新と移行)を確認してください。**
3. ZIP 内の `Altematica` フォルダーを対象インスタンスの `mods/` に入れ、`mods/Altematica/Altematica.dll` があることを確認します。
4. ワールドに入って **`Insert`** を押します。チャットに `Altematica` または `LHolo` と入力しても開けます。

## 基本操作

1. **「設計図」→「設計図ファイル」→「参照」** で設計図を読み込みます。
2. **「配置と変形」** で投影を選び、位置・回転・反転を調整します。大きな建物は「投影とレイヤー」でレイヤーを絞ると、今の段が見やすくなります。
3. **「建築」→「材料」** で不足数を確認します。簡単設置を使う場合は「設置アシスト」の注意事項を読み、保護したい枠を指定してから投影を狙って設置します。
4. **「検証」** で仕上がりを確認します。階段の向きだけが違う場合も色で見つけられます。

| 🔵 青 | 🔴 赤 | 🟡 黄 | 🟣 紫 |
| --- | --- | --- | --- |
| 置き忘れ | 種類違い | 向き・状態違い | 設計図にないブロック |

**よく使うキー**　水平移動は `Ctrl + 矢印`、上下移動は `Shift + ↑ / ↓`、表示レイヤーの変更は `Alt + ↑ / ↓`。保存済みの割り当てが優先されます。

[材料の補充・キー設定](docs/README_JA.md) · [配置・検証・HUD の詳しい操作](docs/OPERATION_GUIDE_JA.md)

## よくある質問

### 友達と同じ位置に設計図を表示するには？

設計図と配置を共有するときは、サーバーに [LHoloSyncServer](docs/LHoloSync.md) を追加します。自分だけに投影する場合は不要です。

### 自分の建築も保存できる？

範囲を選んで `.mcstructure` に書き出せます。読み込んだ設計図は複数配置でき、それぞれ向きを変えられます。

### 投影がうまく表示されないときは？

「投影とレイヤー」でレイヤー範囲と不透明度を確認し、**Vibrant Visuals（鮮やかなビジュアル）** をオフにして試してください。

### LHolo とどう使い分ける？

材料の持ち替えや連続設置を補助したいなら Altematica、地図絵や OreUI でのタスク管理には[本家 LHolo](https://github.com/MarmieQi/LHolo/tree/f4c11d7871c0c73c5745833ec11cd350680347cb) が向いています。HUD の配置やキー設定は [Praxis v0.1.7-rc.5 以降](https://github.com/rometet/praxis/releases/tag/v0.1.7-rc.5) と連携できます。

## 更新と移行

### 初回の引き継ぎ（Windows 版 LeviLauncher）

**移行前に旧版を削除したり、同名の ZIP で上書きしたりすると、設定や設計図が消えることがあります。** ファイルを手動で移動する必要はありません。

| 今使っている MOD | インポートする ZIP |
| --- | --- |
| Altematica v26.60.5 以前 | [移行版 ZIP](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-upgrade.zip) |
| LHolo のみ | [通常版・日本語](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-jp.zip) または [通常版・英語](https://github.com/rometet/Altematica/releases/download/v26.60.6/Altematica-client-windows-x64-en.zip) |

1. Minecraft を終了し、LeviLauncher でいつも遊んでいるインスタンスを選びます。
2. MOD 一覧で旧版を**無効化**します。旧 Altematica と LHolo が両方ある場合は両方をオフにします。
3. 表の ZIP をインポートし、新版だけを有効にします。移行版は `AltematicaUpgrade` と表示され、そのまま遊べます。
4. ワールドに入り、`Insert` でキー設定、設計図、配置を確認します。

初回起動時に設定、保存済みの配置、設計図を同じインスタンスの `AltematicaData/` にコピーします。両方の旧 MOD にデータがある場合は Altematica を優先します。元のファイルは残ります。別インスタンスのデータは対象外です。

### 移行後のアップデート

Minecraft を終了し、使用中の版を無効化して、新しい通常版 ZIP をインポートします。新版だけを有効にしてください。次回からは `AltematicaData/` をそのまま使うので、移行版は不要です。バックアップする場合はこのフォルダーを保存してください。

## 開発とクレジット

[更新履歴](CHANGELOG.md) · [メニュー・検証・まとめ補給の使い方](docs/UNRELEASED_JA.md) · [ドキュメント](docs/README.md) · [ビルド手順](SOURCE_BUILD.md) · [開発者ガイド](DEVELOPMENT.md)

[MarmieQi/LHolo](https://github.com/MarmieQi/LHolo) を基に rometet が開発しています。原作者と貢献者の皆さんに感謝します。配布条件は [GNU GPL v3](LICENSE) と[第三者の著作物に関する表示](THIRD_PARTY_NOTICES.md)をご確認ください。
