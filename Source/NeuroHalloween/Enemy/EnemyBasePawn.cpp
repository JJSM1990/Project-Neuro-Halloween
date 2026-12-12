// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBasePawn.h"

#include "EnemyAIBaseController.h"
#include "EnemyFiniteStatesEnum.h"
#include "Components/SphereComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "NeuroHalloween/Objects/BaseInteractableObject.h"
#include "NeuroHalloween/Objects/IInteractableObject.h"
#include "NeuroHalloween/Player/PlayerCharacter.h"

// Sets default values
AEnemyBasePawn::AEnemyBasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SpriteRoot = CreateDefaultSubobject<USceneComponent>("SpriteRoot");
	SpriteRoot->SetupAttachment(RootComponent);
	
	PlayerDetectionSphere = CreateDefaultSubobject<USphereComponent>("PlayerDetectionSphere");
	PlayerDetectionSphere -> SetupAttachment(RootComponent);
	PlayerDetectionSphere -> SetCollisionProfileName("OverlapOnlyPawn");
	
	SearchLight = CreateDefaultSubobject<USpotLightComponent>("SearchLight");
	SearchLight -> SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void AEnemyBasePawn::BeginPlay()
{
	Super::BeginPlay();

	if (AIController == nullptr)
	{
		AIController = Cast<AEnemyAIBaseController>(GetController());
	}
	PlayerDetectionSphere -> OnComponentBeginOverlap.AddDynamic(this, &AEnemyBasePawn::ActorOverlapBegin);
	PlayerDetectionSphere -> OnComponentEndOverlap.AddDynamic(this, &AEnemyBasePawn::ActorOverlapEnd);
}


// Called every frame
void AEnemyBasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	SpriteRoot->SetWorldRotation(FRotator(0.0f, 90, 0.f));
	if (bPlayerInRange)
	{
		CheckPlayerDetection();
	} else
	{
		SetPlayerSpotted(false);
	}
	FSMTick(CurrentEnemyState);
}

void AEnemyBasePawn::FSMTick(EFiniteStatesEnum FiniteStatesEnum)
{
	switch (FiniteStatesEnum)
	{
	case EFiniteStatesEnum::Pursuing:
		SearchLightTarget = PlayerCharacter -> GetActorLocation();
		RotateSearchLight(SearchLightTarget);
		break;
	case EFiniteStatesEnum::Investigating:
		SearchLightTarget = AIController -> GetBBTargetLocation();
		RotateSearchLight(SearchLightTarget);
		break;
	}
}

void AEnemyBasePawn::RotateSearchLight(const FVector& Target) const
{
	FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), Target);
	SearchLight -> SetWorldRotation(TargetRotation);
}

// Called to bind functionality to input
void AEnemyBasePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

#pragma region State Functionality

void AEnemyBasePawn::SetCurrentState(EFiniteStatesEnum newState)
{
	CurrentEnemyState = newState;
	//Cambios para la entrada del nuevo estado
	switch (CurrentEnemyState)
	{
	case EFiniteStatesEnum::Default:
		GetCharacterMovement()->MaxWalkSpeed = DefaultMovementSpeed;
		break;
	case EFiniteStatesEnum::Investigating:
		GetCharacterMovement()->MaxWalkSpeed = InvestigatingMovementSpeed;
		break;
	case EFiniteStatesEnum::Patrol:
		GetCharacterMovement()->MaxWalkSpeed = PatrolMovementSpeed;
		SearchLight->SetRelativeRotation(FRotator::ZeroRotator);
		break;
	case EFiniteStatesEnum::Pursuing:
		GetCharacterMovement()->MaxWalkSpeed = PursuingMovementSpeed;
		break;
	}
	ChangeSearchLightColor(newState);
}

void AEnemyBasePawn::ExitCurrentEnemyState(EFiniteStatesEnum currentState)
{
	switch (CurrentEnemyState)
	//Cambios para la salida del estado actual
	{
	case EFiniteStatesEnum::Default:
		break;
	case EFiniteStatesEnum::Investigating:
		break;
	case EFiniteStatesEnum::Patrol:
		break;
	case EFiniteStatesEnum::Pursuing:
		AIController	->	SetLastKnownLocation(PlayerCharacter->GetActorLocation());
		break;
	}
}

