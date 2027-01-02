#include "KTInteractionComponent.h"
#include "../Interface/KTInteractableInterface.h"
#include "Engine/Engine.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

UKTInteractionComponent::UKTInteractionComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f;
}

void UKTInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction)
{
    Super::TickComponent(DeltaTime, TickType, TickFunction);
    RefreshTarget();
}

void UKTInteractionComponent::ClearPrompt()
{
    CurrentInteractable.Reset();
    if (GEngine) GEngine->RemoveOnScreenDebugMessage(GetUniqueID());
}

void UKTInteractionComponent::EndPlay(const EEndPlayReason::Type Reason)
{
    ClearPrompt();
    Super::EndPlay(Reason);
}

void UKTInteractionComponent::RefreshTarget()
{
    APawn* Player = Cast<APawn>(GetOwner());
    if (!Player || !Player->IsPlayerControlled() || !Player->IsLocallyControlled())
    {
        ClearPrompt();
        return;
    }

    const FVector Origin = Player->GetActorLocation();
    const FVector Forward = FRotator(0, Player->GetControlRotation().Yaw, 0).Vector();
    const float MinDot = FMath::Cos(FMath::DegreesToRadians(HalfAngle));
    FCollisionQueryParams Params(SCENE_QUERY_STAT(KTInteraction), false, Player);
    TArray<FOverlapResult> Hits;
    GetWorld()->OverlapMultiByObjectType(Hits, Origin, FQuat::Identity,
        FCollisionObjectQueryParams::AllObjects, FCollisionShape::MakeSphere(InteractionDistance), Params);

    AActor* Best = nullptr;
    FText Label;
    double BestScore = -1;
    TSet<AActor*> Seen;
    for (const FOverlapResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (!IsValid(Target) || Seen.Contains(Target) || Target->IsHidden() ||
            !Target->Implements<UKTInteractableInterface>()) continue;
        Seen.Add(Target);

        const FVector Point = Target->GetComponentsBoundingBox(true).GetCenter();
        const FVector Delta = Point - Origin;
        const double Distance = Delta.Size();
        const double Dot = FVector::DotProduct(Forward, Delta.GetSafeNormal2D());
        if (Distance > InteractionDistance || Dot < MinDot) continue;

        // Prefer the center of the view, then nearer objects.
        const double Score = Dot - 0.25 * Distance / InteractionDistance;
        if (Score <= BestScore) continue;
        FHitResult Block;
        if (GetWorld()->LineTraceSingleByChannel(Block, Player->GetPawnViewLocation(), Point, ECC_Visibility, Params)
            && Block.GetActor() != Target) continue;

        const FText Text = IKTInteractableInterface::Execute_GetInteractionText(Target, Player);
        if (Text.IsEmpty() || !IsValid(Target)) continue;
        BestScore = Score;
        Best = Target;
        Label = Text;
    }
    if (!Best)
    {
        ClearPrompt();
        return;
    }
    CurrentInteractable = Best;
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(uint64(GetUniqueID()), 0.2f, FColor::Yellow, TEXT("[F] ") + Label.ToString());
}

void UKTInteractionComponent::TryInteract()
{
    RefreshTarget();
    if (AActor* Target = CurrentInteractable.Get())
    {
        IKTInteractableInterface::Execute_Interact(Target, CastChecked<APawn>(GetOwner()));
        if (!CurrentInteractable.IsValid()) ClearPrompt();
    }
}
