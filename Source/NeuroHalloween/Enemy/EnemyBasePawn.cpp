// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBasePawn.h"

#include "EnemyFiniteStatesEnum.h"
#include "Kismet/KismetMathLibrary.h"
#include "NeuroHalloween/GameModes/NeuroHalloweenGameState.h"
#include "NeuroHalloween/Player/CustomPlayerController.h"
#include "NeuroHalloween/Player/PlayerCharacter.h"

// Sets default values
AEnemyBasePawn::AEnemyBasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SpriteRoot = CreateDefaultSubobject<USceneComponent>("SpriteRoot");
	SpriteRoot->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AEnemyBasePawn::BeginPlay()
{
	Super::BeginPlay();
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(GetWorld()->GetGameState());
}

// Called every frame
void AEnemyBasePawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	SpriteRoot->SetWorldRotation(FRotator(0.0f, 90, 0.f));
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
		break;
	case EFiniteStatesEnum::Investigating:
		break;
	case EFiniteStatesEnum::Patrol:
		break;
	case EFiniteStatesEnum::Pursuing:
		break;
	}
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
		break;
	}
}

void AEnemyBasePawn::ChangeState(EFiniteStatesEnum NewState)
{
	ExitCurrentEnemyState(CurrentEnemyState);
	SetCurrentState(NewState);
}

UBehaviorTree* AEnemyBasePawn::RetrieveStateBehaviorTree(EFiniteStatesEnum CurrentState)
{
	UBehaviorTree* BehaviorTree = BehaviorMap[CurrentState];
	return BehaviorTree;
}
#pragma endregion 
