// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_Weapon_Fire.generated.h"

/**
 * 
 */
UCLASS()
class INHA_STUDY_API UGA_Weapon_Fire : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_Weapon_Fire();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;


};
