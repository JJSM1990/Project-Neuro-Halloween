// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.h"
#include "DefaultState.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API UDefaultState : public UEnemyFiniteStateMachineBase
{
	GENERATED_BODY()
	bool StateMachineExitConditions(EFiniteStatesEnum& NewState);
	virtual void StateMachineEnter() override;
	virtual void StateMachineExit() override;
};
