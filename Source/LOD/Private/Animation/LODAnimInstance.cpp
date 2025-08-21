
#include "Animation/LODAnimInstance.h"
#include "Character/LODCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"
#include "Kismet/KismetMathLibrary.h"


void ULODAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	OwnerCharacter = Cast<ALODCharacter>(TryGetPawnOwner());
	if (OwnerCharacter)
	{
		CharacterMovement = OwnerCharacter->GetCharacterMovement();
	}
}

void ULODAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	if (CharacterMovement)
	{
		CharacterVelocity = CharacterMovement->Velocity;
		GroundSpeed = CharacterVelocity.Size2D();
		bIsMoving = (GroundSpeed != 0);

		bIsInAir = (CharacterMovement->IsFalling());
	}
	if (OwnerCharacter)
	{
		HandleLeaning(DeltaSeconds);
		HandleAimOffset(DeltaSeconds);
		HandleMovementDirection(DeltaSeconds);
	}
}

void ULODAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
}

void ULODAnimInstance::HandleMovementDirection(float DeltaSeconds)
{
	const float RawDirection = UKismetAnimationLibrary::CalculateDirection(CharacterVelocity, FRotator(0.f, CurrentYaw, 0.f));
	const FRotator InterpFrom = FRotator(0.f, MovementDirectionInDegrees, 0.f);
	const FRotator InterpTo = FRotator(0.f, RawDirection, 0.f);
	MovementDirectionInDegrees = FMath::RInterpTo(InterpFrom, InterpTo, DeltaSeconds, MovementDirectionInterpSpeed).Yaw;
}

void ULODAnimInstance::HandleLeaning(float DeltaSeconds)
{
	CurrentYaw = OwnerCharacter->GetActorRotation().Yaw;
	const float DeltaYaw = FMath::FindDeltaAngleDegrees(CurrentYaw, PreviousYaw);
	const float YawRate = (DeltaYaw / DeltaSeconds);
	PreviousYaw = CurrentYaw;

	float LeanTarget = 0.f;
	LeanTarget = FMath::Clamp(YawRate / MaxYawRateForFullLean, -1.f, 1.f);
	LeanAmount = FMath::FInterpTo(LeanAmount, LeanTarget, DeltaSeconds, LeanInterpRate);
}

void ULODAnimInstance::HandleAimOffset(float DeltaSeconds)
{
	const FRotator CameraRotation = OwnerCharacter->GetBaseAimRotation();
	const FRotator CharacterRotation = OwnerCharacter->GetActorRotation();
	const FRotator AimDeltaRotation = UKismetMathLibrary::NormalizedDeltaRotator(CameraRotation, CharacterRotation);

	const float TargetAimYaw = -FMath::Clamp(AimDeltaRotation.Yaw * AimOffsetStrength, -AimOffsetYawClamp, AimOffsetYawClamp);
	const float TargetAimPitch = FMath::Clamp(AimDeltaRotation.Pitch * AimOffsetStrength, -AimOffsetPitchClamp, AimOffsetPitchClamp);

	AimOffsetYaw = FMath::FInterpTo(AimOffsetYaw, TargetAimYaw, DeltaSeconds, AimOffsetInterpSpeed);
	AimOffsetPitch = FMath::FInterpTo(AimOffsetPitch, TargetAimPitch, DeltaSeconds, AimOffsetInterpSpeed);
}
