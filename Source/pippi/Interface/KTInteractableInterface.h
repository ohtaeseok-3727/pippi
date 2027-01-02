#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "KTInteractableInterface.generated.h"

UINTERFACE(BlueprintType, Blueprintable)
class PIPPI_API UKTInteractableInterface : public UInterface
{
    GENERATED_BODY()
};

class PIPPI_API IKTInteractableInterface
{
    GENERATED_BODY()

public:
    // Return an empty label when the interaction is unavailable.
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
    FText GetInteractionText(APawn* Player) const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interaction")
    void Interact(APawn* Player);
};
