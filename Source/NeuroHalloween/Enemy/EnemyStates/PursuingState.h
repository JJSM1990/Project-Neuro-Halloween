// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStateMachineBase.h"
#include "PursuingState.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API UPursuingState : public UEnemyFiniteStateMachineBase
{
	GENERATED_BODY()
	bool StateMachineExitConditions(EFiniteStatesEnum& NewState);
	
	virtual void StateMachineEnter() override;
	
	virtual void StateMachineExit() override;
	
	virtual void StateMachineTick(float deltaTime) override;
	
	virtual void StateMachineControllerCapture(AEnemyAIBaseController* Controller) override;
	void PlayerLostTimerComplete();

	float PlayerLostCountdown;
	
	bool SwitchToInvestigate;
	bool PlayerLost;
	
	FTimerHandle PlayerLostTimerHandle;
};
