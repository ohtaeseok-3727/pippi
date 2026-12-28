#include "KTNpcAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "KTNpcCharacter.h"

DEFINE_LOG_CATEGORY_STATIC(LogNpcAI, Log, All);

void AKTNpcAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	const AKTNpcCharacter* Npc = Cast<AKTNpcCharacter>(InPawn);
	if (Npc && (!Npc->BehaviorTree || !RunBehaviorTree(Npc->BehaviorTree)))
	{
		UE_LOG(LogNpcAI, Warning, TEXT("Could not start the Behavior Tree for %s."), *GetNameSafe(InPawn));
	}
}
