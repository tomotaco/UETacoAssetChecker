#include "CoreMinimal.h"

#include "AssetRegistry/IAssetRegistry.h"
#include "AssetRegistry/AssetData.h"
#include "Misc/AutomationTest.h"
#include "EditorFramework/AssetImportData.h"
#include "UObject/Class.h"
#include "Kismet/KismetStringLibrary.h"

#include "TacoAssetCheckerUtils.h"
#include "TacoAssetCheckerLogGroup.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTacoAssetCheckerStaticMeshAssetDataCheck, "TacoAssetChecker.StaticMeshAssetData", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTacoAssetCheckerStaticMeshAssetDataCheck::RunTest(const FString& Parameters)
{
    UE_LOG(LogTacoAssetChecker, Log, TEXT("StaticMeshAssetDataCheck: %s"), *Parameters);

    TArray<FAssetData> AssetDataList = FTacoAssetCheckerUtils::GetAssetDataListToCheckByClass({ FName("/Game") },
        { UStaticMesh::StaticClass() });

    const int32 TrianglesThreshold = 1000;

    for (const FAssetData& AssetData : AssetDataList) {
        const FName& PackageName = AssetData.PackageName;
        int32 Triangles = AssetData.GetTagValueRef<int32>(FName("Triangles"));
        bool NaniteEnabled = AssetData.GetTagValueRef<bool>(FName("NaniteEnabled"));
        int32 NumLODs = AssetData.GetTagValueRef<int32>(FName("LODs"));
        bool DoesDependToTranslucentMaterial = FTacoAssetCheckerUtils::DoesDependTranslucentMaterial(AssetData.PackageName);
        UE_LOG(LogTacoAssetChecker, Log, TEXT("StaticMesh: %s, Triangles: %d, NaniteEnabled: %s, DoesDependToTranslucentMaterial: %s"), *AssetData.PackageName.ToString(), Triangles, NaniteEnabled ? TEXT("true") : TEXT("false"), DoesDependToTranslucentMaterial ? TEXT("true") : TEXT("false"));
        if (Triangles < TrianglesThreshold) {
            // ローポリなStaticMeshについてはNanite無効かつLODが無駄に設定されているケースを検出
            if (!NaniteEnabled && NumLODs > 1) {
                UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, NumLODs should be 1. (Current: %d)"), *PackageName.ToString(), NumLODs);
            }
            continue;
        }
		if (!DoesDependToTranslucentMaterial) {
            // Translucentマテリアルがない場合はNanite必須
            if (NaniteEnabled != true) {
                UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, NaniteEnabled should be true(Current: %s)"), *PackageName.ToString(), (NaniteEnabled ? TEXT("true") : TEXT("false")));
            }
        }
        else {
            // Translucentマテリアルがある場合はNanite無効化とLODの設定が必須
            if (NaniteEnabled != false) {
                UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, NaniteEnabled should be false(Current: %s)"), *PackageName.ToString(), (NaniteEnabled ? TEXT("true") : TEXT("false")));
            }
            if (NumLODs == 1) {
                UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, NumLODs should be 2 or more. (Current: %d)"), *PackageName.ToString(), NumLODs);
            }
        }
    }

    return true;
}