#include "Game.h"
#include "Animation/AnimSequence.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/InputComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Modules/ModuleManager.h"
#include "Sound/SoundBase.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Petrovich, "Petrovich");

static const int32 GW = 72, GH = 38; // сетка путей, клетка 30 см
static const float GS = 30.f;
static void Sfx(UObject* W, const TCHAR* Name, FVector At)
{
	if (USoundBase* S = LoadObject<USoundBase>(nullptr, *FString::Printf(TEXT("/Game/Art/%s.%s"), Name, Name)))
		UGameplayStatics::PlaySoundAtLocation(W, S, At);
}

AHouse::AHouse()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

UStaticMeshComponent* AHouse::Box(FVector Pos, FVector Size, FLinearColor Color)
{
	UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
	M->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
	M->SetupAttachment(RootComponent);
	M->SetRelativeLocation(Pos);
	M->SetRelativeScale3D(Size / 100.f);
	M->RegisterComponent();
	UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")), this);
	D->SetVectorParameterValue(TEXT("Color"), Color);
	M->SetMaterial(0, D);
	return M;
}

// координаты взяты прямо с вашей картинки (1 пиксель = 3 см)
UStaticMeshComponent* AHouse::Wall(float X1, float Y1, float X2, float Y2, float Z, float Height)
{
	const FVector A = At(X1, Y1), B = At(X2, Y2);
	const FVector Size(FMath::Abs(B.X - A.X) + 16.f, FMath::Abs(B.Y - A.Y) + 16.f, Height);
	return Box((A + B) / 2 + FVector(0, 0, Z + Height / 2), Size, FLinearColor(.09f, .07f, .055f));
}

// невидимый (если есть модель) короб для столкновений плюс сама модель, подогнанная под него
UStaticMeshComponent* AHouse::Prop(const TCHAR* Name, float Px, float Py, float Z, FVector Size, FLinearColor Color, bool bStretch, FRotator Rot)
{
	UStaticMeshComponent* Body = Box(At(Px, Py, Z + Size.Z / 2), Size, Color);
	TArray<FAssetData> Found;
	const FString Path = FString::Printf(TEXT("/Game/Art/Models/%s"), Name);
	FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(*Path), Found, true);
	TArray<UStaticMesh*> Meshes;
	FBox All(ForceInit);
	for (const FAssetData& Data : Found)
		if (UStaticMesh* Mesh = Cast<UStaticMesh>(Data.GetAsset())) { Meshes.Add(Mesh); All += Mesh->GetBoundingBox(); }
	if (!Meshes.Num()) return Body;
	const FVector Local = All.GetSize().ComponentMax(FVector(1.0));
	FVector Real = Rot.RotateVector(Local).GetAbs();
	// сами разворачиваем модель вдоль длинной стороны места
	if (!bStretch && (Size.X - Size.Y) * (Real.X - Real.Y) < 0 && FMath::Abs(Real.X - Real.Y) > 0.2 * Real.GetMax()) { Rot.Yaw += 90.f; Real = Rot.RotateVector(Local).GetAbs(); }
	const FVector Scale = bStretch ? Rot.UnrotateVector(Size).GetAbs() / Local : FVector(FMath::Min3(Size.X / Real.X, Size.Y / Real.Y, Size.Z / Real.Z));
	const double Height = Rot.RotateVector(Local * Scale).GetAbs().Z;
	for (UStaticMesh* Mesh : Meshes)
	{
		UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
		M->SetStaticMesh(Mesh);
		M->SetupAttachment(RootComponent);
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->SetRelativeScale3D(Scale);
		M->SetRelativeRotation(Rot);
		M->SetRelativeLocation(At(Px, Py, Z) + FVector(0, 0, Height / 2) - Rot.RotateVector(All.GetCenter() * Scale));
		M->RegisterComponent();
		M->AttachToComponent(Body, FAttachmentTransformRules::KeepWorldTransform);
	}
	Body->SetVisibility(false);
	return Body;
}

static void Remove(USceneComponent* C)
{
	TArray<USceneComponent*> Kids;
	C->GetChildrenComponents(true, Kids);
	for (USceneComponent* K : Kids) K->DestroyComponent();
	C->DestroyComponent();
}

UStaticMeshComponent* AHouse::Board(FVector Pos, FVector Size)
{
	UStaticMeshComponent* B = Box(Pos, Size, FLinearColor(.2f, .11f, .04f));
	// берём дерево с модели досок, если она импортирована
	TArray<FAssetData> Found;
	FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/Art/Models/planks")), Found, true);
	for (const FAssetData& Data : Found)
		if (UStaticMesh* Mesh = Cast<UStaticMesh>(Data.GetAsset())) { B->SetMaterial(0, Mesh->GetMaterial(0)); break; }
	for (float Side : {-1.f, 1.f}) // гвозди
		for (float Face : {-1.f, 1.f})
		{
			UStaticMeshComponent* Nail = Box(Pos + FVector(Face * (Size.X / 2), Side * (Size.Y / 2 - 6.f), 0), FVector(2, 3, 3), FLinearColor(.02f, .02f, .02f));
			Nail->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Nail->AttachToComponent(B, FAttachmentTransformRules::KeepWorldTransform);
		}
	return B;
}

