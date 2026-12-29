#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "KTPlayerController.generated.h"

UCLASS()
class PIPPI_API AKTPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AKTPlayerController();

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<class UInputMappingContext> PlayerContext;
};
