// Fill out your copyright notice in the Description page of Project Settings.


#include "NeuroHalloween/Enemy/EnemyStates/EnemyFiniteStateMachineBase.h"

#include "NeuroHalloween/Enemy/EnemyAIBaseController.h"
#include "NeuroHalloween/Enemy/EnemyBasePawn.h"

void UEnemyFiniteStateMachineBase::StateMachineEnter()
{
	
}

void UEnemyFiniteStateMachineBase::StateMachineExit()
{
	
}

bool UEnemyFiniteStateMachineBase::StateMachineExitConditions(EFiniteStatesEnum& NewState)
{
	return false;
}

void UEnemyFiniteStateMachineBase::StateMachineControllerCapture(AEnemyAIBaseController* Controller)
{
	AIController = Controller;
	Blackboard = AIController -> GetBlackboardComponent();
	EnemyCharacter = Cast<AEnemyBasePawn>(AIController -> GetCharacter());
}

void UEnemyFiniteStateMachineBase::StateMachineTick(float deltaTime)
{
	
}
