#include "KTNpcTraitComponents.h"

#define LOCTEXT_NAMESPACE "NpcTraits"

UKTNpcComposureTraitComponent::UKTNpcComposureTraitComponent()
{
	TraitId = TEXT("Composure");
	DisplayName = LOCTEXT("Composure", "침착함");
}

UKTNpcDexterityTraitComponent::UKTNpcDexterityTraitComponent()
{
	TraitId = TEXT("Dexterity");
	DisplayName = LOCTEXT("Dexterity", "손재주");
}

UKTNpcIntelligenceTraitComponent::UKTNpcIntelligenceTraitComponent()
{
	TraitId = TEXT("Intelligence");
	DisplayName = LOCTEXT("Intelligence", "총명함");
}

UKTNpcSpatialAwarenessTraitComponent::UKTNpcSpatialAwarenessTraitComponent()
{
	TraitId = TEXT("SpatialAwareness");
	DisplayName = LOCTEXT("SpatialAwareness", "공간감각");
}

UKTNpcCreativityTraitComponent::UKTNpcCreativityTraitComponent()
{
	TraitId = TEXT("Creativity");
	DisplayName = LOCTEXT("Creativity", "창의력");
}

UKTNpcIntuitionTraitComponent::UKTNpcIntuitionTraitComponent()
{
	TraitId = TEXT("Intuition");
	DisplayName = LOCTEXT("Intuition", "직관력");
}

#undef LOCTEXT_NAMESPACE
