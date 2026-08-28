// Fill out your copyright notice in the Description page of Project Settings.


#include "ISRifleBullet.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

// Sets default values
AISRifleBullet::AISRifleBullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	Collision->SetCollisionProfileName(TEXT("BlockAll"));

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	StaticMesh->SetupAttachment(Collision);
	StaticMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ConstructorHelpers::FObjectFinder<UStaticMesh> TempMesh(TEXT("/Script/Engine.StaticMesh'/Game/Assets/MilitaryWeapSilver/Weapons/AssaultRifleA_Ammo.AssaultRifleA_Ammo'"));
	if (TempMesh.Succeeded())
	{
		StaticMesh->SetStaticMesh(TempMesh.Object);
	}

	
	MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MoveMentComponent"));
	MovementComponent->SetUpdatedComponent(Collision);

	MovementComponent->InitialSpeed = 5000;		// 초기 속도
	MovementComponent->MaxSpeed = 5000;			// 최대 속도
	MovementComponent->bShouldBounce = true;	// 반동 여부
	MovementComponent->Bounciness = 0.3f;		// 반동
}

// Called when the game starts or when spawned
void AISRifleBullet::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AISRifleBullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

