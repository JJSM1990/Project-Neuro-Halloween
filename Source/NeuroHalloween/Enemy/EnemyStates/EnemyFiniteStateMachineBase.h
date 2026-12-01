// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.generated.h"


/**
 * 
 */
enum class EFiniteStatesEnum : uint8;
UCLASS()
class NEUROHALLOWEEN_API UEnemyFiniteStateMachineBase : public UObject
{
	GENERATED_BODY()
	
public:
	
	virtual void StateMachineEnter();
	
	virtual void StateMachineExit();
	
	virtual void StateMachineTick(float deltaTime);
	
	virtual bool StateMachineExitConditions(EFiniteStatesEnum &NewState);
	
};
