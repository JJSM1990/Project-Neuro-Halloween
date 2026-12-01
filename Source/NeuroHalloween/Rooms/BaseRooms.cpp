// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseRooms.h"

#include "Components/BoxComponent.h"
#include "NeuroHalloween/GameModes/NeuroHalloweenGameState.h"
#include "NeuroHalloween/Objects/InteractableContainer.h"


// Sets default values
ABaseRooms::ABaseRooms()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootSceneComponent");
	SetRootComponent(RootSceneComponent);
	
	RoomBox = CreateDefaultSubobject<UBoxComponent>(TEXT("RoomOutline"));
	RoomBox -> SetupAttachment(RootComponent);
	
	CameraLimits = CreateDefaultSubobject<UBoxComponent>("CameraLimits");
	CameraLimits -> SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ABaseRooms::BeginPlay()
{
	Super::BeginPlay();
	ANeuroHalloweenGameState* GameState = Cast<ANeuroHalloweenGameState>(GetWorld()->GetGameState());
	GameState -> RegisterRoom(this);
}

// Called every frame
void ABaseRooms::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	DecreaseRoomSuspicion(DeltaTime, RoomSuspicionLossPerSecond);
}

UBoxComponent* ABaseRooms::GetRoomOutline() const
{
	return RoomBox;
}

UBoxComponent* ABaseRooms::GetCameraLimits() const
{
	return CameraLimits;
}

float ABaseRooms::GetRoomSuspicion() const
{
	return RoomSuspicion;
}

void ABaseRooms::SetRoomSuspicion(float roomSuspicion)
{
	RoomSuspicion = roomSuspicion;
	if (GetRoomSuspicion()<0) { RoomSuspicion = 0; }
}

void ABaseRooms::AddObjectToRegistry(ABaseInteractableObject* newObject)
{
	ObjectRegistry.Add(newObject);
	newObject->FInteractDelegate.BindUObject(this, &ABaseRooms::ChangeRoomSuspicion);
}

void ABaseRooms::ChangeRoomSuspicion(float SuspicionChange)
{
	float NewRoomSuspicion = RoomSuspicion += SuspicionChange;
	SetRoomSuspicion(NewRoomSuspicion);
}

void ABaseRooms::DecreaseRoomSuspicion(float deltaTime, float suspicionLossPerSecond)
{
	if (GetRoomSuspicion()>0)
	{
		RoomSuspicion -= suspicionLossPerSecond * deltaTime;
	}
}


