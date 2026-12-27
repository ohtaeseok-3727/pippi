#include "NpcCloneStation.h"

#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "NpcCharacter.h"
#include "NpcCloneDefinition.h"

ANpcCloneStation::ANpcCloneStation()
{
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint")));
}

ANpcCharacter* ANpcCloneStation::TryClone(UNpcCloneDefinition& Definition)
{
	if (!HasAuthority() || !CloneOptions.Contains(&Definition) || Definition.JobId.IsNone()
		|| !Definition.CharacterClass || Definition.CharacterClass->HasAnyClassFlags(CLASS_Abstract))
	{
		return nullptr;
	}

	const FTransform SpawnTransform = GetActorTransform();
	ANpcCharacter* Npc = GetWorld()->SpawnActorDeferred<ANpcCharacter>(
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
