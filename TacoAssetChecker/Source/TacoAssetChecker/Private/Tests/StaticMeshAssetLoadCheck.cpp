
#include "CoreMinimal.h"

#include "AssetRegistry/IAssetRegistry.h"
#include "AssetRegistry/AssetData.h"
#include "Misc/AutomationTest.h"
#include "Kismet/KismetStringLibrary.h"

#include "TacoAssetCheckerUtils.h"
#include "TacoAssetCheckerLogGroup.h"

IMPLEMENT_COMPLEX_AUTOMATION_TEST(FTacoAssetCheckerStaticMeshAssetLoadCheck, "TacoAssetChecker.StaticMeshAssetLoad", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter);

void FTacoAssetCheckerStaticMeshAssetLoadCheck::GetTests(TArray<FString>& OutBeautifiedNames, TArray<FString>& OutTestCommands) const
{
    TArray<FAssetData> AssetDataList = FTacoAssetCheckerUtils::GetAssetDataListToCheckByClass({ "/Game" }, { UStaticMesh::StaticClass() });
    for (const FAssetData& AssetData : AssetDataList) {
		FString PackageName = AssetData.PackageName.ToString();
        FString AssetFilename = FPackageName::LongPackageNameToFilename(PackageName);
        if (FAutomationTestFramework::Get().ShouldTestContent(AssetFilename)) {
            auto AssetTag = PackageName.Replace(TEXT("/"), TEXT(".")).RightChop(1);
            OutBeautifiedNames.Add(AssetTag);
            OutTestCommands.Add(PackageName);
        }
    }
}

bool FTacoAssetCheckerStaticMeshAssetLoadCheck::RunTest(const FString& Parameters)
{
    const FString& PackageNameStr = Parameters;
    FName PackageName(PackageNameStr);
    UE_LOG(LogTacoAssetChecker, Log, TEXT("StaticMeshAssetLoadCheck: %s"), *PackageNameStr);

    FAssetData AssetData = FTacoAssetCheckerUtils::GetAssetData(PackageName);

    bool NaniteEnabled = AssetData.GetTagValueRef<bool>(FName("NaniteEnabled"));
    FString LODGroup = AssetData.GetTagValueRef<FString>(FName("LODGroup"));
    int32 NumLODs = AssetData.GetTagValueRef<int32>(FName("LODs"));

    bool DoesDependToTranslucentMaterial = FTacoAssetCheckerUtils::DoesDependTranslucentMaterial(PackageName);
    if (!DoesDependToTranslucentMaterial) {
        return true;
    }
    // StaticMeshアセットをロードして、各LODのScreenSizeを取得する
    TObjectPtr<UStaticMesh> StaticMesh = Cast<UStaticMesh>(AssetData.GetAsset());
    if (!StaticMesh || !StaticMesh->IsValidLowLevel()) {
		UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, StaticMesh is not valid."), *PackageNameStr);
        return false;
    }
    FStaticMeshRenderData* RenderData = StaticMesh->GetRenderData();
    if (!RenderData) {
		UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, StaticMesh render data is not valid."), *PackageNameStr);
        return false;
    }
    TArray<float> LODScreenSizes;
    for (int32 indexLOD = 0; indexLOD < NumLODs; indexLOD++) {
        LODScreenSizes.Add(RenderData->ScreenSize[indexLOD].Default);
    }

    TArray<float> ValidLODScreenSizes = { 1.0f, 0.75f, 0.5f, 0.25f };
    if (LODScreenSizes != ValidLODScreenSizes) {
        UE_LOG(LogTacoAssetChecker, Error, TEXT("PackageName: %s, LODScreenSizes: %s is not valid. (Valid LODScreenSizes: %s)"),
            *PackageNameStr, *FTacoAssetCheckerUtils::GetStringFromFloatArray(LODScreenSizes),
            *FTacoAssetCheckerUtils::GetStringFromFloatArray(ValidLODScreenSizes));
        return false;
    }
    return true;
}
