// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "Petrovich/Game.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeGame() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_ACharacter(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UAnimationAsset(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UAudioComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UCameraComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UPointLightComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UPostProcessComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_USceneComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_USkeletalMeshComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_USpotLightComponent(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UStaticMeshComponent(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_Petrovich(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHero(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHorrorGameMode(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHouse(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_APetrovich(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHero(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHorrorGameMode(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_AHouse(ETypeConstructPhase);
PETROVICH_API UClass* Z_Construct_UClass_APetrovich(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class AHouse *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_AHouse_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "Game.h" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Doors_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_SkelBoards_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_StairBoards_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Stairs_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Wardrobe_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Dresser_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Hammer_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Key_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Lamps_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Post_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// \xd1\x81\xd0\xb0\xd0\xbc\xd0\xb8 \xd0\xb4\xd0\xb2\xd0\xb5\xd1\x80\xd0\xb8 \xd0\xb4\xd0\xb5\xd1\x80\xd0\xb6\xd0\xb8\xd1\x82 \xd1\x81\xd0\xbf\xd0\xb8\xd1\x81\xd0\xbe\xd0\xba \xd0\xba\xd0\xbe\xd0\xbc\xd0\xbf\xd0\xbe\xd0\xbd\xd0\xb5\xd0\xbd\xd1\x82\xd0\xbe\xd0\xb2 \xd0\xb0\xd0\xba\xd1\x82\xd0\xbe\xd1\x80\xd0\xb0\n" },
#endif
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "\xd1\x81\xd0\xb0\xd0\xbc\xd0\xb8 \xd0\xb4\xd0\xb2\xd0\xb5\xd1\x80\xd0\xb8 \xd0\xb4\xd0\xb5\xd1\x80\xd0\xb6\xd0\xb8\xd1\x82 \xd1\x81\xd0\xbf\xd0\xb8\xd1\x81\xd0\xbe\xd0\xba \xd0\xba\xd0\xbe\xd0\xbc\xd0\xbf\xd0\xbe\xd0\xbd\xd0\xb5\xd0\xbd\xd1\x82\xd0\xbe\xd0\xb2 \xd0\xb0\xd0\xba\xd1\x82\xd0\xbe\xd1\x80\xd0\xb0" },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class AHouse constinit property declarations ***********************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Doors_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Doors;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_SkelBoards_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_SkelBoards;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_StairBoards_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_StairBoards;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Stairs_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Stairs;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Wardrobe;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Dresser;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Hammer;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Key;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Lamps_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Lamps;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Post;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class AHouse constinit property declarations *************************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AHouse>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class AHouse Property Definitions **********************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Doors_Inner = { "Doors", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Doors = { "Doors", nullptr, (EPropertyFlags)0x0010008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Doors), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Doors_MetaData), NewProp_Doors_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_SkelBoards_Inner = { "SkelBoards", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_SkelBoards = { "SkelBoards", nullptr, (EPropertyFlags)0x0010008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, SkelBoards), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_SkelBoards_MetaData), NewProp_SkelBoards_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_StairBoards_Inner = { "StairBoards", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_StairBoards = { "StairBoards", nullptr, (EPropertyFlags)0x0010008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, StairBoards), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_StairBoards_MetaData), NewProp_StairBoards_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Stairs_Inner = { "Stairs", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Stairs = { "Stairs", nullptr, (EPropertyFlags)0x0010008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Stairs), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Stairs_MetaData), NewProp_Stairs_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Wardrobe = { "Wardrobe", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Wardrobe), Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Wardrobe_MetaData), NewProp_Wardrobe_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Dresser = { "Dresser", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Dresser), Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Dresser_MetaData), NewProp_Dresser_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Hammer = { "Hammer", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Hammer), Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Hammer_MetaData), NewProp_Hammer_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Key = { "Key", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Key), Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Key_MetaData), NewProp_Key_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Lamps_Inner = { "Lamps", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UPointLightComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Lamps = { "Lamps", nullptr, (EPropertyFlags)0x0010008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Lamps), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Lamps_MetaData), NewProp_Lamps_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Post = { "Post", nullptr, (EPropertyFlags)0x0040000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHouse, Post), Z_Construct_UClass_UPostProcessComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Post_MetaData), NewProp_Post_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Doors_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Doors,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_SkelBoards_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_SkelBoards,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_StairBoards_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_StairBoards,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Stairs_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Stairs,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Wardrobe,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Dresser,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Hammer,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Key,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Lamps_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Lamps,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Post,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class AHouse Property Definitions ************************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Petrovich,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_AHouse,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_AHouse;
UClass* Z_Construct_UClass_AHouse(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = AHouse;
		if (!Z_Registration_Info_UClass_AHouse.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("House"),
				Z_Registration_Info_UClass_AHouse.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_AHouse.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_AHouse.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AHouse.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_AHouse.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, AHouse);
AHouse::~AHouse() {}
// ********** End Class AHouse *********************************************************************

// ********** Begin Class AHero ********************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_AHero_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "Game.h" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_House_MetaData[] = {
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Cam_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Torch_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class AHero constinit property declarations ************************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_House;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Cam;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Torch;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class AHero constinit property declarations **************************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AHero>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class AHero Property Definitions ***********************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_House = { "House", nullptr, (EPropertyFlags)0x0010000000000000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHero, House), Z_Construct_UClass_AHouse, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_House_MetaData), NewProp_House_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Cam = { "Cam", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHero, Cam), Z_Construct_UClass_UCameraComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Cam_MetaData), NewProp_Cam_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Torch = { "Torch", nullptr, (EPropertyFlags)0x0010000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(AHero, Torch), Z_Construct_UClass_USpotLightComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Torch_MetaData), NewProp_Torch_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_House,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Cam,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Torch,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class AHero Property Definitions *************************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_ACharacter,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Petrovich,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_AHero,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_AHero;
UClass* Z_Construct_UClass_AHero(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = AHero;
		if (!Z_Registration_Info_UClass_AHero.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("Hero"),
				Z_Registration_Info_UClass_AHero.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_AHero.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_AHero.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AHero.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_AHero.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, AHero);
AHero::~AHero() {}
// ********** End Class AHero **********************************************************************

// ********** Begin Class APetrovich ***************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_APetrovich_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "Game.h" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Bottle_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Skin_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Body_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Walk_MetaData[] = {
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Idle_MetaData[] = {
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Run_MetaData[] = {
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Current_MetaData[] = {
		{ "ModuleRelativePath", "Game.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Music_MetaData[] = {
		{ "EditInline", "true" },
		{ "ModuleRelativePath", "Game.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class APetrovich constinit property declarations *******************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Bottle;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Skin_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Skin;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Body;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Walk;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Idle;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Run;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Current;
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Music;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class APetrovich constinit property declarations *********************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<APetrovich>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class APetrovich Property Definitions ******************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Bottle = { "Bottle", nullptr, (EPropertyFlags)0x0040000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Bottle), Z_Construct_UClass_USceneComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Bottle_MetaData), NewProp_Bottle_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Skin_Inner = { "Skin", nullptr, (EPropertyFlags)0x0000000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, 0, Z_Construct_UClass_UStaticMeshComponent, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Skin = { "Skin", nullptr, (EPropertyFlags)0x0040008000000008, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Skin), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Skin_MetaData), NewProp_Skin_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Body = { "Body", nullptr, (EPropertyFlags)0x0040000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Body), Z_Construct_UClass_USkeletalMeshComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Body_MetaData), NewProp_Body_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Walk = { "Walk", nullptr, (EPropertyFlags)0x0040000000000000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Walk), Z_Construct_UClass_UAnimationAsset, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Walk_MetaData), NewProp_Walk_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Idle = { "Idle", nullptr, (EPropertyFlags)0x0040000000000000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Idle), Z_Construct_UClass_UAnimationAsset, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Idle_MetaData), NewProp_Idle_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Run = { "Run", nullptr, (EPropertyFlags)0x0040000000000000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Run), Z_Construct_UClass_UAnimationAsset, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Run_MetaData), NewProp_Run_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Current = { "Current", nullptr, (EPropertyFlags)0x0040000000000000, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Current), Z_Construct_UClass_UAnimationAsset, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Current_MetaData), NewProp_Current_MetaData) };
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Music = { "Music", nullptr, (EPropertyFlags)0x0040000000080008, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(APetrovich, Music), Z_Construct_UClass_UAudioComponent, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Music_MetaData), NewProp_Music_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Bottle,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Skin_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Skin,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Body,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Walk,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Idle,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Run,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Current,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Music,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class APetrovich Property Definitions ********************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Petrovich,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_APetrovich,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_APetrovich;
UClass* Z_Construct_UClass_APetrovich(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = APetrovich;
		if (!Z_Registration_Info_UClass_APetrovich.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("Petrovich"),
				Z_Registration_Info_UClass_APetrovich.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_APetrovich.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_APetrovich.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_APetrovich.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_APetrovich.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, APetrovich);
APetrovich::~APetrovich() {}
// ********** End Class APetrovich *****************************************************************

// ********** Begin Class AHorrorGameMode **********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_AHorrorGameMode_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "Game.h" },
		{ "ModuleRelativePath", "Game.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
#endif // WITH_METADATA

// ********** Begin Class AHorrorGameMode constinit property declarations **************************
// ********** End Class AHorrorGameMode constinit property declarations ****************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<AHorrorGameMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AGameModeBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_Petrovich,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_AHorrorGameMode,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008002ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_AHorrorGameMode;
UClass* Z_Construct_UClass_AHorrorGameMode(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = AHorrorGameMode;
		if (!Z_Registration_Info_UClass_AHorrorGameMode.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("HorrorGameMode"),
				Z_Registration_Info_UClass_AHorrorGameMode.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_AHorrorGameMode.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_AHorrorGameMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_AHorrorGameMode.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_AHorrorGameMode.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, AHorrorGameMode);
AHorrorGameMode::~AHorrorGameMode() {}
// ********** End Class AHorrorGameMode ************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_Games_Petrovich_Source_Petrovich_Game_h__Script_Petrovich_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_AHouse, TEXT("AHouse"), &Z_Registration_Info_UClass_AHouse, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AHouse), 2123976883U) },
		{ Z_Construct_UClass_AHero, TEXT("AHero"), &Z_Registration_Info_UClass_AHero, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AHero), 3294904064U) },
		{ Z_Construct_UClass_APetrovich, TEXT("APetrovich"), &Z_Registration_Info_UClass_APetrovich, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(APetrovich), 2255431387U) },
		{ Z_Construct_UClass_AHorrorGameMode, TEXT("AHorrorGameMode"), &Z_Registration_Info_UClass_AHorrorGameMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(AHorrorGameMode), 729995742U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Games_Petrovich_Source_Petrovich_Game_h__Script_Petrovich_bbe1af4fa66a9c88f70d867b6a5e6312f2261156{
	TEXT("/Script/Petrovich"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
