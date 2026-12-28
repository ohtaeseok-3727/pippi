#include "KTNpcCloneTestPlayerController.h"

#include "Components/InputComponent.h"
#include "Engine/GameViewportClient.h"
#include "EngineUtils.h"
#include "GameFramework/DefaultPawn.h"
#include "Input/Reply.h"
#include "KTNpcCloneDefinition.h"
#include "KTNpcCloneStation.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "NpcCloneTest"

AKTNpcCloneTestGameMode::AKTNpcCloneTestGameMode()
{
	PlayerControllerClass = AKTNpcCloneTestPlayerController::StaticClass();
	DefaultPawnClass = ADefaultPawn::StaticClass();
}

void AKTNpcCloneTestPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::P, IE_Pressed, this, &AKTNpcCloneTestPlayerController::ToggleCloneMenu);
}

void AKTNpcCloneTestPlayerController::ToggleCloneMenu()
{
	if (CloneMenu)
	{
		CloseCloneMenu();
		return;
	}

	UGameViewportClient* Viewport = GetWorld()->GetGameViewport();
	if (!IsLocalController() || !Viewport)
	{
		return;
	}

	TActorIterator<AKTNpcCloneStation> Stations(GetWorld());
	AKTNpcCloneStation* Station = Stations ? *Stations : nullptr;
	if (!Station)
	{
		return;
	}

	TSharedRef<SVerticalBox> Options = SNew(SVerticalBox);
	Options->AddSlot().AutoHeight().Padding(0, 0, 0, 16)
	[
		SNew(STextBlock)
		.Text(LOCTEXT("ChooseJob", "복제할 직업 선택"))
		.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
	];

	TSharedPtr<SButton> FirstOption;
	for (UKTNpcCloneDefinition* Definition : Station->GetCloneOptions())
	{
		if (!IsValid(Definition))
		{
			continue;
		}

		const TSharedRef<SButton> Button = SNew(SButton)
			.Text(Definition->DisplayName)
			.HAlign(HAlign_Center)
			.ContentPadding(FMargin(14.0f, 10.0f))
			.OnClicked(FOnClicked::CreateUObject(this, &AKTNpcCloneTestPlayerController::ChooseClone,
				TWeakObjectPtr<AKTNpcCloneStation>(Station), TWeakObjectPtr<UKTNpcCloneDefinition>(Definition)));
		Options->AddSlot().AutoHeight().Padding(0, 0, 0, 8)[Button];
		if (!FirstOption)
		{
			FirstOption = Button;
		}
	}

	SAssignNew(CloneStatus, STextBlock)
		.Text(FirstOption ? FText::GetEmpty() : LOCTEXT("NoOptions", "복제할 수 있는 직업이 없습니다."))
		.AutoWrapText(true);
	Options->AddSlot().AutoHeight().Padding(0, 0, 0, 8)[CloneStatus.ToSharedRef()];
	TSharedRef<SButton> CloseButton = SNew(SButton)
		.Text(LOCTEXT("Close", "닫기"))
		.OnClicked(FOnClicked::CreateUObject(this, &AKTNpcCloneTestPlayerController::CloseCloneMenu));
	Options->AddSlot().AutoHeight().HAlign(HAlign_Right)[CloseButton];

	SAssignNew(CloneMenu, SOverlay)
	+ SOverlay::Slot()
	[
		SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.BorderBackgroundColor(FLinearColor(0.0f, 0.0f, 0.0f, 0.65f))
	]
	+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center)
	[
		SNew(SBox).WidthOverride(360.0f)
		[
			SNew(SBorder)
			.Padding(24.0f)
			.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
			.BorderBackgroundColor(FLinearColor(0.055f, 0.07f, 0.09f))
			[Options]
		]
	];

	Viewport->AddViewportWidgetContent(CloneMenu.ToSharedRef());
	bShowMouseCursor = true;
	FInputModeGameAndUI InputMode;
	InputMode.SetWidgetToFocus(FirstOption ? FirstOption.ToSharedRef() : CloseButton);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);
}

FReply AKTNpcCloneTestPlayerController::ChooseClone(
	TWeakObjectPtr<AKTNpcCloneStation> Station, TWeakObjectPtr<UKTNpcCloneDefinition> Definition)
{
	if (Station.IsValid() && Definition.IsValid() && Station->TryClone(*Definition.Get()))
	{
		return CloseCloneMenu();
	}
	if (CloneStatus)
	{
		CloneStatus->SetText(LOCTEXT("SpawnFailed", "복제하지 못했습니다. 복제 위치를 확인하세요."));
	}
	return FReply::Handled();
}

FReply AKTNpcCloneTestPlayerController::CloseCloneMenu()
{
	if (CloneMenu)
	{
		if (UGameViewportClient* Viewport = GetWorld()->GetGameViewport())
		{
			Viewport->RemoveViewportWidgetContent(CloneMenu.ToSharedRef());
		}
		CloneMenu.Reset();
		CloneStatus.Reset();
		bShowMouseCursor = false;
		SetInputMode(FInputModeGameOnly());
	}
	return FReply::Handled();
}

void AKTNpcCloneTestPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CloseCloneMenu();
	Super::EndPlay(EndPlayReason);
}

#undef LOCTEXT_NAMESPACE