void AHouse::LeaningSkeleton()
{
	TArray<FAssetData> Found;
	FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/Art/Models/skeleton_sit")), Found, true);
	TArray<UStaticMesh*> Meshes;
	FBox All(ForceInit);
	for (const FAssetData& Data : Found)
		if (UStaticMesh* Mesh = Cast<UStaticMesh>(Data.GetAsset())) { Meshes.Add(Mesh); All += Mesh->GetBoundingBox(); }
	if (!Meshes.Num()) return;
	const float Scale = 90.f / FMath::Max(All.GetSize().Z, 1.0);
	// сидит на полу спиной к стене, лицом к двери (+X)
	const FQuat Turn = FQuat(FRotator(0, -90, 0));
	const FBox Placed = All.TransformBy(FTransform(Turn, FVector::ZeroVector, FVector(Scale)));
	const float WallX = At(665, 127).X + 8.f;
	const FVector Pos(WallX - Placed.Min.X, At(665, 127).Y - Placed.GetCenter().Y, -Placed.Min.Z);
	for (UStaticMesh* Mesh : Meshes)
	{
		UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
		M->SetStaticMesh(Mesh);
		M->SetupAttachment(RootComponent);
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->RegisterComponent();
		M->SetWorldTransform(FTransform(Turn, Pos, FVector(Scale)));
	}
}

