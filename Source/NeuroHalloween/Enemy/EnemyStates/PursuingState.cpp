// Fill out your copyright notice in the Description page of Project Settings.


#include "PursuingState.h"

#include "BehaviorTree/BlackboardComponent.h"
#include "NeuroHalloween/Enemy/EnemyAIBaseController.h"
#include "NeuroHalloween/Enemy/EnemyBasePawn.h"
#include "NeuroHalloween/Enemy/EnemyFiniteStatesEnum.h"

bool UPursuingState::StateMachineExitConditions(EFiniteStatesEnum& NewState)
{
	if (SwitchToInvestigate)
	{
		NewState = EFiniteStatesEnum::Investigating;
		return true;
	}
	return false;
}

void UPursuingState::StateMachineEnter()
{
	Super::StateMachineEnter();
	UE_LOG(LogTemp, Warning, TEXT("UPursuingState::StateMachineEnter"));
	SwitchToInvestigate = false;
}

void UPursuingState::StateMachineExit()
{
	Super::StateMachineExit();
	UE_LOG(LogTemp, Warning, TEXT("UPursuingState::StateMachineExit"));
	AIController -> GetWorld()->GetTimerManager().ClearTimer(PlayerLostTimerHandle);
}

void UPursuingState::StateMachineTick(float deltaTime)
{
	Super::StateMachineTick(deltaTime);
	bool PlayerSpotted = Blackboard->GetValueAsBool("PlayerSpotted");
	if (PlayerLost && PlayerSpotted)
	{
		UE_LOG(LogTemp, Warning, TEXT("StartingTimer"));
		PlayerLost = false;
		AIController -> GetWorld()->GetTimerManager().ClearTimer(PlayerLostTimerHandle);
	}
	if (!PlayerSpotted && !PlayerLost)
	{
		PlayerLost = true;
		UE_LOG(LogTemp, Warning, TEXT("EndingTimer"));
		AIController -> GetWorld() -> GetTimerManager().SetTimer(PlayerLostTimerHandle, this, 
			&UPursuingState::PlayerLostTimerComplete, PlayerLostCountdown, false);
	}
}

void UPursuingState::StateMachineControllerCapture(AEnemyAIBaseController* Controller)
{
	Super::StateMachineControllerCapture(Controller);
	PlayerLostCountdown = EnemyCharacter -> PlayerLostCountdownToInvestigate;
}

void UPursuingState::PlayerLostTimerComplete()
{
	UE_LOG(LogTemp, Warning, TEXT("TimerComplete"));
	SwitchToInvestigate = true;
}



