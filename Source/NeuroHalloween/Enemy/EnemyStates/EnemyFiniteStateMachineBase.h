// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.generated.h"


class AEnemyBasePawn;
class UBlackboardComponent;
class AEnemyAIBaseController;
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
	
	virtual void StateMachineControllerCapture(AEnemyAIBaseController* Controller);
	
	UPROPERTY()
	AEnemyAIBaseController* AIController;
	
	UPROPERTY()
	UBlackboardComponent* Blackboard;
	
	UPROPERTY()
	AEnemyBasePawn* EnemyCharacter;
	
};
