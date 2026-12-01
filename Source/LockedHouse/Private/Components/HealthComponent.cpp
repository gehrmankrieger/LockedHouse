

#include "Components/HealthComponent.h"
#include "GameFramework/Controller.h"

UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();


	if (!IsValid(GetOwner()))
	{
		return;
	}

	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);

}

void UHealthComponent::Damage(float Amount)
{
	if (Amount < 0.f)
	{
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Damage amount: %f"), Amount)
	ApplyHealthChange(-Amount);
}

void UHealthComponent::Heal(float Amount)
{
	if (Amount <= 0.f)
	{
		return;
	}

	ApplyHealthChange(Amount);
}


void UHealthComponent::ApplyHealthChange(float Delta)
{
	const float PrevHealth = Health;
	Health = FMath::Clamp((Health + Delta), DEAD, MaxHealth);

	if (PrevHealth == Health)
	{
		return;
	}

	OnHealthChanged.Broadcast(Health, MaxHealth);

	if (Health <= DEAD)
	{
		OnDeath.Broadcast();
	}

}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float DamageAmount, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	float CurrentHealth = GetHealth();
	if (!IsValid(DamagedActor))
	{
		return;
	}

	Damage(DamageAmount);
	float NewHealth = GetHealth();

	UE_LOG(LogTemp, Warning, TEXT("%s took damage of %f from %s! Health dropped down from %f to %f."), *DamagedActor->GetActorNameOrLabel(), DamageAmount, *DamageCauser->GetActorNameOrLabel(), CurrentHealth, NewHealth);
	
}