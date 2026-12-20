
#pragma once

#include "CoreMinimal.h"
#include "AssetRegistry/AssetData.h"

class TACOASSETCHECKER_API FTacoAssetCheckerUtils
{
public:
	// 指定されたアセットのタグ情報をログに出力する
    static void PrintAssetDataTag(const FAssetData& AssetData);

	// 指定されたパッケージ名のアセットのFAssetDataを返す。アセットが存在しない場合は空のFAssetDataを返す。
    static FAssetData GetAssetData(const FName& PackageName);

	// 指定されたアセットの親アセットのパッケージ名を返す。親アセットが存在しない場合は NAME_None を返す。
    static FName GetParentAssetPackageName(const FAssetData& AssetData);

    // 指定されたパス以下にあるすべてのアセットについてFAssetDataの配列を返す(配列はPackageNameでソート済)
    static TArray<FAssetData> GetAssetDataListToCheckByClass(const TArray<FName>& AssetCheckPaths, const TArray<UClass*>& Classes);

    // Material アセットが Translucent マテリアルかどうかを判定 */
    static bool IsTranslucentMaterial(const FAssetData& AssetData);

    // StaticMesh アセットに Translucent マテリアルが設定されているかどうかを判定 */
    static bool DoesDependTranslucentMaterial(const FName& StaticMeshAssetPath);

	// float 配列を文字列に変換する
	static FString GetStringFromFloatArray(const TArray<float>& FloatArray);

};