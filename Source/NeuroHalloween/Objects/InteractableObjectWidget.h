// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InteractableObjectWidget.generated.h"

/**
 * 
 */
class ABaseInteractableObject;
UCLASS()
class NEUROHALLOWEEN_API UInteractableObjectWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintNativeEvent)
	void UpdateFillBar(float fillPercentage);
	
	UFUNCTION(BlueprintNativeEvent)
	void FillComplete(bool fillComplete);
	
	UFUNCTION()
	void UpdateOwningInteractibleObject(ABaseInteractableObject* OwningInteractibleObject);

private:
	UFUNCTION()
	void PlayerInteracts(float addedValue, bool fillComplete);
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (AllowPrivateAccess = true))
	ABaseInteractableObject* BaseInteractableObject;
	

	UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (AllowPrivateAccess = true))
	float FillPercentage;

	FTimerHandle fTickTimer;
	
};
