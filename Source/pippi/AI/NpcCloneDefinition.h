#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "NpcCloneDefinition.generated.h"

class ANpcCharacter;
class UAnimInstance;
class UAnimMontage;
class UNpcTraitComponent;
class USkeletalMesh;

UCLASS()
class PIPPI_API UNpcCloneDefinition : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	FName JobId;

	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	TSubclassOf<ANpcCharacter> CharacterClass;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance")
	TObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Animation")
	TSubclassOf<UAnimInstance> AnimClass;

	/** Default work animation montage for this clone's job. */
	UPROPERTY(EditDefaultsOnly, Category = "Clone|Animation")
	TObjectPtr<UAnimMontage> WorkMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Traits", meta = (AllowAbstract = "false"))
	TArray<TSubclassOf<UNpcTraitComponent>> TraitComponentClasses;
};
