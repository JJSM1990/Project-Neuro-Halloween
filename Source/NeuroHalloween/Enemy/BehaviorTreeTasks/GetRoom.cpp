// Fill out your copyright notice in the Description page of Project Settings.


#include "GetRoom.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NeuroHalloween/GameModes/NeuroHalloweenGameState.h"
#include "NeuroHalloween/Rooms/BaseRooms.h"

ABaseRooms* UGetRoom::GetRandomRoom(AActor* Owner)
{
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(Owner -> GetWorld() -> GetGameState());
	ABaseRooms* NewRoom = GameState -> ProvideRandomRoom();
	return NewRoom;
}

ABaseRooms* UGetRoom::GetHighSuspicionRoom(AActor* Owner)
{
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(Owner -> GetWorld() -> GetGameState());
	ABaseRooms* NewRoom = GameState -> ProvideRoomHighestSuspicion();
	return NewRoom;
}

ABaseRooms* UGetRoom::GetHighSuspicionRoomAlternating(AActor* Owner, AAIController* Controller)
{
	ABaseRooms* OldRoom = GetCurrentRoom(Controller);
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(Owner -> GetWorld() -> GetGameState());
	ABaseRooms* NewRoom = GameState -> ProvideNewRoomHighestSuspicion(OldRoom);
	if (NewRoom == OldRoom)
	{
		NewRoom = GetRandomRoom(Owner);
	}
	return NewRoom;
}
ABaseRooms* UGetRoom::GetLowestSuspicionRoom(AActor* Owner, AAIController* Controller)
{
	ABaseRooms* OldRoom = GetCurrentRoom(Controller);
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(Owner -> GetWorld() -> GetGameState());
	ABaseRooms* NewRoom = GameState -> ProvideNewRoomLowestSuspicion(OldRoom);
	return NewRoom;
}
ABaseRooms* UGetRoom::GetCurrentRoom(AAIController* Controller)
{
	UBlackboardComponent* BBComponent= Controller -> GetBlackboardComponent();
	ABaseRooms* OldRoom;
	OldRoom = Cast<ABaseRooms>(BBComponent->GetValueAsObject("TargetRoom"));
	return OldRoom;
}

void UGetRoom::ChangeBBCurrentRoom(AAIController* Controller, ABaseRooms* NewRoom)
{
	UBlackboardComponent* BBComponent= Controller -> GetBlackboardComponent();
	BBComponent->SetValueAsObject("TargetRoom", NewRoom);
}

