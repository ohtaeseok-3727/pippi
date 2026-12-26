#include "NpcCharacter.h"

#include "Engine/TargetPoint.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NpcAIController.h"
#include "NpcTraitComponents.h"

ANpcCharacter::ANpcCharacter()
{
	AIControllerClass = ANpcAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->MaxWalkSpeed = 200.0f;
}

void ANpcCharacter::AddCloneTraits(const TArray<TSubclassOf<UNpcTraitComponent>>& TraitClasses)
{
	for (const TSubclassOf<UNpcTraitComponent>& TraitClass : TraitClasses)
	{
		if (!TraitClass || TraitClass->HasAnyClassFlags(CLASS_Abstract) || FindComponentByClass(TraitClass))
		{
			continue;
		}

		UNpcTraitComponent* Trait = NewObject<UNpcTraitComponent>(this, TraitClass);
		AddInstanceComponent(Trait);
		Trait->RegisterComponent();
	}
}

const ATargetPoint* ANpcCharacter::GetRoomRestDestination() const
{
	if (CompletedRoamMoves >= RoamMovesBeforeRoomRest && IsValid(AssignedRestPoint))
	{
		return AssignedRestPoint;
	}
	return nullptr;
}

void ANpcCharacter::RecordRestArrival()
{
	// The cycle advances only after Move To succeeds.
	const bool bIsRoomRest = GetRoomRestDestination() != nullptr;
	if (bIsRoomRest)
	{
		CompletedRoamMoves = 0;
	}
	else if (CompletedRoamMoves < RoamMovesBeforeRoomRest)
	{
		++CompletedRoamMoves;
	}

	OnRestDestinationReached.Broadcast(bIsRoomRest);
}
