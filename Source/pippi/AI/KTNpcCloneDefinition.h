#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "KTNpcCloneDefinition.generated.h"

class AKTNpcCharacter;
class UAnimInstance;
class UAnimMontage;
class UGroomAsset;
class UGroomBindingAsset;
class UKTNpcTraitComponent;
class USkeletalMesh;

UCLASS()
class PIPPI_API UKTNpcCloneDefinition : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	FName JobId;

	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, Category = "Clone")
	TSubclassOf<AKTNpcCharacter> CharacterClass;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance")
	TObjectPtr<USkeletalMesh> SkeletalMesh;

	/** Optional assembled visual actor, placed at the clone's feet. */
	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance", meta = (DisallowedClasses = "/Script/Engine.Pawn"))
	TSubclassOf<AActor> AppearanceActorClass;

	/** Override the visual actor's scalp hair. Leave the groom empty for a shaved head. */
	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance|Hair")
	bool bOverrideScalpHair = false;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance|Hair", meta = (EditCondition = "bOverrideScalpHair"))
	FName ScalpHairComponentName = TEXT("Hair");

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance|Hair", meta = (EditCondition = "bOverrideScalpHair"))
	TObjectPtr<UGroomAsset> ScalpHairGroom;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Appearance|Hair", meta = (EditCondition = "bOverrideScalpHair"))
	TObjectPtr<UGroomBindingAsset> ScalpHairBinding;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Animation")
	TSubclassOf<UAnimInstance> AnimClass;

	/** Default work animation montage for this clone's job. */
	UPROPERTY(EditDefaultsOnly, Category = "Clone|Animation")
	TObjectPtr<UAnimMontage> WorkMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Clone|Traits", meta = (AllowAbstract = "false"))
	TArray<TSubclassOf<UKTNpcTraitComponent>> TraitComponentClasses;
};