void AEnemyBasePawn::SetDefaultState()
{
	SetCurrentState(EFiniteStatesEnum::Default);
}

void AEnemyBasePawn::ChangeState(EFiniteStatesEnum NewState)
{
	ExitCurrentEnemyState(CurrentEnemyState);
	SetCurrentState(NewState);
}

void AEnemyBasePawn::ActorOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (Cast<APlayerCharacter>(OtherActor))
	{
		if (PlayerCharacter == nullptr)
		{
			if (APlayerCharacter* CharacterPlayer = Cast<APlayerCharacter>(OtherActor))
			{
				PlayerCharacter = CharacterPlayer;
				bPlayerInRange = true;
				AIController->SetPlayerInBlackboard(PlayerCharacter);
			} 
		} else
		{
			if (PlayerCharacter == OtherActor)
			{
				bPlayerInRange = true;
			}
		}
	}
	if (OtherActor->Implements<UIInteractableObject>())
	{
		ABaseInteractableObject* InteractableObject = Cast<ABaseInteractableObject>(OtherActor);
		InteractableObject -> FInteractDelegate.BindUObject(this, &AEnemyBasePawn::PlayerInteractedInsideDetectionSphere);
	}
}

void AEnemyBasePawn::ActorOverlapEnd(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex)
{
	if (PlayerCharacter == OtherActor)
	{

		bPlayerInRange = false;
	} 
}

void AEnemyBasePawn::CheckPlayerDetection()
{

	if (PlayerCharacter == nullptr)
	{
		return;
	}
	FHitResult HitResult;
	FVector StartPoint = GetActorLocation();
	FVector EndPoint = PlayerCharacter->GetActorLocation();
	FVector LineToPlayer = EndPoint-StartPoint;
	LineToPlayer.Normalize();
	if (FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct(LineToPlayer, SearchLight->GetForwardVector())))>VisionConeAngle)
	{
		return;
	}
	FCollisionQueryParams CollisionParams = FCollisionQueryParams::DefaultQueryParam;
	CollisionParams.AddIgnoredActor(this);
	GetWorld()->LineTraceSingleByChannel(HitResult, StartPoint, EndPoint, ECC_Visibility, CollisionParams);
	if (Cast<APlayerCharacter>(HitResult.GetActor()))
	{
		SetPlayerSpotted(true);
		DrawDebugLine(GetWorld(), StartPoint, EndPoint, FColor::Green);
	} 
	else
	{
		SetPlayerSpotted(false);
		DrawDebugLine(GetWorld(), StartPoint, HitResult.ImpactPoint, FColor::Red);
	}

}

bool AEnemyBasePawn::GetPlayerSpotted() const
{
	return bPlayerSpotted;
}

void AEnemyBasePawn::PlayerInteractedInsideDetectionSphere(float fValue)
{
	SetPlayerSpotted(true);
}
void AEnemyBasePawn::SetPlayerSpotted(bool bSpottedPlayer)
{
	if (bSpottedPlayer != bPlayerSpotted)
	{
		bPlayerSpotted = bSpottedPlayer;
		AIController->SetPlayerSpottedBBValue(bPlayerSpotted);
	}
}


FLinearColor AEnemyBasePawn::InterpColors(FLinearColor BaseColor, FLinearColor TargetColor, float Alpha)
{
	
	uint8 ResultColorRed = BaseColor.R + Alpha*(TargetColor.R - BaseColor.R);
	uint8 ResultColorGreen = BaseColor.G + Alpha*(TargetColor.G - BaseColor.G);
	uint8 ResultColorBlue = BaseColor.B + Alpha*(TargetColor.B - BaseColor.B);
	FLinearColor ResultColor = FLinearColor(ResultColorRed, ResultColorGreen, ResultColorBlue);
	return ResultColor;
}

void AEnemyBasePawn::ChangeSearchLightColor_Implementation(EFiniteStatesEnum NewState)
{
}

UBehaviorTree* AEnemyBasePawn::RetrieveStateBehaviorTree(EFiniteStatesEnum CurrentState)
{
	UBehaviorTree* BehaviorTree = BehaviorMap[CurrentState];
	return BehaviorTree;
}
#pragma endregion 
