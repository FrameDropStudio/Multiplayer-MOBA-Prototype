
#include "Character/LODCharacter.h"

ALODCharacter::ALODCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ALODCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ALODCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALODCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

