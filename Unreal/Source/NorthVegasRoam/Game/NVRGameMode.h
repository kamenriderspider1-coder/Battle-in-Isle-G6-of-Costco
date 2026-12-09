#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NVRGameMode.generated.h"

UCLASS()
class NORTHVEGASROAM_API ANVRGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ANVRGameMode();

protected:
    virtual void BeginPlay() override;
};