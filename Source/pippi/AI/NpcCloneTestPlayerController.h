#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "NpcCloneTestPlayerController.generated.h"

class ANpcCloneStation;
class FReply;
class STextBlock;
class SWidget;
class UNpcCloneDefinition;

UCLASS()
class PIPPI_API ANpcCloneTestPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void ToggleCloneMenu();
	FReply ChooseClone(TWeakObjectPtr<ANpcCloneStation> Station, TWeakObjectPtr<UNpcCloneDefinition> Definition);
	FReply CloseCloneMenu();

	TSharedPtr<SWidget> CloneMenu;
	TSharedPtr<STextBlock> CloneStatus;
};

UCLASS()
class PIPPI_API ANpcCloneTestGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANpcCloneTestGameMode();
};
