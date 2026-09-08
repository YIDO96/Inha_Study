// Fill out your copyright notice in the Description page of Project Settings.


#include "ISEnemy.h"
#include "ISEnemyFSMComponent.h"

// Sets default values
AISEnemy::AISEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ConstructorHelpers::FObjectFinder<USkeletalMesh> TempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/Assets/ThirdPersonTemplate/Characters/Mannequins/Meshes/SKM_Manny_Simple.SKM_Manny_Simple'"));
	if (TempMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(TempMesh.Object);
		GetMesh()->SetRelativeLocationAndRotation(FVector(0, 0, -88), FRotator(0, -90, 0));
	}

	EnemyFSMComponent = CreateDefaultSubobject<UISEnemyFSMComponent>(TEXT("EnemyFSMComponent"));

	ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstance(TEXT("AnimBlueprint'/Game/Enemy/ABP_EnemyAnim.ABP_EnemyAnim_C'"));
	if (AnimInstance.Succeeded())
	{
		GetMesh()->SetAnimInstanceClass(AnimInstance.Class);
	}
}

// Called when the game starts or when spawned
void AISEnemy::BeginPlay()
{
	Super::BeginPlay();
	

	TWeakObjectPtr<AISEnemy> WeakEnemy = this;


	if (!WeakEnemy.IsValid()) return;


}

// Called every frame
void AISEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AISEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AISEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (EnemyFSMComponent)
	{
		EnemyFSMComponent->ApplyDamage(ActualDamage);
	}

	return ActualDamage;
}

