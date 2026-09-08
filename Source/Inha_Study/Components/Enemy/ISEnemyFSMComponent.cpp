// Fill out your copyright notice in the Description page of Project Settings.


#include "ISEnemyFSMComponent.h"
#include "DebugHelper.h"

#include "ISCharacter.h"
#include "ISEnemy.h"
#include "ISEnemyAnimInstance.h"
#include "AIController.h"
#include "Navigation\PathFollowingComponent.h"
#include "GameFramework\CharacterMovementComponent.h"

#include "NavigationSystem.h"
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
	if (OwnerEnemy)
	{
		EnemyAnimInstance = Cast<UISEnemyAnimInstance>(OwnerEnemy->GetMesh()->GetAnimInstance());
		AIController = Cast<AAIController>(OwnerEnemy->GetController());

		//OwnerEnemy->bUseControllerRotationYaw = false;
		//
		//UCharacterMovementComponent* MovementComp = OwnerEnemy->GetCharacterMovement();
		//
		//if (MovementComp)
		//{
		//	MovementComp->bOrientRotationToMovement = true;
		//	MovementComp->bUseControllerDesiredRotation = false;
		//	MovementComp->RotationRate = FRotator(0.f, 360.f, 0.f);
		//}

	}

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


	//if (CurrentState == EEnemyState::Move and OwnerEnemy and TargetCharacter)
	//{
	//	OwnerEnemy->SetActorRotation((TargetCharacter->GetActorLocation() - OwnerEnemy->GetActorLocation()).Rotation());
	//}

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

	if (CurrentTime >= IdleDelayTime)
	{
		//if (distance <= DetectionRange)
		{
			ChangeState(EEnemyState::Move);
			CurrentTime = 0;
		}

		

		GetRandomPositionInNavMesh(OwnerEnemy->GetActorLocation(), 500, RandomPos);
	}

}

void UISEnemyFSMComponent::MoveState()
{
	if (!TargetCharacter || !OwnerEnemy || !AIController) return;

	FVector destination = TargetCharacter->GetActorLocation();
	FVector dir = destination - OwnerEnemy->GetActorLocation();

	// 1. 단순하고 확실하게 플레이어 위치로 이동 명령 (CharacterMovement가 자동으로 회전 처리)
	AIController->MoveToLocation(destination, 50.0f);

	// 2. 거리 측정 (Z축 높이 차이 제외)
	dir.Z = 0.0f;
	float distance = dir.Size();

	// 3. 적 정면 각도 계산
	dir.Normalize();
	float dot = FMath::Clamp(FVector::DotProduct(OwnerEnemy->GetActorForwardVector(), dir), -1.0f, 1.0f);
	float degree = FMath::RadiansToDegrees(FMath::Acos(dot));

	// 4. 사거리 안 + 정면 60도 이내일 때만 Attack 상태로 전환
	if (distance <= AttackRange && degree <= 60.0f)
	{
		AIController->StopMovement();
		ChangeState(EEnemyState::Attack);

		CurrentTime = AttackDelayTime; // 진입 후 즉시 공격 가능하도록 설정
	}

	//if (not TargetCharacter or not OwnerEnemy) return;

	//FVector destination = TargetCharacter->GetActorLocation();
	//FVector dir = destination - OwnerEnemy->GetActorLocation();

	////AIController->MoveToLocation(destination);

	////OwnerEnemy->AddMovementInput(dir.GetSafeNormal());

	//auto ns = UNavigationSystemV1::GetNavigationSystem(GetWorld());

	//if (ns)
	//{
	//	FPathFindingQuery query;
	//	FAIMoveRequest req;

	//	req.SetAcceptanceRadius(50.f);
	//	req.SetGoalLocation(destination);

	//	AIController->BuildPathfindingQuery(req, query);

	//	FPathFindingResult r = ns->FindPathSync(query);

	//	if (r.Result == ENavigationQueryResult::Success)
	//	{
	//		AIController->MoveToLocation(destination);
	//	}
	//	else
	//	{
	//		auto result = AIController->MoveToLocation(RandomPos);
	//		if (result == EPathFollowingRequestResult::AlreadyAtGoal)
	//		{
	//			GetRandomPositionInNavMesh(OwnerEnemy->GetActorLocation(), 500, RandomPos);
	//		}
	//	}
	//}


	//if (dir.Size() <= AttackRange)
	//{
	//	AIController->StopMovement();

	//	ChangeState(EEnemyState::Attack);

	//	//EnemyAnimInstance->bAttackPlay = true;

	//	CurrentTime = AttackDelayTime;

	//}

}

void UISEnemyFSMComponent::AttackState()
{
	CurrentTime += GetWorld()->GetDeltaSeconds();

	float distance = FVector::Distance(TargetCharacter->GetActorLocation(), OwnerEnemy->GetActorLocation());
	FVector dir = TargetCharacter->GetActorLocation() - OwnerEnemy->GetActorLocation();
	dir.Z = 0.f;
	dir.Normalize();

	float dot = FVector::DotProduct(dir, OwnerEnemy->GetActorForwardVector());
	float degree = FMath::RadiansToDegrees(FMath::Acos(dot));
	PRINT_SCREEN_KEY(2, "degree : %.2f", degree);

	
	
	if (EnemyAnimInstance && !EnemyAnimInstance->bAttackPlay)
	{
		if (distance <= AttackRange && degree <= 60.0f)
		{
			if (CurrentTime >= AttackDelayTime)
			{
				LOG_DEBUG("Attack!");
				CurrentTime = 0.0f;
				EnemyAnimInstance->bAttackPlay = true;
			}
			else
			{
				OwnerEnemy->SetActorRotation(FMath::RInterpTo(
					OwnerEnemy->GetActorRotation(),
					dir.Rotation(),
					GetWorld()->GetDeltaSeconds(),
					10.0f
				));
			}
		}
		else
		{
			ChangeState(EEnemyState::Move);
			CurrentTime = 0.0f;
		}
	}

	bool attackPlay = EnemyAnimInstance->bAttackPlay;
	PRINT_SCREEN_KEY(3, "bAttackPlay : %d", attackPlay);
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
	//OnDamageProcess();
}

void UISEnemyFSMComponent::ChangeState(EEnemyState NewState)
{
	CurrentState = NewState;
	EnemyAnimInstance->AnimState = CurrentState;
}

void UISEnemyFSMComponent::ApplyDamage(float InDamageAmount)
{
	if (CurrentState == EEnemyState::Die)
	{
		if (EnemyAnimInstance->bDieDone == false)
		{
			return;
		}
	}

	CurrentHealth -= InDamageAmount;

	if (CurrentHealth <= 0.f)
	{
		OwnerEnemy->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		EnemyAnimInstance->PlayDamageAnim(TEXT("Die"));
		ChangeState(EEnemyState::Die);
	}
	else
	{
		ChangeState(EEnemyState::Damage);

		CurrentTime = 0;

		int32 index = FMath::RandRange(0, 1);
		FString sectionName = FString::Printf(TEXT("Damage%d"), index);
		
		EnemyAnimInstance->PlayDamageAnim(FName(*sectionName));
	}

	AIController->StopMovement();
}

bool UISEnemyFSMComponent::GetRandomPositionInNavMesh(FVector centerLocation, float radius, FVector& dest)
{
	auto ns = UNavigationSystemV1::GetNavigationSystem(GetWorld());

	if (ns)
	{
		FNavLocation loc;
		bool result = ns->GetRandomReachablePointInRadius(centerLocation, radius, loc);
		dest = loc.Location;
		return result;
	}
	

	return false;
}

