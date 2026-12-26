#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "NpcRestTasks.generated.h"

UCLASS()
class PIPPI_API UBTTask_SelectNpcRestDestination : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTTask_SelectNpcRestDestination(const FObjectInitializer& ObjectInitializer);

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};

UCLASS()
class PIPPI_API UBTTask_RecordNpcRestArrival : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RecordNpcRestArrival();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
