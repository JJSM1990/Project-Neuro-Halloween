// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseRooms.generated.h"
class UBoxComponent;
class USceneComponent;
class ABaseInteractableObject;
UCLASS()
class NEUROHALLOWEEN_API ABaseRooms : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseRooms();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	USceneComponent* RootSceneComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room Properties")
	TObjectPtr<UBoxComponent> RoomBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room Properties")
	TObjectPtr<UBoxComponent> CameraLimits;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room Properties")
	float MaxCameraFOVChange;
	
	UFUNCTION(BlueprintCallable)
	UBoxComponent* GetRoomOutline() const;
	
	UFUNCTION(BlueprintCallable)
	UBoxComponent* GetCameraLimits() const;
	
	UFUNCTION(BlueprintPure)
	float GetRoomSuspicion() const;
	
	UFUNCTION(BlueprintCallable)
	void SetRoomSuspicion(float NewRoomSuspicion);
	
	void AddObjectToRegistry(ABaseInteractableObject* newContainer);

	UFUNCTION(BlueprintCallable)
	void ChangeRoomSuspicion(float SuspicionChange);
	
	void DecreaseRoomSuspicion(float deltaTime, float suspicionLossPerSecond);

protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TArray<ABaseInteractableObject*> ObjectRegistry;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(Getter = GetRoomSuspicion, Setter = SetRoomSuspicion)
	float RoomSuspicion;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Room Properties")
	float RoomSuspicionLossPerSecond;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
