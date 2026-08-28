// Fill out your copyright notice in the Description page of Project Settings.


#include "ISPlayerState.h"

#include "AbilitySystemComponent.h"

AISPlayerState::AISPlayerState()
{
	ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("ASC"));
	ASC->SetIsReplicated(true);
}

UAbilitySystemComponent* AISPlayerState::GetAbilitySystemComponent() const
{
	return ASC;
}
