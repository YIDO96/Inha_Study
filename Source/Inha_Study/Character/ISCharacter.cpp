// Fill out your copyright notice in the Description page of Project Settings.


#include "ISCharacter.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "ISInputComponent.h"
#include "DataAsset_InputConfig.h"
#include "ISGameplayTags.h"


// Sets default values
AISCharacter::AISCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 200.f;
	CameraBoom->SocketOffset = FVector(0.f, 55.f, 65.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true; // 입력한 이동 방향으로 캐릭터의 몸이 자동으로 회전
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f); // 캐릭터가 회전할 때의 속도 (Yaw 기준 초당 500도)
	GetCharacterMovement()->MaxWalkSpeed = 400.f; // 최대 이동 속도 설정
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	ConstructorHelpers::FObjectFinder<USkeletalMesh> TempMesh(TEXT("/Script/Engine.SkeletalMesh'/Game/QuantumCharacter/Mesh/SKM_QuantumCharacter_NoHead.SKM_QuantumCharacter_NoHead'"));
	if (TempMesh.Succeeded())
	{
		GetMesh()->SetSkeletalMesh(TempMesh.Object);
		GetMesh()->SetRelativeLocationAndRotation(FVector(0, 0, -90), FRotator(0, -90, 0));
	}
}

// Called when the game starts or when spawned
void AISCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AISCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector Direction = FollowCamera->GetComponentLocation() - GetActorLocation();
	
	float Len = Direction.Size();
	
	if (Len < CamDist)
	{
		GetMesh()->SetVisibility(false);
	}
	else
	{
		GetMesh()->SetVisibility(true);
	}
}

// Called to bind functionality to input
void AISCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	checkf(InputConfigDataAsset, TEXT("Forgot to assign a valid data asset as input config"));

	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->ISMappingContext, 0);

	UISInputComponent* ISInputComponent = CastChecked<UISInputComponent>(PlayerInputComponent);

	ISInputComponent->BindNativeInputAction(InputConfigDataAsset, ISGameplayTag::InputTag_Move, ETriggerEvent::Triggered, this, &AISCharacter::Input_Move);
	ISInputComponent->BindNativeInputAction(InputConfigDataAsset, ISGameplayTag::InputTag_Look, ETriggerEvent::Triggered, this, &AISCharacter::Input_Look);
	ISInputComponent->BindNativeInputAction(InputConfigDataAsset, ISGameplayTag::InputTag_Jump, ETriggerEvent::Started, this, &ACharacter::Jump);
}

void AISCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

	const FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);

		AddMovementInput(ForwardDirection, MovementVector.Y);
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AISCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		AddControllerPitchInput(Value.Y);
	}
}

