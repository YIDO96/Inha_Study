// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ISRifleBullet.generated.h"

UCLASS()
class INHA_STUDY_API AISRifleBullet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AISRifleBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;



private:
#pragma region Components
	UPROPERTY(EditAnywhere)
	TObjectPtr<class UProjectileMovementComponent> MovementComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class UBoxComponent> Collision;

	UPROPERTY(EditAnywhere)
	TObjectPtr<class UStaticMeshComponent> StaticMesh;
#pragma endregion
};
