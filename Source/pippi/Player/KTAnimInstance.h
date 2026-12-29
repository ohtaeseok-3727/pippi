#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "KTAnimInstance.generated.h"

UCLASS()
class PIPPI_API UKTAnimInstance : public UAnimInstance
{
    GENERATED_BODY()

public:
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

    UPROPERTY(BlueprintReadOnly, Transient, Category="Locomotion")
    float GroundSpeed = 0.f;

    UPROPERTY(BlueprintReadOnly, Transient, Category="Locomotion")
    bool bIsFalling = false;

    UPROPERTY(BlueprintReadOnly, Transient, Category="Locomotion")
    bool bShouldMove = false;

    // ABP_KTPlayer blend inputs: ground, jump, fall, land.
    UPROPERTY(BlueprintReadOnly, Transient, Category="Locomotion")
    int32 PoseIndex = 0;

private:
    float LandingTimeLeft = 0.f;
};
