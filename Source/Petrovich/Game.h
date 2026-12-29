#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "Game.generated.h"

class UCameraComponent; class USpotLightComponent; class UPointLightComponent;
class UStaticMeshComponent; class USkeletalMeshComponent; class UAnimationAsset; class UAudioComponent;
class UPostProcessComponent; class SWidget; class SWidgetSwitcher;

struct FSwing { UStaticMeshComponent* Door; FVector Start, Hinge; float Sign, T; };

UCLASS()
class AHouse : public AActor
{
	GENERATED_BODY()
public:
	AHouse();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	FString Prompt(UPrimitiveComponent* Hit) const;
	void Use(UPrimitiveComponent* Hit, class AHero* Hero);
	void OpenDoorsNear(FVector P);
	void SwingDoor(UStaticMeshComponent* Door);
	void SetBrightness(float Bias);
	UStaticMeshComponent* Box(FVector Pos, FVector Size, FLinearColor Color);
	UStaticMeshComponent* Wall(float X1, float Y1, float X2, float Y2, float Z = 0.f, float Height = 270.f);
	UStaticMeshComponent* Prop(const TCHAR* Name, float Px, float Py, float Z, FVector Size, FLinearColor Color, bool bStretch = false, FRotator Rot = FRotator::ZeroRotator);
	static FVector At(float Px, float Py, float Z = 0.f) { return FVector((Px - 108.f) * 3.f, (Py - 89.f) * 3.f, Z); }
	UStaticMeshComponent* Board(FVector Pos, FVector Size);
	void LeaningSkeleton();
	void BuildGrid();
	FVector NextStep(FVector From, FVector To) const;
	FVector RandomPoint(FVector From) const;
	UPROPERTY() TArray<UStaticMeshComponent*> Doors;
	UPROPERTY() TArray<UStaticMeshComponent*> SkelBoards;
	UPROPERTY() TArray<UStaticMeshComponent*> StairBoards;
	UPROPERTY() TArray<UStaticMeshComponent*> Stairs;
	UPROPERTY() UStaticMeshComponent* Wardrobe;
	UPROPERTY() UStaticMeshComponent* Dresser;
	UPROPERTY() UStaticMeshComponent* Hammer;
	UPROPERTY() UStaticMeshComponent* Key;
	UPROPERTY() TArray<UPointLightComponent*> Lamps;
private:
	TArray<bool> Free;
	TArray<FSwing> Swings; // сами двери держит список компонентов актора
	UPROPERTY() UPostProcessComponent* Post;
	bool bDresserMoved = false;
};

UCLASS()
class AHero : public ACharacter
{
	GENERATED_BODY()
public:
	AHero();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	virtual void SetupPlayerInputComponent(UInputComponent* In) override;
	void Interact();
	void ToggleLight();
	void ToggleCrouch();
	void Say(const FString& Text);
	void Respawn();
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	void OpenMenu();
	void CloseMenu();
	bool bHidden_ = false, bHammer = false, bKey = false, bOver = false;
	int32 Day = 1;
	UPROPERTY() AHouse* House;
	UPROPERTY() UCameraComponent* Cam;
	UPROPERTY() USpotLightComponent* Torch;
private:
	FVector BeforeHide;
	void LoadSettings();
	void SaveSettings();
	void ApplySettings();
	TSharedPtr<SWidget> Menu;
	float Sens = 1.f, Volume = 1.f, Brightness = 0.f;
	int32 Quality = 2;
	bool bFullscreen = true, bStarted = false;
};

UCLASS()
class APetrovich : public AActor
{
	GENERATED_BODY()
public:
	APetrovich();
	virtual void BeginPlay() override;
	virtual void Tick(float Dt) override;
	void Hear(FVector P) { Goal = P; Alert = 8.f; }
	void Reset();
private:
	bool Sees(const class AHero* H) const;
	void Play(UAnimationAsset* A);
	UStaticMeshComponent* Shape(const TCHAR* Type, FLinearColor Color);
	void Build();
	void Dress();
	void MakeBottle();
	UPROPERTY() USceneComponent* Bottle;
	UPROPERTY() TArray<UStaticMeshComponent*> Skin;
	FVector Goal;
	float Alert = 0.f, Grace = 0.f;
	bool bChasing = false;
	UPROPERTY() USkeletalMeshComponent* Body;
	UPROPERTY() UAnimationAsset* Walk;
	UPROPERTY() UAnimationAsset* Idle;
	UPROPERTY() UAnimationAsset* Run;
	UPROPERTY() UAnimationAsset* Current;
	UPROPERTY() UAudioComponent* Music;
};

UCLASS()
class AHorrorGameMode : public AGameModeBase
{
	GENERATED_BODY()
public:
	AHorrorGameMode();
	virtual void StartPlay() override;
};
