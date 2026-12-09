#include "World/NVRWorldBuilder.h"

#include "World/NVRWorldInteractable.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ANVRWorldBuilder::ANVRWorldBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        CubeMesh = CubeAsset.Object;
    }

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderAsset.Succeeded())
    {
        CylinderMesh = CylinderAsset.Object;
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialAsset(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (MaterialAsset.Succeeded())
    {
        BasicMaterial = MaterialAsset.Object;
    }
}

void ANVRWorldBuilder::BeginPlay()
{
    Super::BeginPlay();
    BuildStreet();
    BuildStartingHome();
    BuildTesla();
    BuildCostco();
    BuildNeighborhood();
}

UStaticMeshComponent* ANVRWorldBuilder::AddBlock(const FString& Name, const FVector& Location, const FVector& Scale, const FLinearColor& Color)
{
    if (!CubeMesh) return nullptr;

    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(this, *Name);
    Mesh->SetupAttachment(GetRootComponent());
    Mesh->SetStaticMesh(CubeMesh);
    Mesh->SetRelativeLocation(Location);
    Mesh->SetRelativeScale3D(Scale);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->RegisterComponent();

    if (BasicMaterial)
    {
        UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BasicMaterial, this);
        DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
        DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Color);
        Mesh->SetMaterial(0, DynamicMaterial);
    }
    return Mesh;
}

UStaticMeshComponent* ANVRWorldBuilder::AddCylinder(const FString& Name, const FVector& Location, const FVector& Scale, const FLinearColor& Color)
{
    if (!CylinderMesh) return nullptr;

    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(this, *Name);
    Mesh->SetupAttachment(GetRootComponent());
    Mesh->SetStaticMesh(CylinderMesh);
    Mesh->SetRelativeLocation(Location);
    Mesh->SetRelativeScale3D(Scale);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
    Mesh->RegisterComponent();

    if (BasicMaterial)
    {
        UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(BasicMaterial, this);
        DynamicMaterial->SetVectorParameterValue(TEXT("Color"), Color);
        DynamicMaterial->SetVectorParameterValue(TEXT("BaseColor"), Color);
        Mesh->SetMaterial(0, DynamicMaterial);
    }
    return Mesh;
}

void ANVRWorldBuilder::AddLabel(const FString& Text, const FVector& Location, float Size)
{
    UTextRenderComponent* Label = NewObject<UTextRenderComponent>(this);
    Label->SetupAttachment(GetRootComponent());
    Label->SetRelativeLocation(Location);
    Label->SetText(FText::FromString(Text));
    Label->SetWorldSize(Size);
    Label->SetTextRenderColor(FColor::White);
    Label->RegisterComponent();
}

void ANVRWorldBuilder::BuildStreet()
{
    const FLinearColor Asphalt(0.045f, 0.05f, 0.06f, 1.0f);
    const FLinearColor Concrete(0.42f, 0.43f, 0.41f, 1.0f);
    const FLinearColor Line(0.92f, 0.82f, 0.35f, 1.0f);

    AddBlock(TEXT("MainRoad"), FVector(300.0f, 0.0f, -25.0f), FVector(55.0f, 9.0f, 0.25f), Asphalt);
    AddBlock(TEXT("NorthSidewalk"), FVector(300.0f, 520.0f, 5.0f), FVector(55.0f, 1.0f, 0.12f), Concrete);
    AddBlock(TEXT("SouthSidewalk"), FVector(300.0f, -520.0f, 5.0f), FVector(55.0f, 1.0f, 0.12f), Concrete);
    AddBlock(TEXT("CenterRoadMarking"), FVector(300.0f, 0.0f, -11.0f), FVector(55.0f, 0.035f, 0.015f), Line);

    for (int32 I = -4; I <= 4; ++I)
    {
        AddBlock(FString::Printf(TEXT("LaneDash_%d"), I), FVector(I * 900.0f, 0.0f, -9.0f), FVector(2.0f, 0.045f, 0.012f), FLinearColor::White);
    }

    AddBlock(TEXT("CrossStreet"), FVector(-900.0f, -950.0f, -25.0f), FVector(9.0f, 22.0f, 0.25f), Asphalt);
    AddBlock(TEXT("CrossStreetSidewalkA"), FVector(-1380.0f, -950.0f, 5.0f), FVector(1.0f, 22.0f, 0.12f), Concrete);
    AddBlock(TEXT("CrossStreetSidewalkB"), FVector(-420.0f, -950.0f, 5.0f), FVector(1.0f, 22.0f, 0.12f), Concrete);
}

