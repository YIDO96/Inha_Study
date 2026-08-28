// Fill out your copyright notice in the Description page of Project Settings.


#include "ISWeapon_Rifle.h"

AISWeapon_Rifle::AISWeapon_Rifle()
{

	ConstructorHelpers::FObjectFinder<USkeletalMesh> TempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/Assets/MilitaryWeapSilver/Weapons/Assault_Rifle_A.Assault_Rifle_A'"));

	if (TempMesh.Succeeded())
	{
		WeaponMesh->SetSkeletalMesh(TempMesh.Object);
	}
}

void AISWeapon_Rifle::Fire_Implementation()
{
}
