#include "TacoAssetCheckerUtils.h"

#include "AssetRegistry/IAssetRegistry.h"
#include "TacoAssetCheckerLogGroup.h"

void FTacoAssetCheckerUtils::PrintAssetDataTag(const FAssetData& AssetData)
{
    AssetData.EnumerateTags([](const TPair<FName, FAssetTagValueRef>& Pair) {
        UE_LOG(LogTacoAssetChecker, Log, TEXT("Tag: %s, Value: %s"), *Pair.Key.ToString(), *Pair.Value.AsString());
        });
}

FAssetData FTacoAssetCheckerUtils::GetAssetData(const FName& PackageName)
{
    FTopLevelAssetPath AssetPath(PackageName, FName(FPackageName::GetShortName(PackageName)));
    return IAssetRegistry::Get()->GetAssetByObjectPath(AssetPath.ToString());
}

FName FTacoAssetCheckerUtils::GetParentAssetPackageName(const FAssetData& AssetData)
{
    // 親アセットのExportTextPathを取得
    FAssetTagValueRef ParentClassPathValueRef = AssetData.TagsAndValues.FindTag("Parent");
    if (!ParentClassPathValueRef.IsSet()) {
        return FName();
    }

    FString ParentClassPath, ParentObjectPath;
    FPackageName::ParseExportTextPath(ParentClassPathValueRef.AsString(), &ParentClassPath, &ParentObjectPath);

	FString ParentAssetPackageName = FPackageName::ObjectPathToOuterPath(ParentObjectPath);
    return FName(ParentAssetPackageName);
}

TArray<FAssetData> FTacoAssetCheckerUtils::GetAssetDataListToCheckByClass(const TArray<FName>& AssetCheckPaths, const TArray<UClass*>& Classes)
{
    // アセットを取得するパス・クラスをフィルタに設定
    FARFilter Filter;
    Filter.bRecursivePaths = true;
    Filter.PackagePaths = AssetCheckPaths;
    Filter.bIncludeOnlyOnDiskAssets = true;
    for (auto* Class : Classes) {
        Filter.ClassPaths.Add(Class->GetClassPathName());
    }
    Filter.bRecursiveClasses = true;

    // アセットリストの取得
    TArray<FAssetData> ObjectList;
    IAssetRegistry::Get()->GetAssets(Filter, ObjectList);

    // PackageNameの文字列順でソート
    ObjectList.StableSort([](const FAssetData& Value0, const FAssetData& Value1) {
        return Value0.GetObjectPathString() < Value1.GetObjectPathString();
        });
    return ObjectList;
}

bool FTacoAssetCheckerUtils::IsTranslucentMaterial(const FAssetData& AssetData)
{    
    FName ClassName = AssetData.AssetClassPath.GetAssetName();
    if (ClassName == "MaterialInstanceConstant") {
        FName PackageName = FTacoAssetCheckerUtils::GetParentAssetPackageName(AssetData);
        return IsTranslucentMaterial(GetAssetData(PackageName));
    }
    else if (ClassName == "Material") {
        return AssetData.GetTagValueRef<FString>("BlendMode").Contains("Translucent");
    }
    return false;
}

bool FTacoAssetCheckerUtils::DoesDependTranslucentMaterial(const FName& StaticMeshAssetPath)
{
    TArray<FName> Dependencies;
    IAssetRegistry::Get()->GetDependencies(StaticMeshAssetPath, Dependencies, UE::AssetRegistry::EDependencyCategory::All);
    bool DoesDependTranslucentMaterial = false;
    for (const auto& Dependency : Dependencies) {
        if (!Dependency.ToString().StartsWith("/Game")) {
            continue;
        }
        FAssetData DependentAssetData = GetAssetData(Dependency);
        FName ClassName = DependentAssetData.AssetClassPath.GetAssetName();
        if (ClassName == "MaterialInstanceConstant" || ClassName == "Material") {
            DoesDependTranslucentMaterial = DoesDependTranslucentMaterial || IsTranslucentMaterial(DependentAssetData);
        }
    }
    return DoesDependTranslucentMaterial;
}

FString FTacoAssetCheckerUtils::GetStringFromFloatArray(const TArray<float>& FloatArray)
{
    TArray<FString> StringArray;
    for (const auto& Value : FloatArray) {
        StringArray.Add(FString::SanitizeFloat(Value));
    }
    return FString::Join(StringArray, TEXT(","));
}
