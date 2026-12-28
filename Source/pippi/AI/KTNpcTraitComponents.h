#pragma once

#include "Components/ActorComponent.h"
#include "KTNpcTraitComponents.generated.h"

UCLASS(Abstract, Blueprintable, ClassGroup = (NPC))
class PIPPI_API UKTNpcTraitComponent : public UActorComponent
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
class PIPPI_API UKTNpcComposureTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcComposureTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UKTNpcDexterityTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcDexterityTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UKTNpcIntelligenceTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcIntelligenceTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UKTNpcSpatialAwarenessTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcSpatialAwarenessTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UKTNpcCreativityTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcCreativityTraitComponent();
};

UCLASS(ClassGroup = (NPC), meta = (BlueprintSpawnableComponent))
class PIPPI_API UKTNpcIntuitionTraitComponent : public UKTNpcTraitComponent
{
	GENERATED_BODY()

public:
	UKTNpcIntuitionTraitComponent();
};