void ANVRWorldBuilder::BuildStartingHome()
{
    const FVector Home(-1050.0f, -1250.0f, 0.0f);
    const FLinearColor Stucco(0.72f, 0.66f, 0.54f, 1.0f);
    const FLinearColor Roof(0.20f, 0.18f, 0.17f, 1.0f);
    const FLinearColor Trim(0.90f, 0.88f, 0.81f, 1.0f);
    const FLinearColor Glass(0.15f, 0.34f, 0.43f, 1.0f);

    AddBlock(TEXT("HomeFirstFloor"), Home + FVector(0, 0, 180), FVector(10.0f, 8.0f, 3.6f), Stucco);
    AddBlock(TEXT("HomeSecondFloor"), Home + FVector(-80, 0, 540), FVector(8.0f, 7.0f, 3.4f), Stucco);
    AddBlock(TEXT("HomeRoof"), Home + FVector(-80, 0, 900), FVector(8.5f, 7.5f, 0.35f), Roof);
    AddBlock(TEXT("Garage"), Home + FVector(760, -120, 150), FVector(4.5f, 7.0f, 3.0f), Stucco);
    AddBlock(TEXT("GarageDoor"), Home + FVector(760, -480, 145), FVector(3.8f, 0.08f, 2.45f), Trim);
    AddBlock(TEXT("FrontDoor"), Home + FVector(80, -405, 115), FVector(0.75f, 0.08f, 2.2f), Roof);
    AddBlock(TEXT("FrontWindowLeft"), Home + FVector(-300, -410, 220), FVector(1.5f, 0.08f, 1.3f), Glass);
    AddBlock(TEXT("FrontWindowRight"), Home + FVector(350, -410, 220), FVector(1.5f, 0.08f, 1.3f), Glass);
    AddBlock(TEXT("UpperWindow"), Home + FVector(-80, -355, 570), FVector(1.6f, 0.08f, 1.5f), Glass);
    AddBlock(TEXT("Driveway"), Home + FVector(600, -850, -8), FVector(5.0f, 6.0f, 0.08f), Concrete);
    AddBlock(TEXT("FrontYard"), Home + FVector(-650, -700, -18), FVector(4.0f, 4.0f, 0.12f), FLinearColor(0.18f, 0.28f, 0.14f, 1.0f));
    AddLabel(TEXT("STARTING HOME  |  4,429 SQ FT  |  3-CAR GARAGE"), Home + FVector(0, -520, 1030), 58.0f);

    ANVRWorldInteractable* GarageControl = GetWorld()->SpawnActor<ANVRWorldInteractable>(Home + FVector(760, -620, 100), FRotator::ZeroRotator);
    if (GarageControl)
    {
        GarageControl->InteractionType = ENVRInteractionType::GarageDoor;
        GarageControl->InteractionLabel = FText::FromString(TEXT("Garage door control"));
        GarageControl->LabelComponent->SetText(FText::FromString(TEXT("[E] GARAGE DOOR")));
    }
}

void ANVRWorldBuilder::BuildTesla()
{
    const FVector Car(-300.0f, -1850.0f, 65.0f);
    const FLinearColor Purple(0.24f, 0.055f, 0.42f, 1.0f);
    const FLinearColor Black(0.025f, 0.03f, 0.04f, 1.0f);
    const FLinearColor Glass(0.08f, 0.16f, 0.21f, 1.0f);

    AddBlock(TEXT("TeslaLowerBody"), Car, FVector(235.0f, 100.0f, 36.0f), Purple);
    AddBlock(TEXT("TeslaCabin"), Car + FVector(-15.0f, 0.0f, 58.0f), FVector(125.0f, 82.0f, 43.0f), Glass);
    AddBlock(TEXT("TeslaHood"), Car + FVector(145.0f, 0.0f, 15.0f), FVector(85.0f, 98.0f, 22.0f), Purple);
    AddBlock(TEXT("TeslaTrunk"), Car + FVector(-185.0f, 0.0f, 18.0f), FVector(55.0f, 98.0f, 24.0f), Purple);

    for (int32 Side : {-1, 1})
    {
        for (int32 Axle : {-1, 1})
        {
            if (UStaticMeshComponent* Wheel = AddCylinder(FString::Printf(TEXT("TeslaWheel_%d_%d"), Side, Axle),
                Car + FVector(Axle * 145.0f, Side * 92.0f, -20.0f),
                FVector(42.0f, 18.0f, 42.0f), Black))
            {
                Wheel->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
            }
        }
    }

    AddLabel(TEXT("PURPLE ELECTRIC SPORTS CAR"), Car + FVector(0, 0, 175), 38.0f);

    ANVRWorldInteractable* KeyPickup = GetWorld()->SpawnActor<ANVRWorldInteractable>(Car + FVector(0, -240, 20), FRotator::ZeroRotator);
    if (KeyPickup)
    {
        KeyPickup->InteractionType = ENVRInteractionType::TeslaKey;
        KeyPickup->InteractionLabel = FText::FromString(TEXT("Starting Tesla key"));
        KeyPickup->LabelComponent->SetText(FText::FromString(TEXT("[E] CLAIM TESLA KEY")));
    }
}

