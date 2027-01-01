# LHolo の fork 解除に関する判断メモ

2027-01-01 時点の提案。解除・改名は未決定。

## 推奨方針

独立した配布と保守を続ける。当面は GitHub の fork 関係を維持し、既存の PR と配布物の扱いを確認してから解除を判断する。下記の機能改善はどれも解除の前提条件にしない。

- [MarmieQi/LHolo](https://github.com/MarmieQi/LHolo/tree/f4c11d7871c0c73c5745833ec11cd350680347cb) と [rometet/LHolo](https://github.com/rometet/LHolo/tree/033078c9aabd64afd72f17f7e6e94920c512df1d) の最新共通祖先は [26.51.2](https://github.com/MarmieQi/LHolo/commit/02d807af2c872e58075e549ddc619a99c59b19d0)。各履歴だけに存在するコミットは本家168件、rometet版242件。件数は保守経路が分かれた目安であり、著作者の貢献率を表さない。
- rometet版は通常の BDS にクライアント単体で接続して使える設計図建築を重視する。本家の変更は機能ごとに評価する。解除後も Git の upstream リモートで比較できる。
- 本家由来の明記、著作権表示、GPLv3 と各配布版に対応するソースの提供を継続する。LeviMC 掲載向けの表示名とリポジトリ名は別に検討する。今回は配布 URL やパッケージ ID を変更しない。

## 解除前の確認

[GitHub の公式説明](https://docs.github.com/en/pull-requests/how-tos/work-with-forks/detaching-a-fork) は通常の解除が恒久的で、Git のコミット情報は維持される一方、PR、Issue、Star 等のメタデータが失われると警告している。GitHub Support 経由では PR・Issue 履歴を保持できる場合がある。Release や添付ファイルの維持は未確認。

1. このメモの PR 作成前は公開、子 fork 0、Star 0。未処理の PR は [#37](https://github.com/rometet/LHolo/pull/37)、[#41](https://github.com/rometet/LHolo/pull/41)、[#43](https://github.com/rometet/LHolo/pull/43)、[#44](https://github.com/rometet/LHolo/pull/44)、[#46](https://github.com/rometet/LHolo/pull/46)。各変更の要否を判断し、必要なブランチ、レビュー、議論を保存する。
2. [Release](https://github.com/rometet/LHolo/releases) は23件、添付ファイルは71件。Git のバックアップに加え、Release 本文・添付ファイル・チェックサムを別途保存し、復元できるか確認する。
3. GitHub Support に履歴・添付ファイル・既存ダウンロード URL を維持できるか確認する。損失を許容できない場合は fork を継続する。解除する場合は実行後にタグ、配布リンク、更新経路を検証する。

## 技術メモ（次期候補）

| 優先度 | 対象 | 検証したいこと |
|---|---|---|
| 優先 | 描画 | 本家の透明描画順と遮蔽判定を比較。ガラス越しの水、泡、水没ブロックを同じ視点で撮影し、大型設計図でフレーム時間とメッシュ更新負荷を測る。 |
| 候補 | 移動先予測 | ジャンプ・落下中のピストンや階段で、1〜2 tick 先の目の位置を考慮した場合の向き違い、見送り、設置成功数を現行版と比較する。 |
| 保留 | 設置後の自動状態調整 | まずリピーターの遅延とコンパレーターのモードに限定。自分が今置いた対象だけを再確認し、差分がある場合のみ追加操作する。反映不明、対象変更、手動介入時は停止。通電への影響があるため初期値はオフを想定する。 |

Java 版では [Litematica の標準 Easy Place](https://github.com/maruohon/litematica/wiki/Easy-Place) の正確な向き指定にはサーバー側の対応条件がある。[AboutFace EasyPlace](https://www.curseforge.com/minecraft/mc-mods/aboutface-easyplace) はクライアント側で設置後の遅延やモードを調整する例。Bedrock での動作は未検証。

設置条件の自動学習は現状の課題がないため見送る。サーバー Mod を必要とする設置処理やシュルカー直接補充は今回の対象外。
