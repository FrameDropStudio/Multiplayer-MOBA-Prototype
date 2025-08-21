
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "LODCharacter.generated.h"

UCLASS()
class ALODCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ALODCharacter();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
