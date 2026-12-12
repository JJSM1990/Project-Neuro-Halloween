// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnemyAIBaseController.generated.h"

/**
 * 
 */

class UBehaviorTreeComponent;
enum class EFiniteStatesEnum : uint8;
class UEnemyFiniteStateMachineBase;
class AEnemyBasePawn;
class UBlackboardComponent;
UCLASS()
class NEUROHALLOWEEN_API AEnemyAIBaseController : public AAIController
{
	GENERATED_BODY()
public:
	
	AEnemyAIBaseController();
	
	virtual void Tick(float DeltaTime) override;
	
	UFUNCTION()
	void SetPlayerSpottedBBValue(bool bPlayerSpotted);
	void SetLastKnownLocation(FVector LastKnowLocation);
	void SetPlayerInBlackboard(AActor* Player);
	FVector GetBBTargetLocation() const;

	UBlackboardComponent* GetBlackboardComponent() const;

protected:
	
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* Pawn) override; 
	
	UPROPERTY()
	AEnemyBasePawn* EnemyPawn;
	
	EFiniteStatesEnum CurrentState;
	
	UPROPERTY(VisibleAnywhere)
	TMap<EFiniteStatesEnum, UEnemyFiniteStateMachineBase*> EnemyStateMap;
	
	UFUNCTION(BlueprintCallable)
	UEnemyFiniteStateMachineBase* RetrieveFSMObject(EFiniteStatesEnum currentStateEnum);
	
	UFUNCTION(BlueprintCallable)
	void FSMTick(float DeltaTime);
	
	UFUNCTION(BlueprintCallable)
	bool CheckFSMExitConditions(EFiniteStatesEnum currentState, EFiniteStatesEnum& nextState);
	
	UFUNCTION(BlueprintCallable)
	void ChangeFSM (EFiniteStatesEnum currentState, EFiniteStatesEnum nextState);
	void StartDefaultState();

	UFUNCTION(BlueprintCallable)
	void ChangeBehaviorTree(EFiniteStatesEnum newState);
	void CreateStateMachineComponents();

	UPROPERTY(BlueprintReadWrite,meta=(AllowPrivateAccess=true), Category = "Behavior")
	UBlackboardComponent* BlackboardComponent;
	
	UPROPERTY(BlueprintReadWrite,meta=(AllowPrivateAccess=true), Category = "Behavior")
	UBehaviorTreeComponent* BehaviorTreeComponent;

};
