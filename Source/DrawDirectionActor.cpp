// Fill out your copyright notice in the Description page of Project Settings.


#include "DrawDirectionActor.h"


// Sets default values
ADrawDirectionActor::ADrawDirectionActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ADrawDirectionActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADrawDirectionActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADrawDirectionActor::CIE_DrawTrajectory()
{
	FVector CircleCenter = GetActorLocation();
	CircleCenter.Z = 0;
	const float NewAngle = FMath::RandRange(0,360);
	const float Cos = FMath::Cos(FMath::DegreesToRadians(NewAngle));
	const float Sin = FMath::Sin(FMath::DegreesToRadians(NewAngle));
	const FVector Axis = GetActorRightVector();
	const FVector DirToArc = FVector(Axis.X * Cos - Axis.Y * Sin, Axis.X * Sin + Axis.Y * Cos ,0.f );
	
	DrawDebugLine(GetWorld(),CircleCenter, CircleCenter + DirToArc * Radius,FColor::Cyan,false,3.f);
	
	const FVector PassPoint = CircleCenter + (DirToArc * DistanceGap*MaxDistanceOfClose);
	
	
	DrawDebugSphere(GetWorld(),PassPoint, 20,16,FColor::Cyan,false,3.f);
	
	FVector StartPoint = FVector::Zero();
	FVector EndPoint = FVector::Zero();
	if (MaxDistanceOfClose < FLT_EPSILON)
	{
		StartPoint = CircleCenter + (DirToArc * Radius);
		EndPoint = CircleCenter - (DirToArc * Radius);
	}
	else
	{
		const FVector CenterToPassDir = (CircleCenter - PassPoint).GetSafeNormal();
		const float CenterToPassDist = FVector::Dist(CircleCenter, PassPoint);
	
		//If MaxDistanceOfClose is zero, then use DirToArc As EdgeOfCircle
		const FVector PassToStartDir = (FVector(-CenterToPassDir.Y,CenterToPassDir.X,0)).GetSafeNormal() ;
		const float PassToStartLength = sqrt((Radius * Radius) - (CenterToPassDist * CenterToPassDist));
	
		StartPoint = PassPoint + (PassToStartDir*PassToStartLength);
		EndPoint = PassPoint-(PassToStartDir*PassToStartLength);
	}
	
	
	
	DrawDebugSphere(GetWorld(),StartPoint, 20.f,16,FColor::Red,false,3.f);
	DrawDebugSphere(GetWorld(),EndPoint, 20.f,16,FColor::Blue,false,3.f);
	DrawDebugSphere(GetWorld(),CircleCenter, Radius,16,FColor::Green,false,3.f);
	
	//get endPoint
}

