// Fill out your copyright notice in the Description page of Project Settings.


#include "ISWeaponBulletBase.h"

#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"


// Sets default values
AISWeaponBulletBase::AISWeaponBulletBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	SetRootComponent(Collision);
	Collision->SetCollisionProfileName(TEXT("Projectile"));
	Collision->SetBoxExtent(FVector(2.5f, 0.55f, 0.55f));

	Collision->OnComponentHit.AddDynamic(this, &AISWeaponBulletBase::OnBulletHit);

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

	MovementComponent->InitialSpeed = InitialSpeed;		// 초기 속도
	MovementComponent->MaxSpeed = InitialSpeed;			// 최대 속도
	MovementComponent->bShouldBounce = true;	// 반동 여부
	MovementComponent->Bounciness = 0.3f;		// 반동
	InitialLifeSpan = 3.0f;
}

// Called when the game starts or when spawned
void AISWeaponBulletBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (Collision)
	{
		// 캐릭터(Pawn) 밀림/떨림 방지
		Collision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

		// 카메라 튀김/줌인 버그 방지 (카메라 충돌 무시)
		Collision->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

		// TPS 스프링암 전용 충돌 채널이 있다면 이것도 무시
		Collision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);

		if (AActor* MyOwner = GetOwner())
		{
			Collision->IgnoreActorWhenMoving(MyOwner, true);

			// Owner의 RootComponent도 명시적 예외 처리
			if (UPrimitiveComponent* OwnerRoot = Cast<UPrimitiveComponent>(MyOwner->GetRootComponent()))
			{
				Collision->IgnoreComponentWhenMoving(OwnerRoot, true);
			}
		}
	}
	
}

// Called every frame
void AISWeaponBulletBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AISWeaponBulletBase::OnBulletHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// 충돌 시 로직
}

