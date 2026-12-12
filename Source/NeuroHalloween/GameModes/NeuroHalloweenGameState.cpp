// Fill out your copyright notice in the Description page of Project Settings.


#include "NeuroHalloweenGameState.h"

#include "NeuroHalloween/Rooms/BaseRooms.h"

void ANeuroHalloweenGameState::RegisterRoom(ABaseRooms* room)
{
	RegisteredRooms.Add(room);
}


ABaseRooms* ANeuroHalloweenGameState::ProvideRandomRoom()
{
	int RandomIndex;
	if (RegisteredRooms.Num()>0)
	{
		RandomIndex = FMath::RandRange(0, RegisteredRooms.Num() - 1);
	} else
	{
		RandomIndex = 0;
	}

	return RegisteredRooms[RandomIndex];
}

ABaseRooms* ANeuroHalloweenGameState::ProvideNewRandomRoom(ABaseRooms* currentRoom)
{
	int RandomIndex;
	if (RegisteredRooms.Num()>0)
	{
		RandomIndex = FMath::RandRange(0, RegisteredRooms.Num() - 1);
	} else
	{
		RandomIndex = 0;
	}
	ABaseRooms* NewRoom = RegisteredRooms[RandomIndex];
	if (NewRoom == currentRoom)
	{
		NewRoom = ProvideRandomRoom();
	}
	return NewRoom;
}

ABaseRooms* ANeuroHalloweenGameState::ProvideRoomHighestSuspicion()
{
	float highestSuspicion = 0;
	ABaseRooms* currentChosenRoom = RegisteredRooms[0];
	for (ABaseRooms* Room : RegisteredRooms)
	{
		if (Room->GetRoomSuspicion()>highestSuspicion)
		{
			highestSuspicion = Room->GetRoomSuspicion();
			currentChosenRoom = Room;
		}
	}
	return currentChosenRoom;
}
ABaseRooms* ANeuroHalloweenGameState::ProvideNewRoomHighestSuspicion(ABaseRooms* currentRoom)
{
	float highestSuspicion = 0;
	ABaseRooms* currentChosenRoom = RegisteredRooms[0];
	for (ABaseRooms* Room : RegisteredRooms)
	{
		if (Room != currentRoom)
		{
			if (Room->GetRoomSuspicion()>highestSuspicion)
			{
				highestSuspicion = Room->GetRoomSuspicion();
				currentChosenRoom = Room;
			}
		}
	}
	return currentChosenRoom;
}

ABaseRooms* ANeuroHalloweenGameState::ProvideRoomLowestSuspicion()
{
	float lowestSuspicion = FLT_MAX;
	ABaseRooms* currentChosenRoom = RegisteredRooms[0];
	for (ABaseRooms* Room : RegisteredRooms)
	{
		if (Room->GetRoomSuspicion()<lowestSuspicion)
		{
			lowestSuspicion = Room->GetRoomSuspicion();
			currentChosenRoom = Room;
		}
	}
	return currentChosenRoom;
}

ABaseRooms* ANeuroHalloweenGameState::ProvideNewRoomLowestSuspicion(ABaseRooms* currentRoom)
{
	float lowestSuspicion = FLT_MAX;
	ABaseRooms* currentChosenRoom = RegisteredRooms[0];
	for (ABaseRooms* Room : RegisteredRooms)
	{
		if (Room == currentRoom)
		{
			if (Room->GetRoomSuspicion()<lowestSuspicion)
			{
				lowestSuspicion = Room->GetRoomSuspicion();
				currentChosenRoom = Room;
			}
		}
	}
	return currentChosenRoom;
}

void ANeuroHalloweenGameState::PopPushRoomInRegistry(ABaseRooms* Room)
{
	RegisteredRooms.Remove(Room);
	RegisteredRooms.Add(Room);
}
