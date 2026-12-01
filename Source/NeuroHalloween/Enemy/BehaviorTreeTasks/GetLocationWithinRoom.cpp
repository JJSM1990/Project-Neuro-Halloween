// Fill out your copyright notice in the Description page of Project Settings.


#include "GetLocationWithinRoom.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/BoxComponent.h"
#include "NeuroHalloween/Rooms/BaseRooms.h"


FVector UGetLocationWithinRoom::GetLocation(AAIController* Controller)
{
	UBlackboardComponent* BBComponent = Controller -> GetBlackboardComponent(); 
	ABaseRooms* CurrentRoom = Cast<ABaseRooms>(BBComponent -> GetValueAsObject("TargetRoom"));
	UBoxComponent* RoomOutline = CurrentRoom -> GetRoomOutline();
	FVector BoxExtent = RoomOutline -> GetScaledBoxExtent();
	FVector RelativeLocation =FVector (FMath::RandRange(-BoxExtent.X, BoxExtent.X), 
		FMath::RandRange(-BoxExtent.Y, BoxExtent.Y), -BoxExtent.Z );
	FVector TargetLocation = RoomOutline -> GetComponentLocation() + RelativeLocation;
	return TargetLocation;
}


