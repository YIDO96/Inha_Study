// Fill out your copyright notice in the Description page of Project Settings.


#include "GA_Weapon_Fire.h"
#include "DebugHelper.h"

#include "ISCharacter.h"
#include "ISWeaponComponent.h"
#include "ISPlayerAnimInstance.h"


UGA_Weapon_Fire::UGA_Weapon_Fire()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UGA_Weapon_Fire::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	LOG_DEBUG("GA_Weapon_Fire ActivateAbility called");

	if (not CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (AISCharacter* Character = Cast<AISCharacter>(ActorInfo->AvatarActor.Get()))
	{
		if (UISWeaponComponent* WeaponComp = Character->GetWeaponComponent())
		{
			auto anim = Cast<UISPlayerAnimInstance>(Character->GetMesh()->GetAnimInstance());
			anim->PlayAttackMontage();
			WeaponComp->Attack();
		}
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}
