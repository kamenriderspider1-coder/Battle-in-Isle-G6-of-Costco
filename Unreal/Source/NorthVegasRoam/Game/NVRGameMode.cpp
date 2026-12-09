#include "Game/NVRGameMode.h"
#include "Player/NVRPlayerCharacter.h"

ANVRGameMode::ANVRGameMode()
{
    DefaultPawnClass = ANVRPlayerCharacter::StaticClass();
}
