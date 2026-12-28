#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "KTNpcCloneTestPlayerController.generated.h"

class AKTNpcCloneStation;
class FReply;
class STextBlock;
class SWidget;
class UKTNpcCloneDefinition;

UCLASS()
class PIPPI_API AKTNpcCloneTestPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void ToggleCloneMenu();
	FReply ChooseClone(TWeakObjectPtr<AKTNpcCloneStation> Station, TWeakObjectPtr<UKTNpcCloneDefinition> Definition);
	FReply CloseCloneMenu();

	TSharedPtr<SWidget> CloneMenu;
	TSharedPtr<STextBlock> CloneStatus;
};

UCLASS()
class PIPPI_API AKTNpcCloneTestGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AKTNpcCloneTestGameMode();
};
