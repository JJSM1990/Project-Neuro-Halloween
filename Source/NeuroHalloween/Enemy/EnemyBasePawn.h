// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBasePawn.generated.h"

class USphereComponent;
class ACustomPlayerController;
class APlayerCharacter;
class UBehaviorTree;
class USceneComponent;
class UCapsuleComponent;
class UStaticMeshComponent;
class UPawnMovementComponent;
class UPaperSpriteComponent;
class AEnemyAIBaseController;
class USpotLightComponent;
class UPointLightComponent;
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

	void FSMTick(EFiniteStatesEnum FiniteStatesEnum);
	void RotateSearchLight(const FVector& Target) const;
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY()
	AEnemyAIBaseController* AIController; 
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Character Lights")
	USpotLightComponent* SearchLight;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	bool bPlayerInRange;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	APlayerCharacter* PlayerCharacter;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USceneComponent* SpriteRoot;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	USphereComponent* PlayerDetectionSphere;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties") 
	float VisionConeAngle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float DefaultMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float PatrolMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float InvestigatingMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float TimeInvestigating;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float PursuingMovementSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float SearchLightRotationSpeed;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character Properties")
	float PlayerLostCountdownToInvestigate;
	
	UBehaviorTree* RetrieveStateBehaviorTree(EFiniteStatesEnum CurrentState);
	void SetCurrentState(EFiniteStatesEnum newState);
	void ExitCurrentEnemyState(EFiniteStatesEnum currentState);
	void SetDefaultState();
	void ChangeState(EFiniteStatesEnum NewState);
	
	UFUNCTION()
	void ActorOverlapBegin(UPrimitiveComponent* OverlappedComponent,AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
		bool bFromSweep, const FHitResult &SweepResult);
	
	UFUNCTION()
	void ActorOverlapEnd(UPrimitiveComponent* OverlappedComponent, 
		AActor* OtherActor, UPrimitiveComponent* OtherComp, 
		int32 OtherBodyIndex);
	
	void CheckPlayerDetection();
	UFUNCTION(BlueprintCallable)
	bool GetPlayerSpotted() const;
	
	UFUNCTION()
	void PlayerInteractedInsideDetectionSphere(float fValue);

	UFUNCTION(BlueprintCallable)
	void SetPlayerSpotted(bool bSpottedPlayer);
	
	UFUNCTION(BlueprintCallable)
	FLinearColor InterpColors(FLinearColor BaseColor, FLinearColor TargetColor, float Alpha);
	
	UFUNCTION(BlueprintNativeEvent)
	void ChangeSearchLightColor(EFiniteStatesEnum NewState);

protected:
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TMap<EFiniteStatesEnum, UBehaviorTree*> BehaviorMap;
	
	UPROPERTY(BlueprintReadOnly)
	EFiniteStatesEnum CurrentEnemyState;
	bool bSearchLightActive;
	FVector SearchLightTarget;
	
	UPROPERTY(Getter = GetPlayerSpotted, Setter = SetPlayerSpotted, BlueprintReadOnly)
	bool bPlayerSpotted;
	
	
};
