#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../Interface/KTInteractableInterface.h"
#include "KTInteractionTestActor.generated.h"

UCLASS()
class PIPPI_API AKTInteractionTestActor : public AActor, public IKTInteractableInterface
{
    GENERATED_BODY()
public:
    AKTInteractionTestActor();
    virtual FText GetInteractionText_Implementation(APawn* Player) const override;
    virtual void Interact_Implementation(APawn* Player) override;

private:
    UPROPERTY(EditAnywhere, Category="Interaction")
    FText InteractionText;
};
