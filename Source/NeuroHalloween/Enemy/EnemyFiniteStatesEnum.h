// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnemyFiniteStatesEnum.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EFiniteStatesEnum : uint8
{
	Default UMETA(DisplayName = "Default"),
	Patrol 	UMETA(DisplayName = "Patrol"),
	Investigating UMETA(DisplayName = "Investigating"),
	Pursuing UMETA(DisplayName = "Pursuing"),
};
