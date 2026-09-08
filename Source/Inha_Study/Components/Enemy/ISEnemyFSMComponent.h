// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ISEnemyFSMComponent.generated.h"


UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	Idle			UMETA(DisplayName = "Idle"),
	Move,
	Attack,
	Damage,
	Die				UMETA(DisplayName = "Die"),
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class INHA_STUDY_API UISEnemyFSMComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UISEnemyFSMComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void OnDamageProcess();

public:
	void IdleState();
	void MoveState();
	void AttackState();
	void DamageState();
	void DieState();

	void ChangeState(EEnemyState NewState);

	void ApplyDamage(float InDamageAmount);

	bool GetRandomPositionInNavMesh(FVector centerLocation, float radius, FVector& dest);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = FSM, meta = (AllowPrivateAccess = "true"))
	EEnemyState CurrentState = EEnemyState::Idle;


	UPROPERTY()
	class AISEnemy* OwnerEnemy;
	UPROPERTY(VisibleAnywhere, Category = FSM)
	class AISCharacter* TargetCharacter;

	UPROPERTY()
	TObjectPtr<class UISEnemyAnimInstance> EnemyAnimInstance;

	UPROPERTY()
	TObjectPtr<class AAIController> AIController;

	FVector RandomPos;

	UPROPERTY(EditAnywhere, Category = FSM)
	float MaxHealth = 100.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = FSM, meta = (AllowPrivateAccess = "true"))
	float CurrentHealth = 100.f;


	UPROPERTY(EditDefaultsOnly, Category = FSM)
	float IdleDelayTime = 2;
	float CurrentTime = 0;

	UPROPERTY(EditAnywhere, Category = FSM)
	float DetectionRange = 500.f;

	// 추적을 포기하고 Idle로 돌아가는 거리. 깜빡임 방지를 위해 DetectionRange보다 크게 설정
	UPROPERTY(EditAnywhere, Category = FSM)
	float LeashRange = 800.f;

	UPROPERTY(EditAnywhere, Category = FSM)
	float AttackRange = 150.f;

	UPROPERTY(EditAnywhere, Category = FSM)
	float AttackDelayTime = 2.f;

	UPROPERTY(EditAnywhere, Category = FSM)
	float DamageDelayTime = 2.f;

	UPROPERTY(EditAnywhere, Category = FSM)
	float WanderDelayTime = 2.f;
};
