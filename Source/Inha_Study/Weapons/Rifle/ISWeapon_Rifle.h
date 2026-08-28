// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ISWeaponBase.h"
#include "ISWeapon_Rifle.generated.h"

/**
 * 
 */
UCLASS()
class INHA_STUDY_API AISWeapon_Rifle : public AISWeaponBase
{
	GENERATED_BODY()

public:
	AISWeapon_Rifle();
	virtual void Attack_Implementation() override;
};
