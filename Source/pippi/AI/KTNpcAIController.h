#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "KTNpcAIController.generated.h"

UCLASS()
class PIPPI_API AKTNpcAIController : public AAIController
{
	GENERATED_BODY()

protected:
	virtual void OnPossess(APawn* InPawn) override;
};
