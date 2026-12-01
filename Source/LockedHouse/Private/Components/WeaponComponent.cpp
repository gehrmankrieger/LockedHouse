// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WeaponComponent.h"
#include "Components/InventoryComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/Character.h"
#include "LockedHouseCollision.h"
#include "DrawDebugHelpers.h"
#include "LockedHouseGameplayTags.h"
#include "Animation/AnimMontage.h"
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

	Inventory = GetOwner()->FindComponentByClass<UInventoryComponent>();
	if (!IsValid(Inventory))
	{
		return;
	}
}

void UWeaponComponent::Fire()
{
	UWorld* World = GetWorld();
	if (bIsReloading)
	{
		return;
	}

	if (LoadedAmmo <= 0)
	{
		PlayOwnerMontage(DryFireMontage);
		return;
	}

	const double Now = World->GetTimeSeconds();
	if (Now - LastTimeFired < FireCooldown)
	{
		return;   // pressed too soon after the last shot: ignore quietly
	}

	LoadedAmmo -= 1;
	UE_LOG(LogTemp, Log, TEXT("Fire from Weapon executed: Loaded Ammo now is %d"), LoadedAmmo);
	LastTimeFired = Now;
	OnAmmoChanged.Broadcast(LoadedAmmo);
	PlayOwnerMontage(FireMontage);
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

	if (!bHit)
	{
		DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 10.f);
	}
	else {

		AActor* HitActor = Hit.GetActor();

		if (!IsValid(HitActor))
		{
			return;
		}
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
}

void UWeaponComponent::Reload()
{
	if (bIsReloading)
	{
		return;
	}

	if (!Inventory->HasGun())
	{
		OnWeaponMessage.Broadcast(FText::FromString(TEXT("No Gun")));
		return;
	}

	if (LoadedAmmo >= MagazineSize)
	{
		OnWeaponMessage.Broadcast(FText::FromString(TEXT("Magazine Full")));
		return;
	}

	if (Inventory->GetSupplyCount(LockedHouseTags::Item_Supply_Ammo) <= 0)
	{
		OnWeaponMessage.Broadcast(FText::FromString(TEXT("No Ammo")));
		UE_LOG(LogTemp, Log, TEXT("No Ammo"));

		return;
	}

	bIsReloading = true;
	OnWeaponMessage.Broadcast(FText::FromString(TEXT("Reloading...")));

	const float MontageLength = PlayOwnerMontage(ReloadMontage);
	const float ReloadDelay = MontageLength > 0.f ? MontageLength : ReloadTime;
	GetWorld()->GetTimerManager().SetTimer(ReloadTimerHandle, this, &UWeaponComponent::FinishReload, ReloadDelay, false);
}

void UWeaponComponent::FinishReload()
{
	bIsReloading = false;
	if (!IsValid(Inventory))
	{
		return;
	}
	int32 Needed = MagazineSize - LoadedAmmo;
	int32 Reserve = Inventory->GetSupplyCount(LockedHouseTags::Item_Supply_Ammo);
	int32 Taken = FMath::Min(Needed, Reserve);

	if (Taken <= 0)
	{
		return;
	}

	if (!Inventory->UseSupply(LockedHouseTags::Item_Supply_Ammo, Taken))
	{
		return;
	}
	LoadedAmmo += Taken;
	OnAmmoChanged.Broadcast(LoadedAmmo);
	OnWeaponMessage.Broadcast(FText::FromString(TEXT("Reloading...")));

	UE_LOG(LogTemp, Log, TEXT("Reloaded: Loaded %d"), Taken);

}

float UWeaponComponent::PlayOwnerMontage(UAnimMontage* Montage)
{
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (!IsValid(OwnerCharacter) || !IsValid(Montage))
	{
		return 0.f;
	}

	return OwnerCharacter->PlayAnimMontage(Montage, 1.f, NAME_None);
}

// Called every frame
void UWeaponComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

