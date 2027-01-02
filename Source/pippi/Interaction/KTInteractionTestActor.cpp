#include "KTInteractionTestActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AKTInteractionTestActor::AKTInteractionTestActor()
{
    auto* Cube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cube"));
    SetRootComponent(Cube);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Asset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Cube->SetStaticMesh(Asset.Object);
    Cube->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    InteractionText = NSLOCTEXT("KTInteraction", "TestPrompt", "상호작용하기");
}

FText AKTInteractionTestActor::GetInteractionText_Implementation(APawn* Player) const
{
    return InteractionText;
}

void AKTInteractionTestActor::Interact_Implementation(APawn* Player)
{
    if (GEngine) GEngine->AddOnScreenDebugMessage(uint64(GetUniqueID()), 1.5f, FColor::Green, TEXT("상호작용 성공!"));
    UE_LOG(LogTemp, Display, TEXT("KT: interaction success %s"), *GetName());
}
