#include "KTPlayerController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "UObject/ConstructorHelpers.h"

AKTPlayerController::AKTPlayerController()
{
    static ConstructorHelpers::FObjectFinder<UInputMappingContext> Asset(TEXT("/Game/Input/IMC_Player"));
    PlayerContext = Asset.Object;
}

void AKTPlayerController::BeginPlay()
{
    Super::BeginPlay();
    if (auto* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (ensure(PlayerContext))
        {
            Input->AddMappingContext(PlayerContext, 0);
            UE_LOG(LogTemp, Display, TEXT("KT: %s registered %s"), *GetName(), *PlayerContext->GetName());
        }
    }
}

void AKTPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
    if (auto* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
    {
        if (PlayerContext) Input->RemoveMappingContext(PlayerContext);
    }
    Super::EndPlay(Reason);
}
