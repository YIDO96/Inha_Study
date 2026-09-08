// Fill out your copyright notice in the Description page of Project Settings.


#include "ISPlayerAnimInstance.h"

#include "ISCharacter.h"
#include "GameFramework\CharacterMovementComponent.h"
#include "Kismet\KismetMathLibrary.h"

void UISPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Character = Cast<AISCharacter>(TryGetPawnOwner());
	if (Character)
	{
		MovementComponent = Character->GetCharacterMovement();
	}
}

void UISPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (Character && MovementComponent)
	{
		Velocity = Character->GetVelocity();
		GroundSpeed = Velocity.Size2D();
		bShouldMove = (MovementComponent->GetCurrentAcceleration().Size() > 0) && (GroundSpeed >= 0.01f);
		bIsFalling = MovementComponent->IsFalling();

		Direction = CalculateDirection(Velocity, Character->GetActorRotation());


		FRotator AimOffset = FRotator(AimPitch, AimYaw, 0);
		FRotator AimRotation = UKismetMathLibrary::NormalizedDeltaRotator(Character->GetControlRotation(), Character->GetActorRotation());

		FRotator InterpRotation = UKismetMathLibrary::RInterpTo(AimOffset, AimRotation, DeltaSeconds, 15.f);

		AimPitch = UKismetMathLibrary::ClampAngle(InterpRotation.Pitch, -90.f, 90.f);
		AimYaw = UKismetMathLibrary::ClampAngle(InterpRotation.Yaw, -90.f, 90.f);
	}
}

void UISPlayerAnimInstance::PlayAttackMontage()
{
	Montage_Play(AttackMontage);
}
