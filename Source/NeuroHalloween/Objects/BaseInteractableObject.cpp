// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseInteractableObject.h"

#include "InteractableObjectWidget.h"
#include "Components/BoxComponent.h"
#include "Components/WidgetComponent.h"
#include "NeuroHalloween/Rooms/BaseRooms.h"

// Sets default values
ABaseInteractableObject::ABaseInteractableObject()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BaseRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BaseRoot"));
	RootComponent = BaseRoot;
	
	MeshRoot = CreateDefaultSubobject<USceneComponent>(TEXT("MeshRoot"));
	MeshRoot->SetupAttachment(RootComponent);
	
	UsedPosition = CreateDefaultSubobject<USceneComponent>(TEXT("UsedPosition"));
	UsedPosition -> SetupAttachment(RootComponent);
	
	BaseMesh=CreateDefaultSubobject<UStaticMeshComponent>("BaseMesh");
	BaseMesh->SetupAttachment(MeshRoot);
	BaseMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	BaseWidget = CreateDefaultSubobject<UWidgetComponent>("BaseWidget");
	BaseWidget->SetupAttachment(BaseRoot);
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>("CollisionBox");
	CollisionBox -> SetupAttachment(BaseRoot);
	CollisionBox -> SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
}


// Called when the game starts or when spawned
void ABaseInteractableObject::BeginPlay()
{
	Super::BeginPlay();
	SetActorTickEnabled(false);
	InteractableObjectWidget = Cast<UInteractableObjectWidget>(BaseWidget->GetWidget());
	if (InteractableObjectWidget!=nullptr)
	{
		InteractableObjectWidget->UpdateOwningInteractibleObject(this);
	}
	GetWorld()->GetTimerManager().SetTimer(BeginPlayTimer, this, &ABaseInteractableObject::AddSelfToRoom, 0.1f, false);
}

void ABaseInteractableObject::AddSelfToRoom()
{
	TArray<AActor*> OverlappedActors;
	CollisionBox->GetOverlappingActors(OverlappedActors);
	for (AActor* OverlappedActor : OverlappedActors)
	{
		if (ABaseRooms* Room = Cast<ABaseRooms>(OverlappedActor))
		{
			Room -> AddObjectToRegistry(this);
		}
	}
}

// Called every frame
void ABaseInteractableObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseInteractableObject::ObjectInteraction()
{
	if (bInteractionComplete)
	{
		return;
	}
	FRotator NewRotation;
	FVector NewLocation;
	if(bLeftRight)
	{
		bLeftRight = false;
		NewRotation = FRotator(AngleShake,0,0 );
		NewLocation = FVector(LateralDisplacement,0,VerticalDisplacement);
	} else
	{
		bLeftRight = true;
		NewRotation=FRotator(-AngleShake,0, 0);
		NewLocation = FVector(-LateralDisplacement,0,VerticalDisplacement);
	}
	MeshRoot->SetRelativeRotation(NewRotation);
	MeshRoot->SetRelativeLocation(NewLocation);
	StopMeshRootMovement();
	MeshRootReturnInitialPosition(NewLocation, FVector::ZeroVector, 
		NewRotation, FRotator::ZeroRotator);
	AddFill(InteractionAddValue);
	FInteractDelegate.ExecuteIfBound(SuspicionAddedValue);
}

void ABaseInteractableObject::AddFill(float AddedValue)
{
		CurrentFill += AddedValue;
		if (CurrentFill >MaxFill)
		{
			CurrentFill = MaxFill;
			InteractionFillComplete();
			FWidgetFillDelegate.ExecuteIfBound(0, true);
		} else
		{
			float fillPercentage = CurrentFill/MaxFill;
			SetUpTickTimer();
			FWidgetFillDelegate.ExecuteIfBound(fillPercentage, false);
		}
}
void ABaseInteractableObject::SetUpTickTimer()
{
	if (TickTimer.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(TickTimer);
	}
	GetWorld()->GetTimerManager().SetTimer(TickTimer, this, &ABaseInteractableObject::FillTick, FillTickDuration );
}

void ABaseInteractableObject::FillTick()
{
	CurrentFill -= FillLossPerTick;
	float fillPercentage = CurrentFill/MaxFill;
	if (fillPercentage <= 0)
	{
		CurrentFill = 0.f;
		fillPercentage = 0;
	} else
	{
		fillPercentage = CurrentFill/MaxFill;
		SetUpTickTimer();
	}
	FWidgetFillDelegate.ExecuteIfBound(fillPercentage, false);
}

void ABaseInteractableObject::InteractionFillComplete()
{
	bInteractionComplete = true;
	GetWorld()->GetTimerManager().ClearTimer(TickTimer);
	StopMeshRootMovement();
	MeshRoot -> SetRelativeTransform(UsedPosition->GetRelativeTransform());
	BaseMesh -> SetMaterial(0, UsedBaseMeshMaterial);
}

void ABaseInteractableObject::MeshRootReturnInitialPosition_Implementation(FVector currentPosition, FVector targetPosition, 
	FRotator currentRotation, FRotator targetRotation)
{
	return;
}

void ABaseInteractableObject::StopMeshRootMovement_Implementation()
{
	return;
}
