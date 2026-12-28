#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KTNpcCloneStation.generated.h"

class AKTNpcCharacter;
class UKTNpcCloneDefinition;

UCLASS()
class PIPPI_API AKTNpcCloneStation : public AActor
{
	GENERATED_BODY()

public:
	AKTNpcCloneStation();

	const TArray<TObjectPtr<UKTNpcCloneDefinition>>& GetCloneOptions() const { return CloneOptions; }
	AKTNpcCharacter* TryClone(UKTNpcCloneDefinition& Definition);

	UPROPERTY(EditAnywhere, Category = "Clone")
	TArray<TObjectPtr<UKTNpcCloneDefinition>> CloneOptions;
};
