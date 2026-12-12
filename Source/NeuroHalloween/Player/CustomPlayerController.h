// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "CustomPlayerController.generated.h"


struct FInputActionValue;
class ABaseRooms;
//Forward Declares
class UInputMappingContext;
class UInputAction;
class AGameCameraZoom;

//Delegate declaration 
DECLARE_DELEGATE_OneParam(FMovementDelegate, FVector2D);
DECLARE_DELEGATE_OneParam(FActionDelegate, bool);
DECLARE_DELEGATE_OneParam(FCrouchDelegate, bool);

UCLASS()

class NEUROHALLOWEEN_API ACustomPlayerController : public APlayerController
{
	GENERATED_BODY()

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	void MoveInput(const FInputActionValue& value);
	void ActionInput(const FInputActionValue& value);
	void CrouchInput(const FInputActionValue& value);
	
public:
	
	void NewRoomEntered(ABaseRooms* room) const;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = InputActions)
	UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = InputActions)
	UInputAction* IAMove;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = InputActions)
	UInputAction* IAAction;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = InputActions)
	UInputAction* IACrouch;

	FMovementDelegate MovementDelegate;
	FActionDelegate ActionDelegate;
	FCrouchDelegate CrouchDelegate;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	AGameCameraZoom* CameraActor;
	
};
