// Fill out your copyright notice in the Description page of Project Settings.


#include "InvestigatingState.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "NeuroHalloween/Enemy/EnemyBasePawn.h"
#include "NeuroHalloween/Enemy/EnemyFiniteStatesEnum.h"


void UInvestigatingState::StateMachineEnter()
{
	Super::StateMachineEnter();
	UE_LOG(LogTemp, Log, TEXT("UInvestigatingState::StateMachineEnter"));
	bReturnToPatrolState = false;
	EnemyCharacter -> GetWorld() -> GetTimerManager().SetTimer(SwitchToPatrolStateTimerHandle, this, &UInvestigatingState::SwitchToPatrolStateTimerComplete, EnemyCharacter->TimeInvestigating);
}

void UInvestigatingState::StateMachineExit()
{
	Super::StateMachineExit();
	UE_LOG(LogTemp, Log, TEXT("UInvestigatingState::StateMachineExit"));
}

bool UInvestigatingState::StateMachineExitConditions(EFiniteStatesEnum& NewState)
{
	bool PlayerSpotted = Blackboard->GetValueAsBool("PlayerSpotted");
	if (PlayerSpotted == true)
	{
		NewState = EFiniteStatesEnum::Pursuing;
		return true;
	}
	if (bReturnToPatrolState)
	{
		NewState = EFiniteStatesEnum::Patrol;
		return true;
	}
	return false;
}

void UInvestigatingState::SwitchToPatrolStateTimerComplete()
{
	bReturnToPatrolState = true;
}
