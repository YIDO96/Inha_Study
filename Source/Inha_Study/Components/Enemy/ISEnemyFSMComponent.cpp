// Fill out your copyright notice in the Description page of Project Settings.


#include "ISEnemyFSMComponent.h"
#include "DebugHelper.h"

#include "ISCharacter.h"
#include "ISEnemy.h"
#include "Kismet\GameplayStatics.h"
#include "Components/CapsuleComponent.h"

// Sets default values for this component's properties
UISEnemyFSMComponent::UISEnemyFSMComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
	
}


// Called when the game starts
void UISEnemyFSMComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	auto Actor = UGameplayStatics::GetActorOfClass(GetWorld(), AISCharacter::StaticClass());
	if (Actor)
	{
		TargetCharacter = Cast<AISCharacter>(Actor);
	}
	OwnerEnemy = Cast<AISEnemy>(GetOwner());

	CurrentHealth = MaxHealth;
}


// Called every frame
void UISEnemyFSMComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//FString DisplayName = StaticEnum<EEnemyState>()->GetDisplayNameTextByValue((int64)CurrentState).ToString();
	//PRINT_SCREEN("CurrentState: %s", *DisplayName);
	FString StateString = UEnum::GetValueAsString(CurrentState);
	PRINT_SCREEN("CurrentState: %s", *StateString);


	if (CurrentState == EEnemyState::Move and OwnerEnemy and TargetCharacter)
	{
		OwnerEnemy->SetActorRotation((TargetCharacter->GetActorLocation() - OwnerEnemy->GetActorLocation()).Rotation());
	}

	// ...

	switch (CurrentState)
	{
	case EEnemyState::Idle:
		IdleState();
		break;
	case EEnemyState::Move:
		MoveState();
		break;
	case EEnemyState::Attack:
		AttackState();
		break;
	case EEnemyState::Damage:
		DamageState();
		break;
	case EEnemyState::Die:
		DieState();
		break;
	default:
		break;
	}
}

void UISEnemyFSMComponent::OnDamageProcess()
{
	OwnerEnemy->Destroy();
}

void UISEnemyFSMComponent::IdleState()
{
	CurrentTime += GetWorld()->GetDeltaSeconds();

	float distance = FVector::Distance(TargetCharacter->GetActorLocation(), OwnerEnemy->GetActorLocation());

	if (CurrentTime >= IdleDelayTime and distance <= DetectionRange)
	{
		CurrentState = EEnemyState::Move;
		CurrentTime = 0;
	}

}

void UISEnemyFSMComponent::MoveState()
{
	if (not TargetCharacter or not OwnerEnemy) return;


	FVector destination = TargetCharacter->GetActorLocation();
	FVector dir = destination - OwnerEnemy->GetActorLocation();

	OwnerEnemy->AddMovementInput(dir.GetSafeNormal());

	if (dir.Size() > LeashRange)
	{
		ChangeState(EEnemyState::Idle);
		CurrentTime = 0;
	}

	if (dir.Size() <= AttackRange)
	{
		ChangeState(EEnemyState::Attack);
	}

}

void UISEnemyFSMComponent::AttackState()
{
	CurrentTime += GetWorld()->GetDeltaSeconds();
	if (CurrentTime >= ATtackDelayTime)
	{
		LOG_DEBUG("Attack!");
		CurrentTime = 0;
		ChangeState(EEnemyState::Idle);
	}

	float distance = FVector::Distance(TargetCharacter->GetActorLocation(), OwnerEnemy->GetActorLocation());
	if (distance > AttackRange)
	{
		ChangeState(EEnemyState::Move);
		CurrentTime = 0;
	}
}

void UISEnemyFSMComponent::DamageState()
{
	CurrentTime += GetWorld()->GetDeltaSeconds();
	if (CurrentTime >= DamageDelayTime)
	{
		ChangeState(EEnemyState::Idle);
		CurrentTime = 0;
	}
}

void UISEnemyFSMComponent::DieState()
{
	OnDamageProcess();
}

void UISEnemyFSMComponent::ChangeState(EEnemyState NewState)
{
	CurrentState = NewState;
}

void UISEnemyFSMComponent::ApplyDamage(float InDamageAmount)
{
	if (CurrentState == EEnemyState::Die)
	{
		return;
	}

	CurrentHealth -= InDamageAmount;

	if (CurrentHealth <= 0.f)
	{
		OwnerEnemy->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		ChangeState(EEnemyState::Die);
	}
	else
	{
		ChangeState(EEnemyState::Damage);
	}
}

