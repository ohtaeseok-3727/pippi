#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "KTPlayerCharacter.generated.h"

class UInputAction;
struct FInputActionValue;

UCLASS()
class PIPPI_API AKTPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AKTPlayerCharacter();
    void SetIndoorAppearance(AActor* Appearance);

    UFUNCTION(BlueprintCallable, Category="Outfit")
    void SetSpacesuitEquipped(bool bEquip);

    UFUNCTION(BlueprintCallable, Category="Outfit")
    void ToggleOutfit();

    UPROPERTY(BlueprintReadOnly, Transient, Category="Outfit")
    bool bSpacesuitEquipped = false;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    virtual void PawnClientRestart() override;

private:
    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<class USpringArmComponent> Boom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<class UCameraComponent> Camera;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> SprintAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> ToggleOutfitAction;

    UPROPERTY(EditDefaultsOnly, Category="Input")
    TObjectPtr<UInputAction> InteractAction;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Interaction", meta=(AllowPrivateAccess="true"))
    TObjectPtr<class UKTInteractionComponent> Interaction;

    UPROPERTY(VisibleAnywhere, Category="Outfit")
    TObjectPtr<USkeletalMeshComponent> Spacesuit;

    UPROPERTY(Transient)
    TObjectPtr<AActor> IndoorAppearance;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0"))
    float WalkSpeed = 240.f;

    UPROPERTY(EditDefaultsOnly, Category="Movement", meta=(ClampMin="0"))
    float SprintSpeed = 520.f;

    UPROPERTY(EditDefaultsOnly, Category="Camera", meta=(ClampMin="0"))
    float LookSensitivity = 1.f;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Sprint(const FInputActionValue& Value);

};

// Only the MetaHuman test level uses the placed character as its visual.
UCLASS()
class PIPPI_API AKTMovementTestMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AKTMovementTestMode();
    virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;
    virtual void RestartPlayer(AController* NewPlayer) override;

private:
    UPROPERTY(Transient)
    TObjectPtr<AActor> Appearance;

    UPROPERTY(EditDefaultsOnly, Category="Animation")
    TSubclassOf<class UKTAnimInstance> BodyAnimClass;
};
