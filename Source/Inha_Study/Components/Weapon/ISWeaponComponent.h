// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ISWeaponComponent.generated.h"


class AISWeaponBase;
class AISCharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INHA_STUDY_API UISWeaponComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UISWeaponComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;


	void EquipWeapon(TSubclassOf<AISWeaponBase> WeaponClass, FName SocketName);
	void UnEquipWeapon(TSubclassOf<AISWeaponBase> WeaponClassToUnEquip);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Attack();
private:
	TObjectPtr<AISCharacter> OwnerCharacter;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TObjectPtr<AISWeaponBase> CurrentWeapon;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<AISWeaponBase> DefaultWeaponClass;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	FName WeaponSocketName;
};
