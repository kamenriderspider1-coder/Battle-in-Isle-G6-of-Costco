#include "World/NVRWorldInteractable.h"

#include "Components/BoxComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/Engine.h"
#include "Player/NVRPlayerCharacter.h"

ANVRWorldInteractable::ANVRWorldInteractable()
{
    PrimaryActorTick.bCanEverTick = false;

    InteractionVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
    SetRootComponent(InteractionVolume);
    InteractionVolume->SetBoxExtent(FVector(150.0f, 150.0f, 130.0f));
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionObjectType(ECC_WorldDynamic);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    LabelComponent = CreateDefaultSubobject<UTextRenderComponent>(TEXT("InteractionLabel"));
    LabelComponent->SetupAttachment(RootComponent);
    LabelComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 190.0f));
    LabelComponent->SetWorldSize(42.0f);
    LabelComponent->SetTextRenderColor(FColor::White);
}

void ANVRWorldInteractable::Interact(ANVRPlayerCharacter* Player)
{
    if (!Player)
    {
        return;
    }

    switch (InteractionType)
    {
    case ENVRInteractionType::CostcoCheckout:
        Player->PurchaseItem(ItemName, ItemPrice);
        break;
    case ENVRInteractionType::TeslaKey:
        Player->GrantStartingTeslaKey();
        break;
    case ENVRInteractionType::GarageDoor:
        bGarageOpen = !bGarageOpen;
        Player->ShowGameMessage(bGarageOpen ? TEXT("Garage door opening.") : TEXT("Garage door closing."));
        break;
    default:
        Player->ShowGameMessage(InteractionLabel.IsEmpty() ? TEXT("Nothing to interact with here.") : InteractionLabel.ToString());
        break;
    }
}