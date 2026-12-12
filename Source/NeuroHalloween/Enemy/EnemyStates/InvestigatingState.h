// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.h"
#include "InvestigatingState.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API UInvestigatingState : public UEnemyFiniteStateMachineBase
{
	GENERATED_BODY()
	
	virtual void StateMachineEnter() override;
	virtual void StateMachineExit() override;
	
	bool StateMachineExitConditions(EFiniteStatesEnum& NewState);
	void SwitchToPatrolStateTimerComplete();
	


	bool bReturnToPatrolState;
	
	FTimerHandle SwitchToPatrolStateTimerHandle;
};
