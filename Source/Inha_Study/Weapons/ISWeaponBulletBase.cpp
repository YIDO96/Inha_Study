// Fill out your copyright notice in the Description page of Project Settings.


#include "ISWeaponBulletBase.h"

#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AISWeaponBulletBase::AISWeaponBulletBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	SetRootComponent(Collision);
	Collision->SetCollisionProfileName(TEXT("Bullet"));
	Collision->SetBoxExtent(FVector(2.5f, 0.55f, 0.55f));

	Collision->OnComponentHit.AddDynamic(this, &AISWeaponBulletBase::OnBulletHit);
	Collision->OnComponentBeginOverlap.AddDynamic(this, &AISWeaponBulletBase::OnBulletBeginOverlap);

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

	MovementComponent->InitialSpeed = InitialSpeed;		// �ʱ� �ӵ�
	MovementComponent->MaxSpeed = InitialSpeed;			// �ִ� �ӵ�
	MovementComponent->bShouldBounce = true;	// �ݵ� ����
	MovementComponent->Bounciness = 0.3f;		// �ݵ�
	InitialLifeSpan = 3.0f;
}

// Called when the game starts or when spawned
void AISWeaponBulletBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (Collision)
	{
		// Pawn/Camera/Visibility 응답은 "Bullet" 콜리전 프로필에서 이미 정의되어 있어 별도 오버라이드 제거

		if (AActor* MyOwner = GetOwner())
		{
			Collision->IgnoreActorWhenMoving(MyOwner, true);

			// Owner�� RootComponent�� ������ ���� ó��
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
	// 벽 등 월드 지오메트리에 막힌 경우 (Bullet 프로필상 WorldStatic/WorldDynamic = Block)
	if (bHasHit)
	{
		return;
	}
	bHasHit = true;

	Destroy();
}

void AISWeaponBulletBase::OnBulletBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Player/Enemy는 Bullet 프로필상 Overlap으로 설정되어 있어 여기서 피격 판정
	if (bHasHit)
	{
		return;
	}

	if (!IsValid(OtherActor) || OtherActor == this || OtherActor == GetOwner())
	{
		return;
	}

	bHasHit = true;

	UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, nullptr);

	Destroy();
}

