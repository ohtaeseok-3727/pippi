#include "NpcCharacter.h"

#include "Components/CapsuleComponent.h"
#include "Components/ChildActorComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/TargetPoint.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GroomBindingAsset.h"
#include "GroomComponent.h"
#include "NpcAIController.h"
#include "NpcCloneDefinition.h"
#include "NpcTraitComponents.h"

ANpcCharacter::ANpcCharacter()
{
	AIControllerClass = ANpcAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	bUseControllerRotationYaw = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->MaxWalkSpeed = 200.0f;

	CloneAppearance = CreateDefaultSubobject<UChildActorComponent>(TEXT("CloneAppearance"));
	CloneAppearance->SetupAttachment(GetCapsuleComponent());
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

void ANpcCharacter::ApplyCloneAppearance(const UNpcCloneDefinition& Definition)
{
	if (!Definition.AppearanceActorClass || Definition.AppearanceActorClass->IsChildOf<APawn>())
	{
		return;
	}

	CloneAppearance->SetRelativeLocation(FVector(0.0, 0.0, -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
	CloneAppearance->SetChildActorClass(Definition.AppearanceActorClass);
	AActor* Appearance = CloneAppearance->GetChildActor();
	if (!Appearance)
	{
		return;
	}

	Appearance->SetActorEnableCollision(false);
	GetMesh()->SetHiddenInGame(true);
	if (!Definition.bOverrideScalpHair)
	{
		return;
	}

	UGroomComponent* Hair = FindObjectFast<UGroomComponent>(Appearance, Definition.ScalpHairComponentName);
	if (!Hair)
	{
		UE_LOG(LogTemp, Warning, TEXT("Clone %s: scalp groom component %s was not found."),
			*GetName(), *Definition.ScalpHairComponentName.ToString());
		return;
	}

	UGroomAsset* Groom = Definition.ScalpHairGroom.Get();
	if (!Groom)
	{
		Hair->SetVisibility(false);
		return;
	}

	UGroomBindingAsset* Binding = Definition.ScalpHairBinding.Get();
	const USkeletalMeshComponent* Face = Cast<USkeletalMeshComponent>(Hair->GetAttachParent());
	if (!Binding || !Face || Binding->GetGroom() != Groom || Binding->GetTargetSkeletalMesh() != Face->GetSkeletalMeshAsset())
	{
		UE_LOG(LogTemp, Warning, TEXT("Clone %s: scalp groom %s needs a binding for its face mesh."),
			*GetName(), *GetNameSafe(Groom));
		return;
	}

	Hair->EmptyOverrideMaterials();
	Hair->SetGroomAsset(Groom, Binding);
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
