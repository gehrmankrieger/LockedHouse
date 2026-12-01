#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "LHHUDWidget.generated.h"

class UInventoryComponent;
class UWeaponComponent;
class ALockedHouseCharacter;
class UVerticalBox;
class UTextBlock;
class UBorder;

UCLASS()
class LOCKEDHOUSE_API ULHHUDWidget : public UUserWidget
{
	GENERATED_BODY()


protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UVerticalBox> KeyList;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> BandageCountText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> AmmoCountText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UBorder> Crosshair;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> LoadedAmmoText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "UI")
	TMap<FGameplayTag, FText> KeyNames;

	virtual void NativeDestruct() override;

	void HideMessage();


public:

	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitInventory(UInventoryComponent* InInventory);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitWeapon(UWeaponComponent* InWeapon);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitCharacter(ALockedHouseCharacter* InCharacter);
private:

	UPROPERTY()
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY()
	TObjectPtr<UWeaponComponent> Weapon;

	UPROPERTY()
	TObjectPtr<ALockedHouseCharacter> Character;

	UPROPERTY()
	FTimerHandle MessageTimerHandle;

	UFUNCTION()
	void RebuildKeyList();

	UFUNCTION()
	void RefreshCounts();

	UFUNCTION()
	void RefreshWeapon();

	UFUNCTION()
	void RefreshCharacter();

	UFUNCTION()
	void HandleInventoryChanged(FGameplayTag Tag, bool bAdded);

	UFUNCTION()
	void HandleSupplyChanged(FGameplayTag ChangedTag, int32 NewCount);
	
	UFUNCTION()
	void HandleAmmoChanged(int32 NewAmmo);

	UFUNCTION()
	void HandleAimChanged(bool bIsAiming);

	UFUNCTION()
	void HandleWeaponMessage(const FText& Message);
};