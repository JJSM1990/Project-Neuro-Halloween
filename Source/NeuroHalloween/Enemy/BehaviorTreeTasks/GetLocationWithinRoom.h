// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "GetLocationWithinRoom.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API UGetLocationWithinRoom : public UBTTask_BlueprintBase
{
	GENERATED_BODY()
	UFUNCTION(BlueprintCallable)
	FVector GetLocation(AAIController* Controller);
};
