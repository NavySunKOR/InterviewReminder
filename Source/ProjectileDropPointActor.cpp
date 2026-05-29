// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileDropPointActor.h"

// Sets default values
AProjectileDropPointActor::AProjectileDropPointActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	SetRootComponent(RootComp);

}

// Called when the game starts or when spawned
void AProjectileDropPointActor::BeginPlay()
{
	Super::BeginPlay();
	
	
}

// Called every frame
void AProjectileDropPointActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectileDropPointActor::PIE_CalcProj()
{
	StartLocation = GetActorLocation();
	StartDirection = GetActorForwardVector();
	float TimeDelta = 0.016;
	float TimeAcc = 0.f;
	FVector Approach = FVector(0,0,0);
	FVector GravityDir = FVector(0,0,-GravityAcceleration);
	
	while (true)
	{
		TimeAcc += TimeDelta;
		const FVector TargetLoc = StartLocation +  StartDirection * TimeAcc * ProjectileVelocityMag + (0.5 * GravityDir * TimeAcc * TimeAcc);
		
		if (GravityReachZ >= TargetLoc.Z)
		{
			Approach = TargetLoc;
			break;
		}
	}
	
	DrawDebugSphere(GetWorld(),StartLocation,50.f,16,FColor::Red,false,5.f);
	DrawDebugSphere(GetWorld(),Approach,50.f,16,FColor::Blue,false,5.f);
}

