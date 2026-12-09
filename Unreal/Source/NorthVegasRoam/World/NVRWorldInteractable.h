#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NVRWorldInteractable.generated.h"

class UBoxComponent;
class UTextRenderComponent;
class ANVRPlayerCharacter;

UENUM(BlueprintType)
enum class ENVRInteractionType : uint8
{
    Information,
    CostcoCheckout,
    TeslaKey,
    GarageDoor
};

UCLASS()
class NORTHVEGASROAM_API ANVRWorldInteractable : public AActor
{
    GENERATED_BODY()

public:
    ANVRWorldInteractable();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
    TObjectPtr<UBoxComponent> InteractionVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Interaction")
    TObjectPtr<UTextRenderComponent> LabelComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
    ENVRInteractionType InteractionType = ENVRInteractionType::Information;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
    FText InteractionLabel;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
    FName ItemName = TEXT("Gaming accessory");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interaction")
    double ItemPrice = 129.99;

    UFUNCTION(BlueprintCallable, Category = "Interaction")
    void Interact(ANVRPlayerCharacter* Player);

private:
    bool bGarageOpen = false;
};