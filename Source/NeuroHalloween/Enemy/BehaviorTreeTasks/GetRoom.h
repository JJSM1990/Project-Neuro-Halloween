// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "GetRoom.generated.h"

/**
 * 
 */
class ABaseRooms;
UCLASS()
class NEUROHALLOWEEN_API UGetRoom : public UBTTask_BlueprintBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	ABaseRooms* GetRandomRoom(AActor* OwnerPawn);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* GetHighSuspicionRoom(AActor* OwnerPawn);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* GetHighSuspicionRoomAlternating(AActor* OwnerPawn, AAIController* Controller);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* GetLowestSuspicionRoom(AActor* OwnerPawn, AAIController* Controller);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* GetCurrentRoom(AAIController* Controller);
	UFUNCTION(BlueprintCallable)
	void ChangeBBCurrentRoom(AAIController* Controller, ABaseRooms* NewRoom);
};
