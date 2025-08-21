
#pragma once

#include "CoreMinimal.h"
#include "Character/LODCharacter.h"
#include "LODPlayerCharacter.generated.h"

struct FInputActionValue;
class UInputMappingContext;
class UCameraComponent;
class USpringArmComponent;
class UInputAction;

UCLASS()
class ALODPlayerCharacter : public ALODCharacter
{
	GENERATED_BODY()

public:
	ALODPlayerCharacter();
	virtual void PawnClientRestart() override;
	virtual void BeginPlay() override;
	virtual void Jump() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
private:
	void HandleLookInput(const FInputActionValue& InputActionValue);
	void HandleMoveInput(const FInputActionValue& InputActionValue);
	void SetupGameplayCameraBehavior();
	
	UPROPERTY(VisibleAnywhere, Category = "Essential Variables")
	TObjectPtr<APlayerController> OwningPlayerController;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> GameplayInputMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveInputAction;
};
