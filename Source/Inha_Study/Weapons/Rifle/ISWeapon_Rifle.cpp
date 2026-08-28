// Fill out your copyright notice in the Description page of Project Settings.


#include "ISWeapon_Rifle.h"
#include "DebugHelper.h"

#include "ISWeaponBulletBase.h"

AISWeapon_Rifle::AISWeapon_Rifle()
{

	ConstructorHelpers::FObjectFinder<USkeletalMesh> TempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/Assets/MilitaryWeapSilver/Weapons/Assault_Rifle_A.Assault_Rifle_A'"));

	if (TempMesh.Succeeded())
	{
		WeaponMesh->SetSkeletalMesh(TempMesh.Object);
	}
}

void AISWeapon_Rifle::Attack_Implementation()
{
	LOG_DEBUG("Attack_Implementation called, WeaponMesh=%d, BulletClass=%d", WeaponMesh != nullptr, BulletClass != nullptr);

	UWorld* World = GetWorld();
	if (!World || !WeaponMesh) return;

	FTransform MuzzleTransform = WeaponMesh->GetSocketTransform(TEXT("MuzzleFlash"));

	FActorSpawnParameters SpawnParams;
	
	// 무기(Weapon)의 Owner인 캐릭터를 총알의 Owner로 설정
	AActor* CharacterOwner = GetOwner();
	SpawnParams.Owner = CharacterOwner ? CharacterOwner : this;
	SpawnParams.Instigator = Cast<APawn>(CharacterOwner);

	// ★ 핵심: 캐릭터 캡슐과 겹쳐도 물리적으로 밀리지 않고 무조건 지정 위치에 스폰
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	World->SpawnActor<AISWeaponBulletBase>(BulletClass, MuzzleTransform, SpawnParams);
}