void AHouse::BeginPlay()
{
	Super::BeginPlay();
	const FLinearColor Wood(.08f, .04f, .02f), Iron(.04f, .04f, .045f), Black(0, 0, 0);
	Box(At(460, 275, -10), FVector(2200, 1200, 20), FLinearColor(.035f, .025f, .018f));
	Box(At(460, 275, 280), FVector(2200, 1200, 20), Wood * .4f);
	// главный зал
	Wall(180,115, 590,115); Wall(590,115, 590,183); Wall(590,183, 748,183);
	Wall(748,183, 748,250); Wall(748,290, 748,343);
	Wall(180,115, 180,198); Wall(180,261, 180,343);
	Wall(180,343, 228,343); Wall(292,343, 677,343); Wall(740,343, 748,343);
	// комната с сейфом
	Wall(108,137, 180,137); Wall(108,137, 108,307); Wall(148,307, 180,307);
	// проход в пол роста
	Wall(108,307, 108,400); Wall(148,307, 148,370); Wall(148,370, 191,370); Wall(108,400, 191,400);
	Box(At(128, 338, 195), FVector(90, 195, 150), Wood * .5f);
	Box(At(152, 385, 195), FVector(234, 90, 150), Wood * .5f);
	// нижняя комната
	Wall(191,343, 191,370); Wall(191,400, 191,459); Wall(191,459, 741,459); Wall(741,343, 741,459);
	Wall(476,394, 476,459);
	// коридор и комната со скелетом
	Wall(748,250, 775,250); Wall(748,290, 810,290); Wall(775,150, 775,250); Wall(810,110, 810,290);
	Wall(746,110, 810,110); Wall(746,150, 775,150);
	Wall(665,89, 746,89); Wall(665,89, 665,165); Wall(665,165, 746,165); Wall(746,89, 746,110); Wall(746,150, 746,165);

	for (int32 i = 0; i < 10; i++) // лестница
	{
		const float Height = 25.f * (i + 1);
		Stairs.Add(Box(At(401.5f - i * 23.f, 138, Height / 2), FVector(70, 130, Height), Wood));
	}
	UStaticMeshComponent* Model = Prop(TEXT("stairs"), 297.f, 138, 0, FVector(693, 130, 270), Wood, true, FRotator(0, -90, 0));
	Model->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (!Model->IsVisible()) for (UStaticMeshComponent* Step : Stairs) Step->SetVisibility(false);
	else Model->SetVisibility(false);
	Box(At(201, 138, 268), FVector(100, 110, 4), Black); // люк наверху
	for (float Px : {296.f, 452.f, 598.f}) Prop(TEXT("post"), Px, 253, 0, FVector(54, 50, 270), Wood * .7f, true); // столбы
	Box(At(333, 250, 1), FVector(96, 105, 2), Black); // яма
	Wall(315,231, 351,231, 0, 22); Wall(315,269, 351,269, 0, 22); Wall(315,231, 315,269, 0, 22); Wall(351,231, 351,269, 0, 22);

	Prop(TEXT("stove"), 458, 327, 0, FVector(100, 100, 260), FLinearColor(.12f, .11f, .1f)); // печь
	Prop(TEXT("crate"), 564, 141, 0, FVector(140, 145, 100), Wood);
	Wardrobe = Prop(TEXT("wardrobe"), 705, 202, 0, FVector(250, 100, 230), Wood * .6f);
	Prop(TEXT("nightstand"), 677, 153, 0, FVector(70, 65, 75), Wood);
	Prop(TEXT("nightstand"), 507, 440, 0, FVector(150, 110, 80), Wood);
	LeaningSkeleton();
	Prop(TEXT("safe"), 130, 156, 0, FVector(120, 110, 130), Iron);
	Prop(TEXT("carpet"), 147, 235, 0, FVector(130, 150, 3), FLinearColor(.3f, .12f, .01f), true)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Prop(TEXT("coatrack"), 145, 288, 0, FVector(200, 90, 190), Wood)->SetCollisionEnabled(ECollisionEnabled::NoCollision); // вешалки
	for (int32 i = 0; i < 6; i++) Prop(TEXT("shelves"), 217.f + i * 46.4f, 432, 0, FVector(139, 155, 200), Wood, true); // стеллаж
	for (float Z : {61.f, 109.f, 155.f})
		for (float Px = 205.f; Px < 462.f; Px += 22.f) Prop(TEXT("pickle-jar"), Px, 420, Z, FVector(30, 30, 40), FLinearColor(.05f, .15f, .02f));
	Prop(TEXT("bucket"), 553, 437, 0, FVector(65, 65, 55), FLinearColor(.02f, .04f, .25f));
	for (int32 i = 0; i < 3; i++) Prop(TEXT("firewood"), 662.f + i * 27.f, 443, 0, FVector(80, 85, 80), Wood); // дрова
	Box(At(356, 338, 120), FVector(125, 30, 6), Wood); // полки
	for (float Py : {336.f, 350.f}) Box(At(571, Py, 120), FVector(125, 25, 6), Wood);

	// предметы
	const TArray<FVector> Spots = {{564,141,102}, {507,440,82}, {130,156,132}, {700,440,75}};
	const FVector Item = Spots[FMath::RandRange(0, Spots.Num() - 1)];
	Hammer = Prop(TEXT("hammer"), Item.X, Item.Y, Item.Z, FVector(45, 25, 12), FLinearColor(.5f, .25f, .08f));
	Key = Prop(TEXT("keys"), 677, 153, 77, FVector(22, 14, 6), FLinearColor(1.f, .7f, .1f));
	for (int32 i = 0; i < 3; i++)
	{
		const float Z = 60.f + i * 60.f;
		// дверь в комнату скелета: ровно между боковыми стенами коридора
		SkelBoards.Add(Board(FVector(At(746, 130).X + 11.f, At(746, 130).Y, Z), FVector(6, 128, 18))); // концы лежат на стенах
		// лестница: от стены до крайней стойки перил
		const float WallY = At(415, 115).Y + 8.f, RailY = At(415, 138).Y + 65.f;
		StairBoards.Add(Board(FVector(At(415, 138).X, (WallY + RailY) / 2, Z), FVector(6, RailY - WallY + 4.f, 18)));
	}
	// стойки, к которым прибиты доски на лестнице, чтобы они не висели в воздухе
	{
		const float X = At(415, 138).X - 8.f, WallY = At(415, 115).Y + 8.f, RailY = At(415, 138).Y + 65.f;
		for (float Y : {WallY + 6.f, RailY - 6.f})
		{
			Board(FVector(X, Y, 100), FVector(10, 12, 200));
		}
	}
	BuildGrid(); // до дверей: сквозь них дед проходит, открывая
	Dresser = Prop(TEXT("commode"), 190, 229.5f, 0, FVector(55, 190, 130), Wood, true, FRotator(0, -90, 0));
	BuildGrid();
	for (float Px : {260.f, 708.5f}) Doors.Add(Prop(TEXT("door"), Px, 343, 0, FVector(188, 14, 230), Wood * .8f, true));

	for (FVector L : {FVector(250,230,250), FVector(540,230,250), FVector(330,375,250), FVector(660,375,250), FVector(145,200,250), FVector(705,120,230), FVector(437,305,70)})
	{
		UPointLightComponent* Lamp = NewObject<UPointLightComponent>(this);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetupAttachment(RootComponent);
		Lamp->SetRelativeLocation(At(L.X, L.Y, L.Z));
		Lamp->SetIntensityUnits(ELightUnits::Candelas);
		Lamp->SetAttenuationRadius(550.f);
		Lamp->SetLightColor(L.Z < 100 ? FLinearColor(1.f, .2f, .03f) : FLinearColor(1.f, .55f, .25f));
		Lamp->SetVolumetricScatteringIntensity(3.f);
		Lamp->RegisterComponent();
		Lamps.Add(Lamp);
	}
	UExponentialHeightFogComponent* Fog = NewObject<UExponentialHeightFogComponent>(this);
	Fog->SetupAttachment(RootComponent);
	Fog->RegisterComponent();
	Fog->SetFogDensity(.05f);
	Fog->SetFogInscatteringColor(FLinearColor(.002f,.003f,.005f));
	Fog->SetVolumetricFog(true);

	UPostProcessComponent* PP = NewObject<UPostProcessComponent>(this);
	Post = PP;
	PP->SetupAttachment(RootComponent);
	PP->bUnbound = true;
	FPostProcessSettings& S = PP->Settings;
	S.bOverride_AutoExposureMinBrightness = S.bOverride_AutoExposureMaxBrightness = true;
	S.AutoExposureMinBrightness = S.AutoExposureMaxBrightness = 1.f;
	S.bOverride_VignetteIntensity = true; S.VignetteIntensity = 1.f;
	S.bOverride_FilmGrainIntensity = true; S.FilmGrainIntensity = .5f;
	S.bOverride_SceneFringeIntensity = true; S.SceneFringeIntensity = 1.5f;
	S.bOverride_ColorSaturation = true; S.ColorSaturation = FVector4(.7f,.7f,.7f,1.f);
	PP->RegisterComponent();
}

