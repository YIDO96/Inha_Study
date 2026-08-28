// Fill out your copyright notice in the Description page of Project Settings.


#include "ISWeaponComponent.h"

#include "ISCharacter.h" 
#include "ISWeaponBase.h"
#include "ISWeaponInterface.h"

// Sets default values for this component's properties
UISWeaponComponent::UISWeaponComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

}


// Called when the game starts
void UISWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
	OwnerCharacter = CastChecked<AISCharacter>(GetOwner());

	EquipWeapon(DefaultWeaponClass, WeaponSocketName); // ½º½º·Î ÀåÂø
}


// Called every frame
void UISWeaponComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UISWeaponComponent::EquipWeapon(TSubclassOf<AISWeaponBase> WeaponClass, FName SocketName)
{
	if (not WeaponClass) return;

	if (not OwnerCharacter) return;

	if (CurrentWeapon)
	{
		UnEquipWeapon(CurrentWeapon.GetClass());
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerCharacter;
	SpawnParams.Instigator = OwnerCharacter;

	AISWeaponBase* NewWeapon = GetWorld()->SpawnActor<AISWeaponBase>(WeaponClass, SpawnParams);
	if (!NewWeapon) return;

	CurrentWeapon = NewWeapon;

	CurrentWeapon->AttachToComponent(OwnerCharacter->GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);


	//if (NewWeapon)
	//{
	//	NewWeapon->AttachToComponent(OwnerCharacter->GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale, SocketName);
	//	CurrentWeapon = NewWeapon;
	//}
}

void UISWeaponComponent::UnEquipWeapon(TSubclassOf<AISWeaponBase> WeaponClassToUnEquip)
{
	if (not WeaponClassToUnEquip || not CurrentWeapon) return;

	if (not CurrentWeapon->IsA(WeaponClassToUnEquip)) return;

	UAbilitySystemComponent* ASC = OwnerCharacter->GetAbilitySystemComponent();

	if (ASC)
	{

	}

	CurrentWeapon->Destroy();
	CurrentWeapon = nullptr;
}

void UISWeaponComponent::Attack()
{
	if (CurrentWeapon)
	{
		IISWeaponInterface::Execute_Attack(CurrentWeapon);
	}
}

