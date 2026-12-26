#include "NpcAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "NpcCharacter.h"

DEFINE_LOG_CATEGORY_STATIC(LogNpcAI, Log, All);

void ANpcAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	const ANpcCharacter* Npc = Cast<ANpcCharacter>(InPawn);
	if (Npc && (!Npc->BehaviorTree || !RunBehaviorTree(Npc->BehaviorTree)))
	{
		UE_LOG(LogNpcAI, Warning, TEXT("Could not start the Behavior Tree for %s."), *GetNameSafe(InPawn));
	}
}