void AHouse::Tick(float Dt)
{
	Super::Tick(Dt);
	for (FSwing& S : Swings)
	{
		if (S.T >= 1.f) continue;
		S.T = FMath::Min(S.T + Dt / 1.1f, 1.f);
		const FRotator R(0, S.Sign * 100.f * FMath::SmoothStep(0.f, 1.f, S.T), 0);
		S.Door->SetRelativeLocationAndRotation(S.Hinge + R.RotateVector(S.Start - S.Hinge), R);
	}
	const float T = GetWorld()->GetTimeSeconds();
	for (int32 i = 0; i < Lamps.Num(); i++)
	{
		const float N = FMath::PerlinNoise1D(T * 3.f + i * 17.f);
		Lamps[i]->SetIntensity(N < -.35f ? .2f : 5.f + N * 2.f); // мерцание и провалы
	}
}

void AHouse::BuildGrid()
{
	Free.Init(false, GW * GH);
	FCollisionQueryParams Q;
	for (UStaticMeshComponent* D : Doors) Q.AddIgnoredComponent(D);
	TArray<AActor*> Pawns;
	UGameplayStatics::GetAllActorsOfClass(this, APawn::StaticClass(), Pawns);
	Q.AddIgnoredActors(Pawns);
	for (int32 i = 0; i < GW * GH; i++)
	{
		const FVector P((i % GW) * GS, (i / GW) * GS, 90.f);
		Free[i] = !GetWorld()->OverlapBlockingTestByChannel(P, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeCapsule(28.f, 80.f), Q);
	}
}

static int32 CellIndex(FVector P)
{
	return FMath::Clamp(FMath::RoundToInt(P.Y / GS), 0, GH - 1) * GW + FMath::Clamp(FMath::RoundToInt(P.X / GS), 0, GW - 1);
}

FVector AHouse::NextStep(FVector From, FVector To) const
{
	const int32 Start = CellIndex(From), End = CellIndex(To);
	TArray<int32> Queue = {End};
	TBitArray<> Seen(false, GW * GH);
	Seen[End] = true;
	for (int32 i = 0; i < Queue.Num(); i++)
	{
		const int32 C = Queue[i];
		for (int32 D : {1, -1, GW, -GW})
		{
			const int32 N = C + D;
			if (N < 0 || N >= GW * GH || Seen[N] || (FMath::Abs(D) == 1 && N / GW != C / GW)) continue;
			if (N == Start) return FVector((C % GW) * GS, (C / GW) * GS, 0);
			if (!Free[N]) continue;
			Seen[N] = true;
			Queue.Add(N);
		}
	}
	return Start == End ? FVector(To.X, To.Y, 0) : From;
}

FVector AHouse::RandomPoint(FVector From) const
{
	for (int32 Try = 0; Try < 30; Try++)
	{
		const int32 i = FMath::RandRange(0, GW * GH - 1);
		const FVector P((i % GW) * GS, (i / GW) * GS, 0);
		if (Free[i] && !NextStep(From, P).Equals(From)) return P;
	}
	return From;
}

FString AHouse::Prompt(UPrimitiveComponent* Hit) const
{
	if (!Hit) return FString();
	if (Hit == Hammer) return TEXT("[E] Взять молоток");
	if (Hit == Key) return TEXT("[E] Взять ключ");
	if (Hit == Wardrobe) return TEXT("[E] Спрятаться в шкаф");
	if (Hit == Dresser && !bDresserMoved) return TEXT("[E] Отодвинуть комод");
	if (Doors.Contains(Hit)) return TEXT("[E] Открыть дверь");
	if (SkelBoards.Contains(Hit)) return TEXT("[E] Оторвать доску");
	if (StairBoards.Contains(Hit) || Stairs.Contains(Hit)) return TEXT("[E] Лестница наверх");
	return FString();
}

void AHouse::OpenDoorsNear(FVector P)
{
	for (int32 i = Doors.Num() - 1; i >= 0; i--)
		if (FVector::Dist2D(Doors[i]->GetComponentLocation(), P) < 130.f)
		{
			Sfx(this, TEXT("dopen"), P);
			SwingDoor(Doors[i]);
		}
}

// дверь поворачивается на петлях (край у боковой стены) внутрь нижней комнаты
void AHouse::SwingDoor(UStaticMeshComponent* Door)
{
	const FVector Start = Door->GetRelativeLocation();
	const float Sign = Start.X < At(500, 0).X ? 1.f : -1.f;
	Door->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Swings.Add({Door, Start, Start - FVector(Sign * 88.f, 0, 0), Sign, 0.f});
	Doors.Remove(Door);
}

void AHouse::SetBrightness(float Bias)
{
	if (!Post) return;
	Post->Settings.bOverride_AutoExposureBias = true;
	Post->Settings.AutoExposureBias = Bias;
}

