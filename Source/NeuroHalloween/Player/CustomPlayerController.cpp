// Fill out your copyright notice in the Description page of Project Settings.


#include "CustomPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameCamera.h"
#include "GameCameraZoom.h"
#include "PlayerCharacter.h"


void ACustomPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(DefaultMappingContext,0);
	}
	
	CameraActor= GetWorld()->SpawnActor<AGameCameraZoom>(GetPawn()->GetActorLocation(), GetPawn()-> GetActorRotation());
	SetViewTarget(CameraActor);
	CameraActor->ReceivePlayer(Cast<APlayerCharacter>(GetPawn()));
}

void ACustomPlayerController::SetupInputComponent() 
{
	Super::SetupInputComponent();
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Started, this , &ACustomPlayerController::MoveInput);
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Triggered, this , &ACustomPlayerController::MoveInput);
		EnhancedInput->BindAction(IAMove, ETriggerEvent::Canceled, this , &ACustomPlayerController::MoveInput);

		EnhancedInput->BindAction(IAAction, ETriggerEvent::Started, this , &ACustomPlayerController::ActionInput);
		EnhancedInput->BindAction(IAAction, ETriggerEvent::Canceled, this , &ACustomPlayerController::ActionInput);
		
		EnhancedInput->BindAction(IACrouch, ETriggerEvent::Started, this, &ACustomPlayerController::CrouchInput);
		EnhancedInput->BindAction(IACrouch, ETriggerEvent::Completed, this, &ACustomPlayerController::CrouchInput);
		
	}
	
}
void ACustomPlayerController::MoveInput(const FInputActionValue &value) 
{
	FVector2D InputDirection = value.Get<FVector2D>();
	MovementDelegate.Execute(InputDirection);
}

void ACustomPlayerController::ActionInput(const FInputActionValue &value) 
{
	bool bAction = value.Get<bool>();
	ActionDelegate.Execute(bAction);
}

void ACustomPlayerController::NewRoomEntered(ABaseRooms* newRoom) const
{
	if (CameraActor == nullptr)
	{
		return;
	}
		CameraActor->UpdatePosition(newRoom);
}

void ACustomPlayerController::CrouchInput(const FInputActionValue &value) 
{
	bool bAttemptCrouch = value.Get<bool>();
	CrouchDelegate.ExecuteIfBound(bAttemptCrouch);
}
