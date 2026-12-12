// Fill out your copyright notice in the Description page of Project Settings.


#include "DefaultState.h"
#include "NeuroHalloween/Enemy/EnemyFiniteStatesEnum.h"
#include "BehaviorTree/BlackboardComponent.h"

bool UDefaultState::StateMachineExitConditions(EFiniteStatesEnum& NewState)
{
	NewState = EFiniteStatesEnum::Patrol;
	return true;
}

void UDefaultState::StateMachineEnter()
{
	UE_LOG(LogTemp, Log, TEXT("UDefaultState::StateMachineEnter"));
}

void UDefaultState::StateMachineExit()
{
	UE_LOG(LogTemp, Log, TEXT("UDefaultState::StateMachineExit"));
}