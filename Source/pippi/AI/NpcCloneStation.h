#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NpcCloneStation.generated.h"

class ANpcCharacter;
class UNpcCloneDefinition;

UCLASS()
class PIPPI_API ANpcCloneStation : public AActor
{
	GENERATED_BODY()

public:
	ANpcCloneStation();

	const TArray<TObjectPtr<UNpcCloneDefinition>>& GetCloneOptions() const { return CloneOptions; }
	ANpcCharacter* TryClone(UNpcCloneDefinition& Definition);

	UPROPERTY(EditAnywhere, Category = "Clone")
	TArray<TObjectPtr<UNpcCloneDefinition>> CloneOptions;
};