void AHouse::Use(UPrimitiveComponent* Hit, AHero* Hero)
{
	APetrovich* Pet = Cast<APetrovich>(UGameplayStatics::GetActorOfClass(this, APetrovich::StaticClass()));
	const FVector P = Hero->GetActorLocation();
	UStaticMeshComponent* M = Cast<UStaticMeshComponent>(Hit);
	auto Noise = [&]() { if (Pet) Pet->Hear(P); };
	if (M == Hammer) { Hero->bHammer = true; Remove(Hammer); Hammer = nullptr; }
	else if (M == Key) { Hero->bKey = true; Remove(Key); Key = nullptr; }
	else if (M == Dresser && !bDresserMoved)
	{
		bDresserMoved = true;
		Dresser->AddRelativeLocation(FVector(0, -200, 0));
		Sfx(this, TEXT("ward"), P);
		BuildGrid();
		Noise();
	}
	else if (Doors.Contains(M)) { SwingDoor(M); Sfx(this, TEXT("dopen"), P); Noise(); }
	else if (SkelBoards.Contains(M) || StairBoards.Contains(M) || Stairs.Contains(M))
	{
		TArray<UStaticMeshComponent*>& Boards = SkelBoards.Contains(M) ? SkelBoards : StairBoards;
		if (Boards.Num())
		{
			if (!Hero->bHammer) { Hero->Say(TEXT("Заколочено. Нужен молоток")); return; }
			Remove(Boards.Pop());
			Sfx(this, TEXT("dclose"), P);
			BuildGrid();
			Noise();
		}
		else if (!Hero->bKey) Hero->Say(TEXT("Люк наверху заперт. Нужен ключ"));
		else { Hero->bOver = true; Hero->Say(TEXT("ПОБЕДА! Ты выбрался из подвала")); }
	}
}

AHero::AHero()
{
	PrimaryActorTick.bCanEverTick = true;
	Cam = CreateDefaultSubobject<UCameraComponent>(TEXT("Cam"));
	Cam->SetupAttachment(GetCapsuleComponent());
	Cam->SetRelativeLocation(FVector(0,0,60));
	Cam->bUsePawnControlRotation = true;
	Torch = CreateDefaultSubobject<USpotLightComponent>(TEXT("Torch"));
	Torch->SetupAttachment(Cam);
	Torch->SetRelativeLocation(FVector(10,15,-15));
	Torch->IntensityUnits = ELightUnits::Candelas;
	Torch->Intensity = 40.f;
	Torch->AttenuationRadius = 1200.f;
	Torch->InnerConeAngle = 10.f;
	Torch->OuterConeAngle = 28.f;
	Torch->VolumetricScatteringIntensity = 2.f;
	GetCharacterMovement()->MaxWalkSpeed = 260.f;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 140.f;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
}

void AHero::ToggleCrouch() { if (bIsCrouched) UnCrouch(); else Crouch(); }

void AHero::BeginPlay()
{
	Super::BeginPlay();
	Respawn();
	if (APlayerController* PC = Cast<APlayerController>(GetController())) PC->SetInputMode(FInputModeGameOnly());
}

void AHero::Respawn()
{
	bHidden_ = false;
	SetActorEnableCollision(true);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	UnCrouch();
	SetActorLocation(AHouse::At(450, 175, 90));
	if (Controller) Controller->SetControlRotation(FRotator(0,180,0));
	Say(FString::Printf(TEXT("День %d из 5. Выберись из подвала. C - присесть"), Day));
}

void AHero::Say(const FString& Text) { GEngine->AddOnScreenDebugMessage(1, 4.f, FColor(200,190,170), Text); }
void AHero::ToggleLight() { Torch->ToggleVisibility(); }

void AHero::SetupPlayerInputComponent(UInputComponent* In)
{
	In->BindKey(EKeys::E, IE_Pressed, this, &AHero::Interact);
	In->BindKey(EKeys::C, IE_Pressed, this, &AHero::ToggleCrouch);
	In->BindKey(EKeys::F, IE_Pressed, this, &AHero::ToggleLight);
	for (FKey K : {EKeys::M, EKeys::P, EKeys::Tab, EKeys::Escape}) In->BindKey(K, IE_Pressed, this, &AHero::OpenMenu);
}

void AHero::Interact()
{
	if (bOver || !House) return;
	if (bHidden_)
	{
		bHidden_ = false;
		SetActorLocation(BeforeHide);
		SetActorEnableCollision(true);
		GetCharacterMovement()->SetMovementMode(MOVE_Walking);
		return;
	}
	FHitResult H;
	const FVector A = Cam->GetComponentLocation();
	FCollisionQueryParams Q; Q.AddIgnoredActor(this);
	if (!GetWorld()->LineTraceSingleByChannel(H, A, A + Cam->GetForwardVector() * 220.f, ECC_Visibility, Q)) return;
	if (H.GetComponent() == House->Wardrobe)
	{
		bHidden_ = true;
		BeforeHide = GetActorLocation();
		GetCharacterMovement()->DisableMovement();
		SetActorEnableCollision(false);
		SetActorLocation(H.GetComponent()->GetComponentLocation() + FVector(0,0,-15));
		Torch->SetVisibility(false);
		Sfx(this, TEXT("ward"), BeforeHide);
		return;
	}
	House->Use(H.GetComponent(), this);
}

