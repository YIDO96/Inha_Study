// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "ISEnemyFSMComponent.h"
#include "ISEnemyAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class INHA_STUDY_API UISEnemyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	void AnimNotify_AttackEnd();

	UFUNCTION()
	void AnimNotify_DieEnd();

	UFUNCTION(BlueprintCallable, Category = FSMEvent)
	void OnEndAttackAnimation();

	UFUNCTION(BlueprintCallable, Category = FSMEvent)
	void PlayDamageAnim(FName sectionName);

public :
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = FSM)
	EEnemyState AnimState;

	UPROPERTY(EditDefaultsOnly, Category = PlayerAnim)
	TObjectPtr<class UAnimMontage> DamageMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = FSM)
	bool bAttackPlay = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = FSM)
	bool bDieDone = false;
};
