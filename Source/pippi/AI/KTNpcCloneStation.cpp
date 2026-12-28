#include "KTNpcCloneStation.h"

#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "KTNpcCharacter.h"
#include "KTNpcCloneDefinition.h"

AKTNpcCloneStation::AKTNpcCloneStation()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint")));
}

AKTNpcCharacter* AKTNpcCloneStation::TryClone(UKTNpcCloneDefinition& Definition)
{
	if (!HasAuthority() || !CloneOptions.Contains(&Definition) || Definition.JobId.IsNone()
		|| !Definition.CharacterClass || Definition.CharacterClass->HasAnyClassFlags(CLASS_Abstract))
	{
		return nullptr;
	}

	const FTransform SpawnTransform = GetActorTransform();
	AKTNpcCharacter* Npc = GetWorld()->SpawnActorDeferred<AKTNpcCharacter>(
		Definition.CharacterClass, SpawnTransform, this, nullptr,
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding);
	if (Npc)
	{
		Npc->JobId = Definition.JobId;
		Npc->AddCloneTraits(Definition.TraitComponentClasses);
		Npc->FinishSpawning(SpawnTransform);
		if (IsValid(Npc))
		{
			Npc->ApplyCloneAppearance(Definition);
		}
	}
	return IsValid(Npc) ? Npc : nullptr;
}
