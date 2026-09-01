// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_Run.h"
#include "DebugHelper.h"

#include "ISCharacter.h"

UGA_Run::UGA_Run()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Run::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	LOG_DEBUG("GA_Weapon_Fire ActivateAbility called");

	if (not CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (AISCharacter* Character = Cast<AISCharacter>(ActorInfo->AvatarActor.Get()))
	{
		Character->SetWalkSpeed(600.f);
	}
}

void UGA_Run::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputReleased(Handle, ActorInfo, ActivationInfo);

	// 입력이 떼어졌을 때 능력을 종료 (EndAbility 호출)
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}


void UGA_Run::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (AISCharacter* Character = Cast<AISCharacter>(ActorInfo->AvatarActor.Get()))
	{
		Character->SetWalkSpeed(200.f);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
