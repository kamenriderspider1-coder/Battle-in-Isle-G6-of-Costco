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

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;
};
