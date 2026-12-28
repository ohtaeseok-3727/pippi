#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "KTNpcRestTasks.generated.h"

UCLASS()
class PIPPI_API UKTBTTask_SelectNpcRestDestination : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UKTBTTask_SelectNpcRestDestination(const FObjectInitializer& ObjectInitializer);

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};

UCLASS()
class PIPPI_API UKTBTTask_RecordNpcRestArrival : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UKTBTTask_RecordNpcRestArrival();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
