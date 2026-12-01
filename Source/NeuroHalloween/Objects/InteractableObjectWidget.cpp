// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractableObjectWidget.h"

#include "BaseInteractableObject.h"
#include "Components/WidgetComponent.h"



void  UInteractableObjectWidget::PlayerInteracts(float fillPercentage, bool fillComplete)
{
	UpdateFillBar(fillPercentage);
	FillComplete(fillComplete);
}

void UInteractableObjectWidget::UpdateOwningInteractibleObject(ABaseInteractableObject* OwningInteractibleObject)
{
	BaseInteractableObject = OwningInteractibleObject;
	BaseInteractableObject->FWidgetFillDelegate.BindUObject(this, &UInteractableObjectWidget::PlayerInteracts);
}

void UInteractableObjectWidget::UpdateFillBar_Implementation(float fillPercentage)
{
	return;
}

void UInteractableObjectWidget::FillComplete_Implementation(bool fillComplete)
{
	
}
