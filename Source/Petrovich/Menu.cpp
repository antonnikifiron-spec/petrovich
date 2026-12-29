#include "Game.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "GameFramework/GameUserSettings.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/App.h"
#include "Misc/ConfigCacheIni.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

static const TCHAR* Section = TEXT("Petrovich");

static TSharedRef<STextBlock> Label(const FString& Text, int32 Size = 18)
{
	return SNew(STextBlock).Text(FText::FromString(Text)).Font(FCoreStyle::GetDefaultFontStyle("Bold", Size)).Justification(ETextJustify::Center);
}

static TSharedRef<SWidget> Button(const FString& Text, TFunction<void()> Click)
{
	return SNew(SButton).HAlign(HAlign_Center).ContentPadding(FMargin(20, 10))
		.OnClicked_Lambda([Click]() { Click(); return FReply::Handled(); })
		[ SNew(STextBlock).Text(FText::FromString(Text)).Font(FCoreStyle::GetDefaultFontStyle("Bold", 18)).ColorAndOpacity(FLinearColor::Black) ];
}

static void Row(const TSharedRef<SVerticalBox>& Box, const TSharedRef<SWidget>& W)
{
	Box->AddSlot().AutoHeight().Padding(0, 6)[ W ];
}

void AHero::LoadSettings()
{
	GConfig->GetFloat(Section, TEXT("Sens"), Sens, GGameUserSettingsIni);
	GConfig->GetFloat(Section, TEXT("Volume"), Volume, GGameUserSettingsIni);
	GConfig->GetFloat(Section, TEXT("Brightness"), Brightness, GGameUserSettingsIni);
	GConfig->GetInt(Section, TEXT("Quality"), Quality, GGameUserSettingsIni);
	GConfig->GetBool(Section, TEXT("Fullscreen"), bFullscreen, GGameUserSettingsIni);
}

void AHero::SaveSettings()
{
	GConfig->SetFloat(Section, TEXT("Sens"), Sens, GGameUserSettingsIni);
	GConfig->SetFloat(Section, TEXT("Volume"), Volume, GGameUserSettingsIni);
	GConfig->SetFloat(Section, TEXT("Brightness"), Brightness, GGameUserSettingsIni);
	GConfig->SetInt(Section, TEXT("Quality"), Quality, GGameUserSettingsIni);
	GConfig->SetBool(Section, TEXT("Fullscreen"), bFullscreen, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

void AHero::ApplySettings()
{
	FApp::SetVolumeMultiplier(Volume);
	if (House) House->SetBrightness(Brightness);
	if (UGameUserSettings* U = GEngine->GetGameUserSettings())
	{
		U->SetOverallScalabilityLevel(Quality);
		U->ApplyNonResolutionSettings();
		if (!GIsEditor) // в редакторе окном управляет сам редактор
		{
			U->SetFullscreenMode(bFullscreen ? EWindowMode::WindowedFullscreen : EWindowMode::Windowed);
			U->ApplyResolutionSettings(false);
		}
	}
}

void AHero::OpenMenu()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (Menu.IsValid() || !PC || !GEngine->GameViewport) return;
	LoadSettings();
	ApplySettings();

	TSharedRef<SWidgetSwitcher> Pages = SNew(SWidgetSwitcher);
	TWeakPtr<SWidgetSwitcher> Weak = Pages;
	TSharedRef<SVerticalBox> Main = SNew(SVerticalBox), Options = SNew(SVerticalBox);

	Row(Main, Label(TEXT("ПЕТРОВИЧ"), 48));
	Row(Main, Button(bStarted ? TEXT("Продолжить") : TEXT("Играть"), [this]() { CloseMenu(); }));
	Row(Main, Button(TEXT("Настройки"), [Weak]() { if (auto P = Weak.Pin()) P->SetActiveWidgetIndex(1); }));
	Row(Main, Button(TEXT("Начать заново"), [this]() { CloseMenu(); UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this))); }));
	Row(Main, Button(TEXT("Выход"), [this]() { UKismetSystemLibrary::QuitGame(this, Cast<APlayerController>(GetController()), EQuitPreference::Quit, false); }));

	auto Slider = [&](const FString& Name, float* Value, float Min, float Max)
	{
		Row(Options, Label(Name));
		Row(Options, SNew(SSlider).Value((*Value - Min) / (Max - Min))
			.OnValueChanged_Lambda([this, Value, Min, Max](float V) { *Value = FMath::Lerp(Min, Max, V); FApp::SetVolumeMultiplier(Volume); if (House) House->SetBrightness(Brightness); })
			.OnMouseCaptureEnd_Lambda([this]() { SaveSettings(); }));
	};
	Row(Options, Label(TEXT("НАСТРОЙКИ"), 32));
	Slider(TEXT("Чувствительность мыши"), &Sens, .2f, 3.f);
	Slider(TEXT("Громкость"), &Volume, 0.f, 1.f);
	Slider(TEXT("Яркость"), &Brightness, -1.5f, 2.f);

	static const TCHAR* Names[] = { TEXT("низкая"), TEXT("средняя"), TEXT("высокая"), TEXT("эпическая") };
	TSharedRef<STextBlock> QualityText = Label(TEXT(""));
	QualityText->SetText(TAttribute<FText>::CreateLambda([this]() { return FText::FromString(FString::Printf(TEXT("Графика: %s"), Names[FMath::Clamp(Quality, 0, 3)])); }));
	Row(Options, QualityText);
	Row(Options, Button(TEXT("Сменить качество"), [this]() { Quality = (Quality + 1) % 4; ApplySettings(); SaveSettings(); }));
	Row(Options, SNew(SCheckBox)
		.IsChecked(bFullscreen ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
		.OnCheckStateChanged_Lambda([this](ECheckBoxState S) { bFullscreen = S == ECheckBoxState::Checked; ApplySettings(); SaveSettings(); })
		[ Label(TEXT("Полный экран (в собранной игре)")) ]);
	Row(Options, Button(TEXT("Назад"), [this, Weak]() { SaveSettings(); if (auto P = Weak.Pin()) P->SetActiveWidgetIndex(0); }));

	Pages->AddSlot()[ Main ];
	Pages->AddSlot()[ Options ];

	Menu = SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.BorderBackgroundColor(FLinearColor(0.f, 0.f, 0.f, .85f))
		.HAlign(HAlign_Center).VAlign(VAlign_Center)
		[ SNew(SBox).WidthOverride(420)[ Pages ] ];
	GEngine->GameViewport->AddViewportWidgetContent(Menu.ToSharedRef(), 10);

	UGameplayStatics::SetGamePaused(this, true);
	FInputModeUIOnly Mode;
	PC->SetInputMode(Mode);
	PC->bShowMouseCursor = true;
}

void AHero::CloseMenu()
{
	if (!Menu.IsValid()) return;
	SaveSettings();
	if (GEngine->GameViewport) GEngine->GameViewport->RemoveViewportWidgetContent(Menu.ToSharedRef());
	Menu.Reset();
	bStarted = true;
	UGameplayStatics::SetGamePaused(this, false);
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
		PC->FlushPressedKeys();
	}
}

void AHero::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Menu.IsValid() && GEngine->GameViewport) GEngine->GameViewport->RemoveViewportWidgetContent(Menu.ToSharedRef());
	Menu.Reset();
	FApp::SetVolumeMultiplier(1.f);
	Super::EndPlay(Reason);
}
