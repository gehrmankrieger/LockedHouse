// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "LockedHouseCollision.h"


// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);
	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 300.f, 0.f);
	bUseControllerRotationYaw = false;
	GetMesh()->SetCollisionResponseToChannel(WeaponCollision::WeaponChannel, ECR_Block);
	GetCapsuleComponent()->SetCollisionResponseToChannel(WeaponCollision::WeaponChannel, ECR_Ignore);
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}


