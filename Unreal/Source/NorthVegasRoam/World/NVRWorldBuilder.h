#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NVRWorldBuilder.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class NORTHVEGASROAM_API ANVRWorldBuilder : public AActor
{
    GENERATED_BODY()

public:
    ANVRWorldBuilder();

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CylinderMesh;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> BasicMaterial;

    UStaticMeshComponent* AddBlock(const FString& Name, const FVector& Location, const FVector& Scale, const FLinearColor& Color);
    UStaticMeshComponent* AddCylinder(const FString& Name, const FVector& Location, const FVector& Scale, const FLinearColor& Color);
    void AddLabel(const FString& Text, const FVector& Location, float Size = 100.0f);
    void BuildStreet();
    void BuildStartingHome();
    void BuildTesla();
    void BuildCostco();
    void BuildNeighborhood();
};