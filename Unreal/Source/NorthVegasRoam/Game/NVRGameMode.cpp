#include "Game/NVRGameMode.h"

#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Player/NVRPlayerCharacter.h"
#include "World/NVRWorldBuilder.h"

ANVRGameMode::ANVRGameMode()
{
    DefaultPawnClass = ANVRPlayerCharacter::StaticClass();
}

void ANVRGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ANVRWorldBuilder>(FVector::ZeroVector, FRotator::ZeroRotator);

        if (APlayerController* PlayerController = World->GetFirstPlayerController())
        {
            if (APawn* PlayerPawn = PlayerController->GetPawn())
            {
                PlayerPawn->SetActorLocation(FVector(-300.0f, -2350.0f, 140.0f));
                PlayerPawn->SetActorRotation(FRotator(0.0f, 90.0f, 0.0f));
                PlayerController->SetControlRotation(FRotator(0.0f, 90.0f, 0.0f));
            }
        }
    }
}