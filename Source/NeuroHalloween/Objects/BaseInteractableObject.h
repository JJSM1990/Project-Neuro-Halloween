// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IInteractableObject.h"
#include "BaseInteractableObject.generated.h"


class USceneComponent;
class UStaticMeshComponent;
class UWidgetComponent;
class UInteractableObjectWidget;
class UBoxComponent;

DECLARE_DELEGATE_OneParam(FInteractDelegate, float)
DECLARE_DELEGATE_TwoParams(FWidgetFillDelegate, float, bool)
UCLASS()
class NEUROHALLOWEEN_API ABaseInteractableObject : public AActor, public IIInteractableObject
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseInteractableObject();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void AddSelfToRoom();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void ObjectInteraction() override;
	void AddFill(float AddedValue);
	void SetUpTickTimer();
	void FillTick();
	void InteractionFillComplete();


	UFUNCTION(BlueprintNativeEvent)
	void MeshRootReturnInitialPosition(FVector currentPosition, FVector targetPosition, 
	FRotator currentRotation, FRotator targetRotation);
	
	UFUNCTION(BlueprintNativeEvent)
	void StopMeshRootMovement();
	
	//void ObjectInteraction();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	USceneComponent* BaseRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	USceneComponent* UsedPosition;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	USceneComponent* MeshRoot;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	UStaticMeshComponent* BaseMesh;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	UWidgetComponent* BaseWidget;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	UBoxComponent* CollisionBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Scene")
	UMaterial* UsedBaseMeshMaterial;
	
	UInteractableObjectWidget* InteractableObjectWidget;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ObjectInteraction")
	float LateralDisplacement;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ObjectInteraction")
	float VerticalDisplacement;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ObjectInteraction")
	float AngleShake;
	bool bLeftRight;
	bool bInteractionComplete;
	
	FTimerHandle TickTimer;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FillProperties")
	float FillTickDuration;
	float CurrentFill;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FillProperties")
	float MaxFill;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FillProperties")
	float FillLossPerTick;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "FillProperties")
	float InteractionAddValue;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ObjectInteraction")
	float SuspicionAddedValue;
	FWidgetFillDelegate FWidgetFillDelegate;
	FInteractDelegate FInteractDelegate;
	
	FTimerHandle BeginPlayTimer; 
};
