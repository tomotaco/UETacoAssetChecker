# TacoAssetChecker

TacoAssetChecker は、UnrealEngineでプロジェクト内の `StaticMesh` アセットを検査する Editor プラグインです。
AutomationTest を利用しNanite・LOD・半透明マテリアルに関する設定を確認します。

検査結果のログは `LogTacoAssetChecker` カテゴリに出力されます。

## 検査内容

プラグインは `/Game` 以下にあるすべての `StaticMesh` アセットを対象にします。

### StaticMeshAssetDataCheck

アセットレジストリから取得できるメタデータを確認します。

| 対象 | 検査ルール |
|---|---|
| 三角形数が 1,000 未満のメッシュ | Nanite が無効で、LOD が 1 の場合は正常と判断 |
| 三角形数が 1,000以上で半透明マテリアルを使用しないメッシュ | Nanite を有効にする |
| 三角形数が 1,000以上で半透明マテリアルを使用するメッシュ | Nanite を無効にし、LOD を2以上に設定する |

半透明マテリアルかどうかは、メッシュの依存関係にある `Material` または `MaterialInstanceConstant` を確認します。

### StaticMeshAssetLoadCheck

半透明マテリアルを使用する `StaticMesh` を実際にロードし、各LODの Screen Size が次の値であることを確認します。

```text
1.0, 0.75, 0.5, 0.25
```

アセットのロードに失敗した時、RenderDataの取得失敗時、または Screen Size の不一致を検出するとテストは失敗します。

## インストール

1. このリポジトリの `TacoAssetChecker` フォルダーをプロジェクトの `Plugins` フォルダーへコピーします。

   ```text
   MyProject/
   ├─ MyProject.uproject
   └─ Plugins/
      └─ TacoAssetChecker/
   ```

2. UE エディタを起動し、**Edit > Plugins** で `TacoAssetChecker` を有効化します。
3. プロジェクトを再起動します。

ソースからビルドする場合は、プロジェクトの `.uproject` と同じ位置にプラグインを配置して UnrealEngine のビルド処理を実行してください。

## テストの実行方法

1. Unreal Editor の **Window > Test Automation** を開きます。
2. `TacoAssetChecker` を検索します。
3. 次のテストを実行します。

   - `TacoAssetChecker.StaticMeshAssetData`
   - `TacoAssetChecker.StaticMeshAssetLoad`

検査対象は `/Game` 以下です。検査が必要なアセットは、プロジェクトのコンテンツフォルダー配下に保存してください。

## ログ出力

検査の詳細は OutputLog の次のログカテゴリで確認できます。

```text
LogTacoAssetChecker
```

エラーがある場合は、アセットパッケージ名と現在の設定値が出力されます。

## ライセンス

このリポジトリは [MIT License](./LICENSE) のもとで公開されています。

