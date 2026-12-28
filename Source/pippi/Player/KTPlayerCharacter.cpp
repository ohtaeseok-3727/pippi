#include "KTPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/LocalPlayer.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

AKTPlayerCharacter::AKTPlayerCharacter()
{
    GetCapsuleComponent()->InitCapsuleSize(36.f, 90.f);
    GetMesh()->SetRelativeLocationAndRotation(FVector(0, 0, -90), FRotator(0, -90, 0));
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0, 540, 0);

    Boom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    Boom->SetupAttachment(GetCapsuleComponent());
    Boom->TargetArmLength = 320.f;
    Boom->TargetOffset = FVector(0, 0, 65);
    Boom->bUsePawnControlRotation = true;
    Boom->bDoCollisionTest = true;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    Camera->SetupAttachment(Boom, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;
}

void AKTPlayerCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    UEnhancedInputComponent* Enhanced = CastChecked<UEnhancedInputComponent>(Input);
    if (!Context)
    {
        Context = NewObject<UInputMappingContext>(this);
        MoveAction = NewObject<UInputAction>(this);
        MoveAction->ValueType = EInputActionValueType::Axis2D;
        MoveAction->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;
        LookAction = NewObject<UInputAction>(this);
        LookAction->ValueType = EInputActionValueType::Axis2D;
        SprintAction = NewObject<UInputAction>(this);
        SprintAction->ValueType = EInputActionValueType::Boolean;

        // Keys contribute on X. Swizzle forward/back to Y after applying their sign.
        for (const FKey& Key : {EKeys::W, EKeys::A, EKeys::S, EKeys::D})
        {
            auto& Mapping = Context->MapKey(MoveAction, Key);
            if (Key == EKeys::S || Key == EKeys::A)
                Mapping.Modifiers.Add(NewObject<UInputModifierNegate>(Context));
            if (Key == EKeys::W || Key == EKeys::S)
                Mapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(Context));
        }
        Context->MapKey(LookAction, EKeys::Mouse2D);
        Context->MapKey(SprintAction, EKeys::LeftShift);
    }
    Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
    Enhanced->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Triggered, this, &ThisClass::Sprint);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Completed, this, &ThisClass::Sprint);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Canceled, this, &ThisClass::Sprint);
}

void AKTPlayerCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    const auto* PC = Cast<APlayerController>(GetController());
    auto* Subsystem = PC ? ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()) : nullptr;
    if (Subsystem && Context)
    {
        Subsystem->AddMappingContext(Context, 0);
        UE_LOG(LogTemp, Display, TEXT("KT: movement inputs ready for %s"), *GetClass()->GetName());
    }
}

void AKTPlayerCharacter::RemoveContext()
{
    const auto* PC = Cast<APlayerController>(GetController());
    if (PC && Context)
        if (auto* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
            Subsystem->RemoveMappingContext(Context);
}

void AKTPlayerCharacter::UnPossessed()
{
    RemoveContext();
    Super::UnPossessed();
}

void AKTPlayerCharacter::EndPlay(const EEndPlayReason::Type Reason)
{
    RemoveContext();
    Super::EndPlay(Reason);
}

void AKTPlayerCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>().GetClampedToMaxSize(1.f);
    const FRotator Yaw(0, GetControlRotation().Yaw, 0);
    AddMovementInput(Yaw.RotateVector(FVector::ForwardVector), Axis.Y);
    AddMovementInput(Yaw.RotateVector(FVector::RightVector), Axis.X);
}

void AKTPlayerCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D Delta = Value.Get<FVector2D>();
    AddControllerYawInput(Delta.X * LookSensitivity);
    AddControllerPitchInput(-Delta.Y * LookSensitivity);
}

void AKTPlayerCharacter::Sprint(const FInputActionValue& Value)
{
    GetCharacterMovement()->MaxWalkSpeed = Value.Get<bool>() ? SprintSpeed : WalkSpeed;
}

AKTMovementTestMode::AKTMovementTestMode()
{
    DefaultPawnClass = AKTPlayerCharacter::StaticClass();
}

UClass* AKTMovementTestMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
    static const FSoftClassPath PlayerPath(TEXT("/Game/Characters/Player/BP_PippiPlayer.BP_PippiPlayer_C"));
    if (UClass* PlayerClass = PlayerPath.TryLoadClass<AKTPlayerCharacter>())
        return PlayerClass;
    return Super::GetDefaultPawnClassForController_Implementation(InController);
}

void AKTMovementTestMode::RestartPlayer(AController* NewPlayer)
{
    Super::RestartPlayer(NewPlayer);
    auto* Player = NewPlayer ? Cast<AKTPlayerCharacter>(NewPlayer->GetPawn()) : nullptr;
    if (!Player) return;

    // Reuse the single preview BP. Never edit the generated Blueprint or the map.
    if (!IsValid(Appearance))
    {
        for (TActorIterator<AActor> It(GetWorld()); It; ++It)
        {
            if (It->GetClass()->GetPathName() == TEXT("/Game/MetaHumans/Pippi/BP_Pippi.BP_Pippi_C"))
            {
                Appearance = *It;
                break;
            }
        }
    }
    if (!IsValid(Appearance))
    {
        UE_LOG(LogTemp, Warning, TEXT("KT: place BP_Pippi in the movement test map"));
        return;
    }
    Appearance->SetActorEnableCollision(false);
    if (Appearance->AttachToComponent(Player->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale))
    {
        UE_LOG(LogTemp, Display, TEXT("KT: attached %s at %s"), *Appearance->GetName(), *Appearance->GetActorLocation().ToString());
    }
}
