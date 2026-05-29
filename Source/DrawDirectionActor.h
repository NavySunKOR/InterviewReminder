// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DrawDirectionActor.generated.h"

UCLASS()
class OMNIREMINDER_API ADrawDirectionActor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADrawDirectionActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
protected: 
	UFUNCTION(CallInEditor)
	void CIE_DrawTrajectory();
	
	UPROPERTY(EditAnywhere)
	float Radius = 150.f;
	
	//Range 0 ~ 1 0 will be closer to center
	UPROPERTY(EditAnywhere)
	float MaxDistanceOfClose = 0.f;
	
	UPROPERTY(EditAnywhere)
	float DistanceGap = 30.f;
	
	
};
