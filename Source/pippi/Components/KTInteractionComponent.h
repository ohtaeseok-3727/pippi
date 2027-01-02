#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "KTInteractionComponent.generated.h"

UCLASS(ClassGroup=(Gameplay), meta=(BlueprintSpawnableComponent))
class PIPPI_API UKTInteractionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UKTInteractionComponent();
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction) override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void TryInteract();

    UPROPERTY(BlueprintReadOnly, Transient, Category="Interaction")
    TWeakObjectPtr<AActor> CurrentInteractable;

private:
    UPROPERTY(EditAnywhere, Category="Interaction", meta=(ClampMin="1", Units="cm"))
    float InteractionDistance = 250.f;

    UPROPERTY(EditAnywhere, Category="Interaction", meta=(ClampMin="1", ClampMax="90", Units="deg"))
    float HalfAngle = 45.f;

    void RefreshTarget();
    void ClearPrompt();
};
