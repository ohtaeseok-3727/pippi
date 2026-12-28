#include "KTNpcRestTasks.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Engine/TargetPoint.h"
#include "NavigationSystem.h"
#include "KTNpcCharacter.h"

UKTBTTask_SelectNpcRestDestination::UKTBTTask_SelectNpcRestDestination(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	NodeName = TEXT("Select NPC rest destination");
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UKTBTTask_SelectNpcRestDestination, BlackboardKey));
}

EBTNodeResult::Type UKTBTTask_SelectNpcRestDestination::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	AAIController* Controller = OwnerComp.GetAIOwner();
	const AKTNpcCharacter* Npc = Controller ? Cast<AKTNpcCharacter>(Controller->GetPawn()) : nullptr;
	const FBlackboard::FKey Key = BlackboardKey.GetSelectedKeyID();
	if (!Blackboard || Key == FBlackboard::InvalidKey)
	{
		return EBTNodeResult::Failed;
	}

	Blackboard->ClearValue(Key);
	if (!Npc)
	{
		return EBTNodeResult::Failed;
	}

	if (const ATargetPoint* Room = Npc->GetRoomRestDestination())
	{
		return Blackboard->SetValue<UBlackboardKeyType_Vector>(Key, Room->GetActorLocation())
			? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
	}

	UNavigationSystemV1* Navigation = UNavigationSystemV1::GetCurrent(Npc->GetWorld());
	const FVector Origin = Npc->GetNavAgentLocation();
	ANavigationData* NavData = Navigation
		? Navigation->GetNavDataForProps(Npc->GetNavAgentPropertiesRef(), Origin) : nullptr;
	FNavLocation Destination;
	if (!NavData || !Navigation->GetRandomReachablePointInRadius(Origin, Npc->RoamRadius, Destination, NavData))
	{
		return EBTNodeResult::Failed;
	}

	return Blackboard->SetValue<UBlackboardKeyType_Vector>(Key, Destination.Location)
		? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
}

UKTBTTask_RecordNpcRestArrival::UKTBTTask_RecordNpcRestArrival()
{
	NodeName = TEXT("Record NPC rest arrival");
}

EBTNodeResult::Type UKTBTTask_RecordNpcRestArrival::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* Controller = OwnerComp.GetAIOwner();
	AKTNpcCharacter* Npc = Controller ? Cast<AKTNpcCharacter>(Controller->GetPawn()) : nullptr;
	if (!Npc)
	{
		return EBTNodeResult::Failed;
	}

	Npc->RecordRestArrival();
	return EBTNodeResult::Succeeded;
}
