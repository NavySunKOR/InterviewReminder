// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileDropPointActor.generated.h"

UCLASS()
class OMNIREMINDER_API AProjectileDropPointActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectileDropPointActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


protected:
	UFUNCTION(CallInEditor)
	void PIE_CalcProj();
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class USceneComponent> RootComp;
	
    UPROPERTY(EditAnywhere)
    FVector StartLocation;
    
    UPROPERTY(EditAnywhere)
    FVector StartDirection;
    
    UPROPERTY(EditAnywhere)
    float ProjectileVelocityMag;
    
    UPROPERTY(EditAnywhere)
    float GravityAcceleration;
    
    UPROPERTY(EditAnywhere)
    float GravityReachZ = 0;
    	

};