void AHero::Tick(float Dt)
{
	Super::Tick(Dt);
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !House) return;
	float X = 0, Y = 0;
	PC->GetInputMouseDelta(X, Y);
	AddControllerYawInput(X * Sens);
	AddControllerPitchInput(-Y * Sens);
	auto Down = [PC](FKey K) { return PC->IsInputKeyDown(K) ? 1.f : 0.f; };
	if (bOver) return;
	AddMovementInput(GetActorForwardVector(), Down(EKeys::W) - Down(EKeys::S));
	AddMovementInput(GetActorRightVector(), Down(EKeys::D) - Down(EKeys::A));
	GetCharacterMovement()->MaxWalkSpeed = Down(EKeys::LeftShift) > 0 ? 400.f : 260.f;
	FHitResult H;
	const FVector A = Cam->GetComponentLocation();
	FCollisionQueryParams Q; Q.AddIgnoredActor(this);
	GetWorld()->LineTraceSingleByChannel(H, A, A + Cam->GetForwardVector() * 220.f, ECC_Visibility, Q);
	GEngine->AddOnScreenDebugMessage(2, .1f, FColor::White, bHidden_ ? FString(TEXT("[E] Вылезти")) : House->Prompt(H.GetComponent()));
}

APetrovich::APetrovich()
{
	PrimaryActorTick.bCanEverTick = true;
	Body = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Body"));
	RootComponent = Body;
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APetrovich::BeginPlay()
{
	Super::BeginPlay();
	// ищем импортированные ассеты по всей папке, а не только по точному имени
	TArray<FAssetData> Found;
	FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/Art")), Found, true);
	USkeletalMesh* Mesh = nullptr;
	for (const FAssetData& Data : Found)
	{
		const FString Path = Data.GetObjectPathString();
		if (!Path.Contains(TEXT("Pet")) && !Path.Contains(TEXT("/A_"))) continue;
		UObject* Obj = Data.GetAsset();
		if (USkeletalMesh* M = Cast<USkeletalMesh>(Obj)) Mesh = M;
		else if (UAnimSequence* A = Cast<UAnimSequence>(Obj))
		{
			if (Path.Contains(TEXT("Walk"))) Walk = A;
			else if (Path.Contains(TEXT("Idle"))) Idle = A;
			else if (Path.Contains(TEXT("Run"))) Run = A;
		}
	}
	if (Mesh)
	{
		// манекен только двигается (невидимый), на его кости надет дед
		Body->SetSkeletalMesh(Mesh);
		Body->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
		Body->SetVisibility(false);
	}
	Build();
	MakeBottle();
	if (USoundBase* C = LoadObject<USoundBase>(nullptr, TEXT("/Game/Art/chase.chase")))
	{
		Music = UGameplayStatics::CreateSound2D(this, C, 1.f, 1.f, 0.f, nullptr, false, false);
	}
	Reset();
}

// суставы деда
enum { jHips, jChest, jHead, jLArm, jLElbow, jLHand, jRArm, jRElbow, jRHand, jLLeg, jLKnee, jLFoot, jRLeg, jRKnee, jRFoot, jCount };
struct FLimb { int32 A, B; float Radius; int32 Color; };
static const FLimb Limbs[] = {
	{jHips, jChest, 17, 0}, {jChest, jHead, 16, 0},
	{jChest, jLArm, 10, 0}, {jLArm, jLElbow, 8, 0}, {jLElbow, jLHand, 7, 0},
	{jChest, jRArm, 10, 0}, {jRArm, jRElbow, 8, 0}, {jRElbow, jRHand, 7, 0},
	{jHips, jLLeg, 12, 1}, {jLLeg, jLKnee, 10, 1}, {jLKnee, jLFoot, 9, 2},
	{jHips, jRLeg, 12, 1}, {jRLeg, jRKnee, 10, 1}, {jRKnee, jRFoot, 9, 2} };

UStaticMeshComponent* APetrovich::Shape(const TCHAR* Type, FLinearColor Color)
{
	UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
	M->SetMobility(EComponentMobility::Movable);
	M->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"), Type, Type)));
	M->SetupAttachment(RootComponent);
	M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	M->RegisterComponent();
	UMaterialInstanceDynamic* D = UMaterialInstanceDynamic::Create(LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial")), this);
	D->SetVectorParameterValue(TEXT("Color"), Color);
	M->SetMaterial(0, D);
	Skin.Add(M);
	return M;
}

void APetrovich::Build()
{
	const FLinearColor Coat(.035f,.045f,.02f), Pants(.015f,.018f,.035f), Boot(.008f,.006f,.005f),
		Flesh(.45f,.2f,.13f), Nose(.45f,.04f,.03f), Beard(.3f,.29f,.27f), Fur(.06f,.035f,.02f);
	const FLinearColor Cloth[] = {Coat, Pants, Boot};
	for (const FLimb& L : Limbs) { Shape(TEXT("Cylinder"), Cloth[L.Color]); Shape(TEXT("Sphere"), Cloth[L.Color]); }
	// порядок важен, см. Dress()
	for (FLinearColor C : {Coat, Flesh, Beard, Beard, Beard, Nose, FLinearColor(.9f,.85f,.6f), FLinearColor(.9f,.85f,.6f), Fur, Fur, Fur, Flesh, Flesh, Boot, Boot})
		Shape(TEXT("Sphere"), C);
}

void APetrovich::Dress()
{
	static const TCHAR* Names[jCount] = { TEXT("Hips"), TEXT("Spine2"), TEXT("Head"),
		TEXT("LeftArm"), TEXT("LeftForeArm"), TEXT("LeftHand"), TEXT("RightArm"), TEXT("RightForeArm"), TEXT("RightHand"),
		TEXT("LeftUpLeg"), TEXT("LeftLeg"), TEXT("LeftFoot"), TEXT("RightUpLeg"), TEXT("RightLeg"), TEXT("RightFoot") };
	const FVector Root = GetActorLocation(), Up(0, 0, 1);
	const FVector F = FRotator(0, GetActorRotation().Yaw + 90.f, 0).Vector();
	const FVector R = FVector::CrossProduct(Up, F);

	FVector J[jCount];
	int32 Got = 0;
	for (int32 n = 0; n < jCount; n++)
		for (int32 b = 0; b < Body->GetNumBones(); b++)
			if (Body->GetBoneName(b).ToString().EndsWith(Names[n])) { J[n] = Body->GetBoneLocation(Body->GetBoneName(b)); Got++; break; }

	const float HeadHeight = Got == jCount ? J[jHead].Z - Root.Z : 0.f;
	if (HeadHeight > 100.f && HeadHeight < 220.f)
	{
		// убираем смещение из анимации, чтобы дед не уезжал и не прыгал назад
		const FVector Drift(J[jHips].X - Root.X, J[jHips].Y - Root.Y, 0);
		for (FVector& P : J) P -= Drift;
	}
	else
	{
		// скелета нет: своя походка
		const float Speed = Grace > 0 ? 0.f : (bChasing ? 9.f : 4.f);
		const float Swing = FMath::Sin(GetWorld()->GetTimeSeconds() * Speed) * (Speed > 0 ? (bChasing ? 30.f : 18.f) : 0.f);
		auto At3 = [&](float Side, float Fwd, float Z) { return Root + R * Side + F * Fwd + Up * Z; };
		J[jHips] = At3(0, 0, 90); J[jChest] = At3(0, 5, 135); J[jHead] = At3(0, 9, 158);
		for (int32 s = 0; s < 2; s++)
		{
			const float Side = s ? 1.f : -1.f, W = s ? -Swing : Swing;
			const int32 Arm = s ? jRArm : jLArm, Leg = s ? jRLeg : jLLeg;
			J[Arm] = At3(Side * 22, 5, 140); J[Arm + 1] = At3(Side * 28, -W * .5f, 112); J[Arm + 2] = At3(Side * 30, -W + 8, 88);
			J[Leg] = At3(Side * 11, 0, 86); J[Leg + 1] = At3(Side * 12, W * .5f + 4, 48); J[Leg + 2] = At3(Side * 12, W, 8);
		}
	}

	int32 i = 0;
	auto Put = [&](FVector Pos, FVector Size, FQuat Q) { Skin[i++]->SetWorldTransform(FTransform(Q, Pos, Size / 100.f)); };
	for (const FLimb& L : Limbs)
	{
		const FVector D = J[L.B] - J[L.A];
		Put((J[L.A] + J[L.B]) / 2, FVector(L.Radius * 2, L.Radius * 2, D.Size()), FRotationMatrix::MakeFromZ(D).ToQuat());
		Put(J[L.B], FVector(L.Radius * 2), FQuat::Identity);
	}
	const FQuat Q = FRotationMatrix::MakeFromXZ(F, Up).ToQuat();
	const FVector H = J[jHead] + Up * 10.f;
	Put(FMath::Lerp(J[jHips], J[jChest], .35f) + F * 8, FVector(36, 40, 34), Q); // пузо
	Put(H, FVector(23, 22, 27), Q);                              // голова
	Put(H + F * 8 - Up * 12, FVector(16, 20, 24), Q);            // борода
	Put(H + F * 11 - Up * 5 - R * 5, FVector(7, 13, 5), Q);      // усы
	Put(H + F * 11 - Up * 5 + R * 5, FVector(7, 13, 5), Q);
	Put(H + F * 12, FVector(7, 6, 7), Q);                        // красный нос
	Put(H + F * 10.5f + Up * 4 - R * 4.5f, FVector(2.5f), Q);    // глаза
	Put(H + F * 10.5f + Up * 4 + R * 4.5f, FVector(2.5f), Q);
	Put(H + Up * 13 - F, FVector(28, 28, 17), Q);                // ушанка
	Put(H - R * 13 + Up * 2, FVector(10, 6, 20), Q);
	Put(H + R * 13 + Up * 2, FVector(10, 6, 20), Q);
	Put(J[jLHand], FVector(10, 9, 12), Q);                       // кисти
	Put(J[jRHand], FVector(10, 9, 12), Q);
	Put(J[jLFoot] + F * 7 - Up * 3, FVector(27, 15, 12), Q);     // сапоги
	Put(J[jRFoot] + F * 7 - Up * 3, FVector(27, 15, 12), Q);
	if (Bottle) Bottle->SetWorldLocationAndRotation(J[jRHand] + F * 6, Q); // бутылка
}

void APetrovich::MakeBottle()
{
	TArray<FAssetData> Found;
	FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByPath(FName(TEXT("/Game/Art/Models/rsvodka")), Found, true);
	TArray<UStaticMesh*> Meshes;
	FBox All(ForceInit);
	for (const FAssetData& Data : Found)
		if (UStaticMesh* Mesh = Cast<UStaticMesh>(Data.GetAsset())) { Meshes.Add(Mesh); All += Mesh->GetBoundingBox(); }
	if (!Meshes.Num()) { UE_LOG(LogTemp, Error, TEXT("Бутылка не импортирована: /Game/Art/Models/rsvodka")); return; }
	Bottle = NewObject<USceneComponent>(this);
	Bottle->SetupAttachment(RootComponent);
	Bottle->RegisterComponent();
	const float Scale = 30.f / FMath::Max(All.GetSize().Z, 1.0); // высота 30 см
	const FVector Grip(All.GetCenter().X, All.GetCenter().Y, All.Min.Z + All.GetSize().Z * .4f); // где держит рука
	for (UStaticMesh* Mesh : Meshes)
	{
		UStaticMeshComponent* M = NewObject<UStaticMeshComponent>(this);
		M->SetStaticMesh(Mesh);
		M->SetupAttachment(Bottle);
		M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		M->SetRelativeScale3D(FVector(Scale));
		M->SetRelativeLocation(-Grip * Scale);
		M->RegisterComponent();
	}
}

void APetrovich::Reset()
{
	SetActorLocation(AHouse::At(600, 375));
	Current = nullptr;
	Goal = GetActorLocation();
	Alert = 0; Grace = 8.f; bChasing = false;
	if (Music) Music->Stop();
}

void APetrovich::Play(UAnimationAsset* A)
{
	if (A && A != Current) { Current = A; Body->PlayAnimation(A, true); }
}

bool APetrovich::Sees(const AHero* H) const
{
	if (H->bHidden_) return false;
	const FVector Eye = GetActorLocation() + FVector(0,0,160);
	const FVector To = H->Cam->GetComponentLocation() - Eye;
	const float Range = H->Torch->IsVisible() ? 1000.f : 500.f;
	const FVector Forward = FRotator(0, GetActorRotation().Yaw + 90.f, 0).Vector();
	if (To.Size() > Range || (To.Size() > 200.f && FVector::DotProduct(Forward, To.GetSafeNormal2D()) < .3f)) return false;
	FHitResult Hit;
	FCollisionQueryParams Q; Q.AddIgnoredActor(this);
	return !GetWorld()->LineTraceSingleByChannel(Hit, Eye, Eye + To, ECC_Visibility, Q) || Hit.GetActor() == H;
}

void APetrovich::Tick(float Dt)
{
	Super::Tick(Dt);
	AHero* H = Cast<AHero>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!H || !H->House || H->bOver) { if (Music) Music->Stop(); Dress(); return; }
	if (Grace > 0) { Grace -= Dt; Play(Idle); Dress(); return; }
	const bool bSee = Sees(H);
	if (bSee) { Goal = H->GetActorLocation(); Alert = 5.f; }
	Alert -= Dt;
	bChasing = bSee || (bChasing && Alert > 0);
	if (Music)
	{
		if (bChasing && !Music->IsPlaying()) Music->Play();
		else if (!bChasing && Music->IsPlaying()) Music->FadeOut(2.f, 0.f);
	}
	const FVector P = GetActorLocation();
	if (!bSee && FVector::Dist2D(P, Goal) < 50.f) Goal = H->House->RandomPoint(P);
	FVector Next = H->House->NextStep(P, Goal);
	if (Next.Equals(P) && !bChasing) Goal = H->House->RandomPoint(P);
	Next.Z = 0;
	const FVector Step = FMath::VInterpConstantTo(P, Next, Dt, bChasing ? 310.f : 100.f);
	if (!(Step - P).IsNearlyZero()) SetActorRotation(FRotator(0, (Step - P).Rotation().Yaw - 90.f, 0));
	SetActorLocation(Step);
	Play(bChasing || !Walk ? Run : Walk);
	Body->SetPlayRate(bChasing || Walk ? 1.f : .4f);
	H->House->OpenDoorsNear(Step);
	Dress();
	FHitResult Between;
	FCollisionQueryParams Ignore; Ignore.AddIgnoredActor(this); Ignore.AddIgnoredActor(H);
	if (!H->bHidden_ && !H->bIsCrouched && FVector::Dist2D(Step, H->GetActorLocation()) < 90.f
		&& !GetWorld()->LineTraceSingleByChannel(Between, Step + FVector(0,0,90), H->GetActorLocation(), ECC_Visibility, Ignore))
	{
		if (++H->Day > 5) { H->bOver = true; H->Say(TEXT("Петрович поймал тебя. Дней не осталось")); }
		else { H->Respawn(); Reset(); }
	}
}

AHorrorGameMode::AHorrorGameMode() { DefaultPawnClass = AHero::StaticClass(); }

void AHorrorGameMode::StartPlay()
{
	Super::StartPlay();
	AHouse* House = GetWorld()->SpawnActor<AHouse>();
	GetWorld()->SpawnActor<APetrovich>();
	if (AHero* H = Cast<AHero>(UGameplayStatics::GetPlayerPawn(this, 0))) { H->House = House; H->Respawn(); H->OpenMenu(); }
}
