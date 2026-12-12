// Fill out your copyright notice in the Description page of Project Settings.


#include "PatrolState.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "NeuroHalloween/Enemy/EnemyFiniteStatesEnum.h"

bool UPatrolState::StateMachineExitConditions(EFiniteStatesEnum& NewState)
{
	bool PlayerSpotted = Blackboard->GetValueAsBool("PlayerSpotted");
	if (PlayerSpotted == true)
	{
		NewState = EFiniteStatesEnum::Pursuing;
		return true;
	}
	return false;
}

void UPatrolState::StateMachineEnter()
{
	Super::StateMachineEnter();
	UE_LOG(LogTemp, Log, TEXT("PatrolState::StateMachineEnter"));
}

void UPatrolState::StateMachineExit()
{
	Super::StateMachineExit();
	UE_LOG(LogTemp, Log, TEXT("PatrolState::StateMachineExit"));
}
