// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LHHUDWidget.h"
#include "Components/InventoryComponent.h"
#include "Components/WeaponComponent.h"
#include "Components/VerticalBox.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "LockedHouseCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "LockedHouseGameplayTags.h"

void ULHHUDWidget::NativeDestruct()
{
	Super::NativeDestruct();

	if (IsValid(Inventory))
	{
		Inventory->OnInventoryChanged.RemoveDynamic(this, &ULHHUDWidget::HandleInventoryChanged);

		Inventory->OnSupplyChanged.RemoveDynamic(this, &ULHHUDWidget::HandleSupplyChanged);
	}

	if (IsValid(Weapon))
	{
		Weapon->OnAmmoChanged.RemoveDynamic(this, &ULHHUDWidget::HandleAmmoChanged);
		Weapon->OnWeaponMessage.RemoveDynamic(this, &ULHHUDWidget::HandleWeaponMessage);

	}

	if (IsValid(Character))
	{
		Character->OnAimChanged.RemoveDynamic(this, &ULHHUDWidget::HandleAimChanged);
	}

}

void ULHHUDWidget::HideMessage()
{
	if (!IsValid(MessageText))
	{
		return;
	}
	MessageText->SetVisibility(ESlateVisibility::Collapsed);
}

void ULHHUDWidget::InitInventory(UInventoryComponent* InInventory)
{
	Inventory = InInventory;
	if (!IsValid(Inventory))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Inventory."));
		return;
	}

	Inventory->OnInventoryChanged.AddDynamic(this, &ULHHUDWidget::HandleInventoryChanged);
	Inventory->OnSupplyChanged.AddDynamic(this, &ULHHUDWidget::HandleSupplyChanged);

	RebuildKeyList();
	RefreshCounts();
}

void ULHHUDWidget::InitWeapon(UWeaponComponent* InWeapon)
{
	Weapon = InWeapon;
	if (!IsValid(Weapon))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Inventory."));
		return;
	}
	Weapon->OnAmmoChanged.AddDynamic(this, &ULHHUDWidget::HandleAmmoChanged);
	Weapon->OnWeaponMessage.AddDynamic(this, &ULHHUDWidget::HandleWeaponMessage);

	RefreshWeapon();
}

void ULHHUDWidget::InitCharacter(ALockedHouseCharacter* InCharacter)
{
	Character = InCharacter;
	if (!IsValid(Character))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Inventory."));
		return;
	}
	Character->OnAimChanged.AddDynamic(this, &ULHHUDWidget::HandleAimChanged);
	RefreshCharacter();
}

void ULHHUDWidget::RebuildKeyList()
{
	if (!IsValid(KeyList))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid KeyList."));
		return;
	}

	if (!IsValid(Inventory))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Inventory."));
		return;
	}
	KeyList->ClearChildren();
	for (const FGameplayTag& Tag : Inventory->GetKeys().GetGameplayTagArray())
	{
		UTextBlock* Line = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
		FText* Found = KeyNames.Find(Tag);
		Line->SetText(Found ? *Found : FText::FromString(Tag.ToString()));
		KeyList->AddChildToVerticalBox(Line);
	}
}

void ULHHUDWidget::RefreshCounts()
{
	if (!IsValid(Inventory))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Inventory."));
		return;
	}

	if (!IsValid(BandageCountText))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Bandage Count."));
		return;
	}

	if (!IsValid(AmmoCountText))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Ammo Count."));
		return;
	}



	BandageCountText->SetText(FText::AsNumber(Inventory->GetSupplyCount(LockedHouseTags::Item_Supply_Bandage)));
	AmmoCountText->SetText(FText::AsNumber(Inventory->GetSupplyCount(LockedHouseTags::Item_Supply_Ammo)));
}

void ULHHUDWidget::RefreshWeapon()
{
	if (!IsValid(LoadedAmmoText))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Ammo Count."));
		return;
	}

	LoadedAmmoText->SetText(FText::AsNumber(Weapon->GetLoadedAmmo()));
}

void ULHHUDWidget::RefreshCharacter()
{
	if (!IsValid(Crosshair))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Crosshair."));
		return;
	}

	if (!IsValid(Character))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid Character."));
		return;
	}

	Crosshair->SetVisibility(Character->IsAiming() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}



void ULHHUDWidget::HandleInventoryChanged(FGameplayTag Tag, bool bAdded)
{
	RebuildKeyList();
}

void ULHHUDWidget::HandleSupplyChanged(FGameplayTag ChangedTag, int32 NewCount)
{
	BandageCountText->SetFontSize(50.f);

	AmmoCountText->SetFontSize(50.f);
	RefreshCounts();
}

void ULHHUDWidget::HandleAmmoChanged(int32 NewAmmoCount)
{
	LoadedAmmoText->SetFontSize(50.f);

	RefreshWeapon();
}


void ULHHUDWidget::HandleAimChanged(bool bIsAiming)
{
	RefreshCharacter();
}

void ULHHUDWidget::HandleWeaponMessage(const FText& Message)
{
	if (!IsValid(MessageText))
	{
		UE_LOG(LogTemp, Warning, TEXT("HUD: MessageText not bound"));
		return;
	}
	MessageText->SetText(Message);
	MessageText->SetVisibility(ESlateVisibility::HitTestInvisible);
	GetWorld()->GetTimerManager().SetTimer(MessageTimerHandle, this, &ULHHUDWidget::HideMessage, 1.5f, false);
}