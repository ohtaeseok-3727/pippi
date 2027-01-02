#include "KTPlayerCharacter.h"
#include "../Components/KTInteractionComponent.h"
#include "../Interaction/KTInteractionTestActor.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "KTPlayerController.h"
#include "KTAnimInstance.h"
#include "Engine/SkeletalMesh.h"
#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "GroomComponent.h"
#include "InputAction.h"
#include "UObject/ConstructorHelpers.h"

AKTPlayerCharacter::AKTPlayerCharacter()
{
    static ConstructorHelpers::FObjectFinder<UInputAction> MoveAsset(TEXT("/Game/Input/IA_Move"));
    static ConstructorHelpers::FObjectFinder<UInputAction> RotateAsset(TEXT("/Game/Input/IA_Rotate"));
    static ConstructorHelpers::FObjectFinder<UInputAction> SprintAsset(TEXT("/Game/Input/IA_Sprint"));
    static ConstructorHelpers::FObjectFinder<UInputAction> JumpAsset(TEXT("/Game/Input/IA_Jump"));
    MoveAction = MoveAsset.Object;
    LookAction = RotateAsset.Object;
    SprintAction = SprintAsset.Object;
    JumpAction = JumpAsset.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> OutfitAction(TEXT("/Game/Input/IA_ToggleOutfit"));
    ToggleOutfitAction = OutfitAction.Object;
    static ConstructorHelpers::FObjectFinder<UInputAction> InteractAsset(TEXT("/Game/Input/IA_Interact"));
    InteractAction = InteractAsset.Object;
    Interaction = CreateDefaultSubobject<UKTInteractionComponent>(TEXT("Interaction"));
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> SuitMesh(TEXT("/Game/Characters/Spacesuit/SK_KTAstronaut"));
    static ConstructorHelpers::FClassFinder<UKTAnimInstance> SuitBP(TEXT("/Game/Characters/Spacesuit/Suit_ABP_KTPlayer"));
    Spacesuit = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Spacesuit"));
    Spacesuit->SetupAttachment(GetMesh());
    Spacesuit->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Spacesuit->SetGenerateOverlapEvents(false);
    Spacesuit->SetSkeletalMesh(SuitMesh.Object);
    Spacesuit->SetAnimInstanceClass(SuitBP.Class);
    Spacesuit->SetHiddenInGame(true);
    Spacesuit->SetVisibility(false);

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
    // Keep the silhouette sharp during fast vertical camera movement.
    Camera->PostProcessSettings.bOverride_MotionBlurAmount = true;
    Camera->PostProcessSettings.MotionBlurAmount = 0.f;
}

void AKTPlayerCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    UEnhancedInputComponent* Enhanced = CastChecked<UEnhancedInputComponent>(Input);
    if (!ensure(MoveAction && LookAction && SprintAction && JumpAction)) return;

    if (InteractAction)
        Enhanced->BindAction(InteractAction, ETriggerEvent::Started, Interaction.Get(), &UKTInteractionComponent::TryInteract);
    if (ToggleOutfitAction)
        Enhanced->BindAction(ToggleOutfitAction, ETriggerEvent::Started, this, &ThisClass::ToggleOutfit);
    Enhanced->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
    Enhanced->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
    Enhanced->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ACharacter::StopJumping);
    Enhanced->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
    Enhanced->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Triggered, this, &ThisClass::Sprint);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Completed, this, &ThisClass::Sprint);
    Enhanced->BindAction(SprintAction, ETriggerEvent::Canceled, this, &ThisClass::Sprint);
}

void AKTPlayerCharacter::SetIndoorAppearance(AActor* Appearance)
{
    IndoorAppearance = Appearance;
    SetSpacesuitEquipped(false);
}

void AKTPlayerCharacter::ToggleOutfit()
{
    SetSpacesuitEquipped(!bSpacesuitEquipped);
}

void AKTPlayerCharacter::SetSpacesuitEquipped(bool bEquip)
{
    if (!IsValid(IndoorAppearance)) return;
    if (bEquip && (!Spacesuit->GetSkeletalMeshAsset() || !Spacesuit->GetAnimInstance())) return;

    bSpacesuitEquipped = bEquip;
    IndoorAppearance->SetActorHiddenInGame(bEquip);
    Spacesuit->SetHiddenInGame(!bEquip);
    Spacesuit->SetVisibility(bEquip);
}

void AKTPlayerCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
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
    static ConstructorHelpers::FClassFinder<AKTPlayerController> ControllerBP(
        TEXT("/Game/Characters/Player/BP_KTPlayerController"));
    PlayerControllerClass = ControllerBP.Succeeded() ? ControllerBP.Class.Get() : AKTPlayerController::StaticClass();
    DefaultPawnClass = AKTPlayerCharacter::StaticClass();
    static ConstructorHelpers::FClassFinder<UKTAnimInstance> AnimBP(
        TEXT("/Game/Animations/Locomotion/ABP_KTPlayer"));
    BodyAnimClass = AnimBP.Class;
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

    // Test fixture only. Do not modify the level or spawn duplicates on respawn.
    if (GetWorld()->GetMapName().EndsWith(TEXT("MetahumanTest")) &&
        !TActorIterator<AKTInteractionTestActor>(GetWorld()))
    {
        const FVector Forward = FRotator(0, NewPlayer->GetControlRotation().Yaw, 0).Vector();
        FVector Location = Player->GetActorLocation() + Forward * 220.f;
        Location.Z += 50.f - Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
        GetWorld()->SpawnActor<AKTInteractionTestActor>(Location, FRotator::ZeroRotator);
    }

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
        Player->SetIndoorAppearance(Appearance);
        // Only override scalp hair on this test player, leaving the shared groom asset intact.
        TInlineComponentArray<UGroomComponent*> Grooms(Appearance);
        for (UGroomComponent* Hair : Grooms)
        {
            if (Hair->GetFName() != TEXT("Hair")) continue;

            auto& Settings = Hair->SimulationSettings;
            // Seed the override with the active setting so the setter refreshes simulation resources.
            Settings.SolverSettings.bEnableSimulation = Hair->IsSimulationEnable(0, 0);
            Settings.bOverrideSettings = true;
            Hair->SetEnableSimulation(false);
            break;
        }

        // Keep the MetaHuman face and clothing animation pipelines intact.
        TInlineComponentArray<USkeletalMeshComponent*> Components(Appearance);
        for (USkeletalMeshComponent* Body : Components)
        {
            const USkeletalMesh* Mesh = Body->GetSkeletalMeshAsset();
            if (!Mesh || Mesh->GetFName() != TEXT("SKM_MHC_Pippi_BodyMesh")) continue;

            if (!ensure(BodyAnimClass)) return;
            Body->SetAnimInstanceClass(BodyAnimClass);
            UE_LOG(LogTemp, Display, TEXT("KT: %s on %s"), *GetNameSafe(Body->GetAnimInstance()), *Body->GetName());
            return;
        }
        UE_LOG(LogTemp, Warning, TEXT("KT: Pippi body mesh not found"));
    }
}
