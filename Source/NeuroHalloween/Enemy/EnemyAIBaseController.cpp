// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIBaseController.h"

#include "EnemyBasePawn.h"
#include "EnemyFiniteStatesEnum.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnemyStates/DefaultState.h"
#include "EnemyStates/InvestigatingState.h"
#include "EnemyStates/PatrolState.h"
#include "EnemyStates/PursuingState.h"
#include "NeuroHalloween/Enemy/EnemyStates/EnemyFiniteStateMachineBase.h"

AEnemyAIBaseController::AEnemyAIBaseController() 
{

	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>("Blackboard");
	check(BlackboardComponent);
	
	BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>("BehaviorTreeComponent");
	check(BehaviorTreeComponent);
}

void AEnemyAIBaseController::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("AI Controller BeginPlay"))
	if (EnemyStateMap.Num() == 0)
	{
		CreateStateMachineComponents();
	}
}

void AEnemyAIBaseController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UE_LOG(LogTemp, Warning, TEXT("AI Controller OnPosses"))
	PrimaryActorTick.bCanEverTick = true;
	if (EnemyStateMap.Num() == 0)
	{
		CreateStateMachineComponents();
	}
	EnemyPawn = Cast<AEnemyBasePawn>(InPawn);
	StartDefaultState();
}

void AEnemyAIBaseController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FSMTick(DeltaTime);
}

UEnemyFiniteStateMachineBase* AEnemyAIBaseController::RetrieveFSMObject(EFiniteStatesEnum currentStateEnum)
{
	UEnemyFiniteStateMachineBase* EnemyState = EnemyStateMap[currentStateEnum];
	return EnemyState;
}

void AEnemyAIBaseController::FSMTick(float DeltaTime)
{
	RetrieveFSMObject(CurrentState)->StateMachineTick(DeltaTime);
	EFiniteStatesEnum NextState;
	if (CheckFSMExitConditions(CurrentState, NextState))
	{
		ChangeFSM(CurrentState, NextState);
	}
}

bool AEnemyAIBaseController::CheckFSMExitConditions(EFiniteStatesEnum currentState, EFiniteStatesEnum& nextState)
{
	bool bChangeState = RetrieveFSMObject(currentState)->StateMachineExitConditions(nextState);
	return bChangeState;
}

void AEnemyAIBaseController::ChangeFSM(EFiniteStatesEnum currentState, EFiniteStatesEnum nextState)
{
	UE_LOG(LogTemp, Warning, TEXT("AI Controller ChangingFSM"))
	RetrieveFSMObject(currentState)->StateMachineExit();
	CurrentState = nextState;
	RetrieveFSMObject(nextState)->StateMachineEnter();
	EnemyPawn -> ChangeState(nextState);
	ChangeBehaviorTree(nextState);
}

void AEnemyAIBaseController::StartDefaultState()
{
	UE_LOG(LogTemp, Warning, TEXT("AI Controller StartingDefaultFSM"))
	RetrieveFSMObject(EFiniteStatesEnum::Default)->StateMachineEnter();
	EnemyPawn -> SetDefaultState();
	ChangeBehaviorTree(EFiniteStatesEnum::Default);
}

void AEnemyAIBaseController::ChangeBehaviorTree(EFiniteStatesEnum newState)
{
	if (EnemyPawn == nullptr)
	{
		return;
	}
	if (BehaviorTreeComponent->IsRunning())
	{
		BehaviorTreeComponent->StopTree();
	}
	UBehaviorTree* NewBehaviorTree = EnemyPawn->RetrieveStateBehaviorTree(newState);
	if (NewBehaviorTree != nullptr)
	{
		RunBehaviorTree(NewBehaviorTree);
	}
}

void AEnemyAIBaseController::CreateStateMachineComponents()
{
	UE_LOG(LogTemp, Log, TEXT("AI Controller CreatingStateMachineComponents"))
	EnemyStateMap.Add(EFiniteStatesEnum::Default, NewObject<UDefaultState>());
	EnemyStateMap.Add(EFiniteStatesEnum::Patrol, NewObject<UPatrolState>());
	EnemyStateMap.Add(EFiniteStatesEnum::Investigating, NewObject<UInvestigatingState>());
	EnemyStateMap.Add(EFiniteStatesEnum::Pursuing, NewObject<UPursuingState>());
	
	for (auto Elem: EnemyStateMap)
	{
		Elem.Value -> StateMachineControllerCapture(this);
	}
}

void AEnemyAIBaseController::SetPlayerSpottedBBValue(bool bPlayerSpotted)
{
	BlackboardComponent -> SetValueAsBool("PlayerSpotted", bPlayerSpotted);
}

void AEnemyAIBaseController::SetLastKnownLocation(FVector LastKnowLocation)
{
	BlackboardComponent -> SetValueAsVector("PlayerLastKnownLocation", LastKnowLocation);
}

void AEnemyAIBaseController::SetPlayerInBlackboard(AActor* Player)
{
	BlackboardComponent -> SetValueAsObject("Player", Player);
}

FVector AEnemyAIBaseController::GetBBTargetLocation() const
{
	FVector TargetLocation = BlackboardComponent -> GetValueAsVector("TargetLocation");
	return TargetLocation;
}

UBlackboardComponent* AEnemyAIBaseController::GetBlackboardComponent() const
{
	return BlackboardComponent;
}

