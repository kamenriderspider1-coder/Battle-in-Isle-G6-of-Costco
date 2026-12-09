#include "Player/NVRPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "World/NVRWorldInteractable.h"

ANVRPlayerCharacter::ANVRPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 450.0f;
    GetCharacterMovement()->JumpZVelocity = 520.0f;
    GetCharacterMovement()->AirControl = 0.25f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ANVRPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    ShowGameMessage(TEXT("NorthVegasRoam | Costco balance: $600,000 | Press E near marked objects to interact."));
}

void ANVRPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ANVRPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ANVRPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ANVRPlayerCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ANVRPlayerCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ANVRPlayerCharacter::Interact);
}

void ANVRPlayerCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::X), Value);
    }
}

void ANVRPlayerCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::Y), Value);
    }
}

void ANVRPlayerCharacter::TurnCamera(float Value)
{
    AddControllerYawInput(Value);
}

void ANVRPlayerCharacter::LookCamera(float Value)
{
    AddControllerPitchInput(Value);
}

void ANVRPlayerCharacter::Interact()
{
    APlayerController* PlayerController = Cast<APlayerController>(Controller);
    if (!PlayerController || !GetWorld())
    {
        return;
    }

    FVector ViewLocation;
    FRotator ViewRotation;
    PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);

    const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * 750.0f;
    FHitResult Hit;
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(NVRInteraction), false, this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, QueryParams))
    {
        if (ANVRWorldInteractable* Interactable = Cast<ANVRWorldInteractable>(Hit.GetActor()))
        {
            Interactable->Interact(this);
            return;
        }
    }

    ShowGameMessage(TEXT("Nothing nearby to interact with. Look at a marked object and press E."));
}

void ANVRPlayerCharacter::PurchaseItem(FName ItemName, double Price)
{
    if (Price <= 0.0 || CostcoBalance < Price)
    {
        ShowGameMessage(TEXT("Purchase declined: insufficient Costco balance."));
        return;
    }

    CostcoBalance -= Price;
    Inventory.Add(ItemName);
    ShowGameMessage(FString::Printf(TEXT("Purchased %s for $%.2f | Remaining balance: $%.2f"),
        *ItemName.ToString(), Price, CostcoBalance));
}

void ANVRPlayerCharacter::GrantStartingTeslaKey()
{
    bHasStartingTeslaKey = true;
    Inventory.AddUnique(TEXT("StartingTeslaKey"));
    ShowGameMessage(TEXT("Starting Tesla key added to your inventory."));
}

void ANVRPlayerCharacter::ShowGameMessage(const FString& Message) const
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::White, Message);
    }
}