void ANVRWorldBuilder::BuildCostco()
{
    const FVector Store(2100.0f, 1250.0f, 0.0f);
    const FLinearColor Warehouse(0.55f, 0.58f, 0.59f, 1.0f);
    const FLinearColor Blue(0.035f, 0.12f, 0.34f, 1.0f);
    const FLinearColor Red(0.72f, 0.045f, 0.055f, 1.0f);

    AddBlock(TEXT("CostcoWarehouse"), Store, FVector(10.0f, 8.0f, 4.5f), Warehouse);
    AddBlock(TEXT("CostcoBlueSign"), Store + FVector(0, -810, 300), FVector(5.5f, 0.12f, 1.0f), Blue);
    AddBlock(TEXT("CostcoRedSignStripe"), Store + FVector(0, -825, 210), FVector(5.0f, 0.08f, 0.12f), Red);
    AddBlock(TEXT("CostcoEntrance"), Store + FVector(0, -820, 90), FVector(2.4f, 0.08f, 1.8f), FLinearColor(0.12f, 0.22f, 0.26f, 1.0f));
    AddBlock(TEXT("CostcoParkingLot"), Store + FVector(0, -1450, -18), FVector(18.0f, 7.0f, 0.12f), FLinearColor(0.11f, 0.12f, 0.13f, 1.0f));
    AddLabel(TEXT("COSTCO WHOLESALE"), Store + FVector(0, -850, 520), 125.0f);

    ANVRWorldInteractable* Checkout = GetWorld()->SpawnActor<ANVRWorldInteractable>(Store + FVector(450, -950, 110), FRotator::ZeroRotator);
    if (Checkout)
    {
        Checkout->InteractionType = ENVRInteractionType::CostcoCheckout;
        Checkout->ItemName = TEXT("Gaming accessory");
        Checkout->ItemPrice = 129.99;
        Checkout->InteractionLabel = FText::FromString(TEXT("Costco electronics checkout"));
        Checkout->LabelComponent->SetText(FText::FromString(TEXT("[E] BUY GAMING ACCESSORY  |  $129.99")));
    }
}

void ANVRWorldBuilder::BuildNeighborhood()
{
    const FLinearColor Sand(0.62f, 0.56f, 0.46f, 1.0f);
    const FLinearColor Roof(0.22f, 0.18f, 0.15f, 1.0f);
    const FLinearColor Green(0.12f, 0.25f, 0.12f, 1.0f);
    const FLinearColor Trunk(0.22f, 0.13f, 0.07f, 1.0f);

    for (int32 I = 0; I < 5; ++I)
    {
        const float X = -2400.0f + I * 850.0f;
        AddBlock(FString::Printf(TEXT("NeighborhoodHome_%d"), I), FVector(X, 1100.0f, 110.0f), FVector(4.0f, 3.5f, 2.2f), Sand);
        AddBlock(FString::Printf(TEXT("NeighborhoodRoof_%d"), I), FVector(X, 1100.0f, 340.0f), FVector(4.2f, 3.7f, 0.18f), Roof);
    }

    for (int32 I = 0; I < 12; ++I)
    {
        const float X = -2600.0f + I * 480.0f;
        AddCylinder(FString::Printf(TEXT("TreeTrunk_%d"), I), FVector(X, 650.0f, 110.0f), FVector(32.0f, 32.0f, 110.0f), Trunk);
        AddBlock(FString::Printf(TEXT("TreeCanopy_%d"), I), FVector(X, 650.0f, 330.0f), FVector(1.8f, 1.8f, 1.8f), Green);
    }
}