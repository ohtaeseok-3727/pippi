#include "KTAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UKTAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);

    // The assembled MetaHuman is a separate actor attached to the player.
    AActor* Owner = GetOwningActor();
    ACharacter* Character = Cast<ACharacter>(Owner);
    if (!Character && Owner)
        Character = Cast<ACharacter>(Owner->GetAttachParentActor());

    const FVector Velocity = Character ? Character->GetVelocity() : FVector::ZeroVector;
    GroundSpeed = Velocity.Size2D();
    bShouldMove = GroundSpeed > 3.f;
    const bool bWasFalling = bIsFalling;
    bIsFalling = Character && Character->GetCharacterMovement()->IsFalling();

    if (bIsFalling)
    {
        LandingTimeLeft = 0.f;
        PoseIndex = Velocity.Z > 0.f ? 1 : 2;
    }
    else
    {
        // Recover sooner when the player keeps moving after touchdown.
        if (bWasFalling && Character) LandingTimeLeft = 0.36f;
        if (bShouldMove) LandingTimeLeft = FMath::Min(LandingTimeLeft, 0.12f);
        PoseIndex = LandingTimeLeft > 0.f ? 3 : 0;
        LandingTimeLeft = FMath::Max(0.f, LandingTimeLeft - DeltaSeconds);
    }
}
