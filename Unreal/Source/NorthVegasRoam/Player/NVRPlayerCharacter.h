#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NVRPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class NORTHVEGASROAM_API ANVRPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ANVRPlayerCharacter();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player|Wallet", SaveGame)
    double CostcoBalance = 600000.0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player|Keys", SaveGame)
    bool bHasStartingTeslaKey = true;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Player|Inventory", SaveGame)
    TArray<FName> Inventory;

    UFUNCTION(BlueprintCallable, Category = "Player|Interaction")
    void PurchaseItem(FName ItemName, double Price);

    UFUNCTION(BlueprintCallable, Category = "Player|Interaction")
    void GrantStartingTeslaKey();

    UFUNCTION(BlueprintCallable, Category = "Player|Interaction")
    void ShowGameMessage(const FString& Message) const;

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void Interact();

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;
};