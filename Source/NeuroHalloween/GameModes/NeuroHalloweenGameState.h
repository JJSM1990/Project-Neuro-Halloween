// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NeuroHalloweenGameState.generated.h"

/**
 * 
 */
UCLASS()
class NEUROHALLOWEEN_API ANeuroHalloweenGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<ABaseRooms*> RegisteredRooms;


	UFUNCTION(BlueprintCallable)
	void RegisterRoom(ABaseRooms* room);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideRandomRoom();
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideNewRandomRoom(ABaseRooms* currentRoom);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideRoomHighestSuspicion();
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideNewRoomHighestSuspicion(ABaseRooms* currentRoom);
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideRoomLowestSuspicion();
	UFUNCTION(BlueprintCallable)
	ABaseRooms* ProvideNewRoomLowestSuspicion(ABaseRooms* currentRoom);
	UFUNCTION(BlueprintCallable)
	void PopPushRoomInRegistry(ABaseRooms* Room);
	




};
