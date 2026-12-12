// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.h"
#include "PatrolState.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API UPatrolState : public UEnemyFiniteStateMachineBase
{
	GENERATED_BODY()
	bool StateMachineExitConditions(EFiniteStatesEnum& NewState);
	
	virtual void StateMachineEnter();
	
	virtual void StateMachineExit();
};
