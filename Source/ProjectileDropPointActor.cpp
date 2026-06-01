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
	
	/*
		다음과 같은 엣지케이스를 테스트 해야됨.
		1. 건물 안에서 위를 향해 쏘면 바닥에 떨어지기전에 천장에 먼저 박을텐데?
		2. 떨어질 지점의 z는 대체 어떻게 구할건데? 도착 지점에 물체가 있을지 없을지 모르잖아?
		
		그래서 다음과 같은 과정이 필요함.
		1. Z가 상승할때, Z가 최대 올라갈 지점을 구해야 함.
		2. 아래의 true 돌면서 좌표까지 구하는건 전부 계산 함.
		3. Z의 최대높이지점 - 첫 발사지점 사이에 물체가 걸리는게 없는지 찾아야함
		4. Z의 정확한 탄착지점을 찾기 위해서 해당 상승 지점을 예상되는 랜딩 존의 위치 에서 Z의 최대높이지점만큼 올린 곳에서 레이캐스트 해서 걸리는 지점이 없는지 파악해야함.
		5. 높이에서 판정된게 없다면 그 다음엔 최대 높이 지점과 떨어지는 지점 간의 직선 방향에서 걸리는게 없는지 확인해야 함. 이건 포물선의 차이때문에 오차가 매우 큰 방법이므로,
		우선 구상만 이렇게 함.
		6. 5번에서 나왔던 문제를 만약에 어느정도 해결하고 싶다면 일단 아래의 while(true)가 다 끝나서 경로가 계산이 완료 된뒤, 해당 부분을 여러 구간으로 나누어 여러번 직선 레이
		캐스트를 하면 어느정도 해결이 된다. 		
	 */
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

