// Fill out your copyright notice in the Description page of Project Settings.


#include "ISEnemyAnimInstance.h"
#include "ISEnemy.h"

void UISEnemyAnimInstance::AnimNotify_AttackEnd()
{
	OnEndAttackAnimation();
}

void UISEnemyAnimInstance::AnimNotify_DieEnd()
{
	bDieDone = true;
}

void UISEnemyAnimInstance::OnEndAttackAnimation()
{
	bAttackPlay = false;
}

void UISEnemyAnimInstance::PlayDamageAnim(FName sectionName)
{
	AISEnemy* Enemy = Cast<AISEnemy>(TryGetPawnOwner());
	if (Enemy)
	{
		Enemy->PlayAnimMontage(DamageMontage, 1, sectionName);
	}

}
