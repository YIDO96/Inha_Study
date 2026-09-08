// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ISPlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class INHA_STUDY_API UISPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;


	void PlayAttackMontage();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	TObjectPtr<class ACharacter> Character;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	TObjectPtr<class UCharacterMovementComponent> MovementComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	FVector Velocity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	float GroundSpeed = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	float Direction = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	bool bShouldMove = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	bool bIsFalling = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	float AimPitch = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = PlayerAnim)
	float AimYaw = 0;


	UPROPERTY(EditDefaultsOnly, Category = PlayerAnim)
	TObjectPtr<class UAnimMontage> AttackMontage;
};
