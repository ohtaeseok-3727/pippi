#pragma once

#include "Components/ActorComponent.h"
#include "NpcTraitComponents.generated.h"

UCLASS(Abstract, Blueprintable, ClassGroup = (NPC))
class PIPPI_API UNpcTraitComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	FName GetTraitId() const { return TraitId; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC|Trait")
	FName TraitId;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "NPC|Trait")
	FText DisplayName;
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcComposureTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcComposureTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcDexterityTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcDexterityTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcIntelligenceTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcIntelligenceTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcSpatialAwarenessTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcSpatialAwarenessTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcCreativityTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcCreativityTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UNpcIntuitionTraitComponent : public UNpcTraitComponent
{
	GENERATED_BODY()

public:
	UNpcIntuitionTraitComponent();
};
