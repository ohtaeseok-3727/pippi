#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "KTNpcCharacter.generated.h"

class ATargetPoint;
class UBehaviorTree;
class UChildActorComponent;
class UKTNpcCloneDefinition;
class UKTNpcTraitComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FNpcRestDestinationReached, bool, bIsRoomRest);

UCLASS(Blueprintable)
class PIPPI_API AKTNpcCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AKTNpcCharacter();

	const ATargetPoint* GetRoomRestDestination() const;
	void RecordRestArrival();
	void AddCloneTraits(const TArray<TSubclassOf<UKTNpcTraitComponent>>& TraitClasses);
	void ApplyCloneAppearance(const UKTNpcCloneDefinition& Definition);

	/** Fired after a successful move to a roaming point or the assigned room. */
	UPROPERTY(BlueprintAssignable, Category = "NPC|Rest")
	FNpcRestDestinationReached OnRestDestinationReached;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "NPC|Clone")
	FName JobId;

	UPROPERTY(EditAnywhere, Category = "NPC|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(EditInstanceOnly, Category = "NPC|Rest")
	TObjectPtr<ATargetPoint> AssignedRestPoint;

	UPROPERTY(EditAnywhere, Category = "NPC|Rest", meta = (ClampMin = "1", Units = "cm"))
	float RoamRadius = 500.0f;

	UPROPERTY(EditAnywhere, Category = "NPC|Rest", meta = (ClampMin = "0"))
	int32 RoamMovesBeforeRoomRest = 2;

private:
	UPROPERTY(VisibleAnywhere, Category = "NPC|Clone")
	TObjectPtr<UChildActorComponent> CloneAppearance;

	int32 CompletedRoamMoves = 0;
};
