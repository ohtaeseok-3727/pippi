#include "NpcTraitComponents.h"

#define LOCTEXT_NAMESPACE "NpcTraits"

UNpcComposureTraitComponent::UNpcComposureTraitComponent()
{
	TraitId = TEXT("Composure");
	DisplayName = LOCTEXT("Composure", "침착함");
}

UNpcDexterityTraitComponent::UNpcDexterityTraitComponent()
{
	TraitId = TEXT("Dexterity");
	DisplayName = LOCTEXT("Dexterity", "손재주");
}

UNpcIntelligenceTraitComponent::UNpcIntelligenceTraitComponent()
{
	TraitId = TEXT("Intelligence");
	DisplayName = LOCTEXT("Intelligence", "총명함");
}

UNpcSpatialAwarenessTraitComponent::UNpcSpatialAwarenessTraitComponent()
{
	TraitId = TEXT("SpatialAwareness");
	DisplayName = LOCTEXT("SpatialAwareness", "공간감각");
}

UNpcCreativityTraitComponent::UNpcCreativityTraitComponent()
{
	TraitId = TEXT("Creativity");
	DisplayName = LOCTEXT("Creativity", "창의력");
}

UNpcIntuitionTraitComponent::UNpcIntuitionTraitComponent()
{
	TraitId = TEXT("Intuition");
	DisplayName = LOCTEXT("Intuition", "직관력");
}

#undef LOCTEXT_NAMESPACE
