// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBasePawn.generated.h"

class ACustomPlayerController;
class APlayerCharacter;
class UBehaviorTree;
class USceneComponent;
class UCapsuleComponent;
class UStaticMeshComponent;
class UPawnMovementComponent;
class UPaperSpriteComponent;
enum class EFiniteStatesEnum : uint8;
UCLASS()
class NEUROHALLOWEEN_API AEnemyBasePawn : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AEnemyBasePawn();
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USceneComponent* SpriteRoot;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float DefaultMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float InvestigatingMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float PursuingMovementSpeed;
	
	UBehaviorTree* RetrieveStateBehaviorTree(EFiniteStatesEnum CurrentState);
	void SetCurrentState(EFiniteStatesEnum newState);
	void ExitCurrentEnemyState(EFiniteStatesEnum currentState);
	void ChangeState(EFiniteStatesEnum NewState);

	
protected:
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<EFiniteStatesEnum, UBehaviorTree*> BehaviorMap;
	
	EFiniteStatesEnum CurrentEnemyState;
};
