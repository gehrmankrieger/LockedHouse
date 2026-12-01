// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WeaponComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "LockedHouseCollision.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UWeaponComponent::UWeaponComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}


// Called when the game starts
void UWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UWeaponComponent::Fire()
{

	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!IsValid(Pawn))
	{
		return;
	}

	AController* Controller = Pawn->GetController();
	 
	if (!IsValid(Controller))
	{
		return;
	}

	FVector Where;
	FRotator Facing;

	Controller->GetPlayerViewPoint(Where, Facing);
	FVector const Start = Where;
	FVector const End = Start + Facing.Vector() * WeaponRange;
	
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(WeaponTrace), false, Pawn);
	Params.bReturnPhysicalMaterial = true;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, WeaponCollision::WeaponChannel, Params);
	const bool bIsHead = (UPhysicalMaterial::DetermineSurfaceType(Hit.PhysMaterial.Get()) == WeaponCollision::HeadSurface);
	AActor* HitActor = Hit.GetActor();

	if (!IsValid(HitActor))
	{
		return;
	}

	if (!bHit)
	{
		DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 10.f);
	}
	else {
		if (bIsHead)
		{
			UGameplayStatics::ApplyPointDamage(HitActor, HeadDamage, Facing.Vector(), Hit, Controller, GetOwner(), UDamageType::StaticClass());
			DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 20.f, FColor::Green, false, 10.f);
		}
		else {
			UGameplayStatics::ApplyPointDamage(HitActor, BodyDamage, Facing.Vector(), Hit, Controller, GetOwner(), UDamageType::StaticClass());
			DrawDebugPoint(GetWorld(), Hit.ImpactPoint, 20.f, FColor::Blue, false, 10.f);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Fire from Weapon executed"));


	if (!bHit) { return; }
	UE_LOG(LogTemp, Log, TEXT("%s:Fire from Weapon executed - Hits %s %s"), bIsHead ? TEXT("Yes") : TEXT("No"), *GetNameSafe(Hit.GetComponent()), *Hit.BoneName.ToString());

	UE_LOG(LogTemp, Log, TEXT("%s:Fire from Weapon executed - Hits %s %s"), bIsHead ? TEXT("Yes") : TEXT("No"), *GetNameSafe(Hit.GetActor()), *Hit.BoneName.ToString());

}

void UWeaponComponent::Reload()
{
}

// Called every frame
void UWeaponComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

