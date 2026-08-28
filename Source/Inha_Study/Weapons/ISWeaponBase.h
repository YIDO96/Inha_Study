// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISWeaponInterface.h"
#include "ISWeaponBase.generated.h"

UCLASS()
class INHA_STUDY_API AISWeaponBase : public AActor, public IISWeaponInterface
{
	GENERATED_BODY()
public:	
	// Sets default values for this actor's properties
	AISWeaponBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


protected:
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TObjectPtr<class USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(EditAnywhere)
	TSubclassOf<class AISWeaponBulletBase> BulletClass;
};
