// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISWeaponBulletBase.generated.h"

UCLASS()
class INHA_STUDY_API AISWeaponBulletBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AISWeaponBulletBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;



#pragma region Components
private:
	UPROPERTY(EditAnywhere)
	TObjectPtr<class UProjectileMovementComponent> MovementComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class UBoxComponent> Collision;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class UStaticMeshComponent> StaticMesh;
#pragma endregion

#pragma region Stats
private:
	UPROPERTY(EditAnywhere, Category = "Bullet")
	float Damage = 10.f;

	UPROPERTY(EditAnywhere, Category = "Bullet")
	float InitialSpeed = 5000.f;

	// Hit/Overlap이 같은 프레임에 겹쳐 들어오는 경우를 대비한 중복 처리 방지 플래그
	bool bHasHit = false;

#pragma endregion

#pragma region Event

public:
	UFUNCTION()
	void OnBulletHit(UPrimitiveComponent* HitComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnBulletBeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

#pragma endregion
};
