#include "NexoClimaDirector.h"
#include "NexoFabricaVisual.h"
#include "NexoGameState.h"
#include "NexoGameInstance.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/PostProcessVolume.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

ANexoClimaDirector::ANexoClimaDirector()
{
	PrimaryActorTick.bCanEverTick = true;
	USceneComponent* Raiz = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
	RootComponent = Raiz;
}

void ANexoClimaDirector::BeginPlay()
{
	Super::BeginPlay();
	CrearIluminacion();
	CrearLluvia();
}

void ANexoClimaDirector::CrearIluminacion()
{
	UWorld* World = GetWorld();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	Sol = World->SpawnActor<ADirectionalLight>(FVector::ZeroVector, FRotator(-18.f, 140.f, 0.f), Params);
	if (Sol)
	{
		if (UDirectionalLightComponent* C = Cast<UDirectionalLightComponent>(Sol->GetLightComponent()))
		{
			C->SetIntensity(4.5f);
			C->SetLightColor(FLinearColor(1.f, 0.55f, 0.32f));
			C->SetAtmosphereSunLight(true);
			C->bEnableLightShaftBloom = true;
			C->SetCastShadows(true);
			C->SetDynamicShadowDistanceMovableLight(20000.f);
		}
	}

	Cielo = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (Cielo && Cielo->GetLightComponent())
	{
		Cielo->GetLightComponent()->SetIntensity(1.1f);
		Cielo->GetLightComponent()->bRealTimeCapture = true;
		Cielo->GetLightComponent()->SetLightColor(FLinearColor(0.35f, 0.45f, 0.7f));
	}

	Atmosfera = World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator, Params);

	Niebla = World->SpawnActor<AExponentialHeightFog>(FVector(0, 0, 0), FRotator::ZeroRotator, Params);
	if (Niebla && Niebla->GetComponent())
	{
		UExponentialHeightFogComponent* F = Niebla->GetComponent();
		F->SetFogDensity(0.035f);
		F->SetFogHeightFalloff(0.12f);
		F->SetFogInscatteringColor(FLinearColor(0.08f, 0.12f, 0.22f));
		F->SetVolumetricFog(true);
		F->SetVolumetricFogExtinctionScale(1.4f);
		F->SetVolumetricFogAlbedo(FColor(90, 120, 160));
		F->SetVolumetricFogDistance(12000.f);
	}

	PostProceso = World->SpawnActor<APostProcessVolume>(FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (PostProceso)
	{
		PostProceso->bUnbound = true;
		ActualizarPostProceso();
	}
}

void ANexoClimaDirector::ActualizarPostProceso()
{
	if (!PostProceso)
	{
		return;
	}
	FPostProcessSettings& S = PostProceso->Settings;
	S.bOverride_BloomIntensity = true;
	S.BloomIntensity = 1.35f * IntensidadNeon;
	S.bOverride_BloomThreshold = true;
	S.BloomThreshold = 0.6f;
	S.bOverride_VignetteIntensity = true;
	S.VignetteIntensity = 0.42f;
	S.bOverride_MotionBlurAmount = true;
	S.MotionBlurAmount = 0.35f;
	S.bOverride_SceneFringeIntensity = true;
	S.SceneFringeIntensity = 0.4f;
	S.bOverride_FilmGrainIntensity = true;
	S.FilmGrainIntensity = 0.18f;
	S.bOverride_ColorSaturation = true;
	S.ColorSaturation = FVector4(1.05f, 1.02f, 1.12f, 1.f);
	S.bOverride_ColorContrast = true;
	S.ColorContrast = FVector4(1.08f, 1.06f, 1.1f, 1.f);
	S.bOverride_ColorGamma = true;
	S.ColorGamma = FVector4(0.98f, 0.97f, 1.04f, 1.f);
	S.bOverride_AutoExposureBias = true;
	S.AutoExposureBias = bApagon ? -0.6f : 0.15f;
	S.bOverride_WhiteTemp = true;
	S.WhiteTemp = 6200.f;
	S.bOverride_AmbientOcclusionIntensity = true;
	S.AmbientOcclusionIntensity = 0.7f;
	S.bOverride_IndirectLightingIntensity = true;
	S.IndirectLightingIntensity = 1.2f;
}

void ANexoClimaDirector::CrearLluvia()
{
	Lluvia = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(0.55f, 0.7f, 0.85f), 0.4f, false);
	Vapor = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaEsfera(), FLinearColor(0.35f, 0.38f, 0.4f), 0.05f, false);
	if (!Lluvia)
	{
		return;
	}

	PosicionesLluvia.SetNum(CantidadGotas);
	for (int32 i = 0; i < CantidadGotas; ++i)
	{
		PosicionesLluvia[i] = FVector(FMath::FRandRange(-3500.f, 3500.f), FMath::FRandRange(-3500.f, 3500.f), FMath::FRandRange(80.f, 1800.f));
		FTransform T(FRotator(12.f, 0.f, 8.f), PosicionesLluvia[i], FVector(0.015f, 0.015f, 0.55f));
		Lluvia->AddInstance(T, true);
	}

	PosicionesVapor.SetNum(40);
	for (int32 i = 0; i < PosicionesVapor.Num(); ++i)
	{
		PosicionesVapor[i] = FVector(FMath::FRandRange(-2200.f, 2200.f), FMath::FRandRange(-2200.f, 2200.f), 40.f);
		Vapor->AddInstance(FTransform(FRotator::ZeroRotator, PosicionesVapor[i], FVector(1.4f, 1.4f, 0.5f)), true);
	}
}

void ANexoClimaDirector::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	ActualizarCiclo(DeltaSeconds);
	ActualizarLluvia(DeltaSeconds);

	if (UNexoGameInstance* GI = Cast<UNexoGameInstance>(GetGameInstance()))
	{
		AplicarEstadoCiudad(GI->EstadoCiudad);
	}
}

void ANexoClimaDirector::ActualizarCiclo(float DeltaSeconds)
{
	HoraDelDia += DeltaSeconds * 0.035f;
	if (HoraDelDia >= 24.f)
	{
		HoraDelDia -= 24.f;
	}

	const float Fase = (HoraDelDia - 6.f) / 24.f * 2.f * PI;
	const float AlturaSol = FMath::Sin(Fase);
	if (Sol)
	{
		Sol->SetActorRotation(FRotator(-FMath::Clamp(AlturaSol * 55.f, -8.f, 70.f), 140.f + HoraDelDia * 8.f, 0.f));
		if (UDirectionalLightComponent* C = Cast<UDirectionalLightComponent>(Sol->GetLightComponent()))
		{
			const bool bNoche = HoraDelDia < 6.2f || HoraDelDia > 19.2f;
			C->SetIntensity(bNoche ? 0.55f : FMath::Lerp(1.2f, 8.f, FMath::Clamp(AlturaSol, 0.f, 1.f)));
			C->SetLightColor(bNoche ? FLinearColor(0.35f, 0.45f, 0.8f) : FLinearColor(1.f, 0.62f, 0.38f));
		}
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->HoraDelDia = HoraDelDia;
		GS->ClimaActual = Clima;
	}
}

void ANexoClimaDirector::ActualizarLluvia(float DeltaSeconds)
{
	if (!Lluvia)
	{
		return;
	}

	APawn* Jugador = UGameplayStatics::GetPlayerPawn(this, 0);
	const FVector Centro = Jugador ? Jugador->GetActorLocation() : FVector::ZeroVector;
	const float Vel = Clima == ENexoClima::Tormenta ? 2200.f : 1500.f;

	for (int32 i = 0; i < PosicionesLluvia.Num(); ++i)
	{
		PosicionesLluvia[i].Z -= Vel * DeltaSeconds;
		PosicionesLluvia[i].X += 80.f * DeltaSeconds;
		if (PosicionesLluvia[i].Z < Centro.Z - 40.f)
		{
			PosicionesLluvia[i] = Centro + FVector(FMath::FRandRange(-2800.f, 2800.f), FMath::FRandRange(-2800.f, 2800.f), FMath::FRandRange(900.f, 1700.f));
		}
		FTransform T(FRotator(14.f, 0.f, 10.f), PosicionesLluvia[i], FVector(0.012f, 0.012f, 0.62f));
		Lluvia->UpdateInstanceTransform(i, T, true, i == PosicionesLluvia.Num() - 1, true);
	}

	for (int32 i = 0; i < PosicionesVapor.Num(); ++i)
	{
		PosicionesVapor[i].Z += 35.f * DeltaSeconds;
		if (PosicionesVapor[i].Z > 280.f)
		{
			PosicionesVapor[i].Z = 30.f;
		}
		const float Escala = 1.2f + 0.4f * FMath::Sin(GetWorld()->TimeSeconds + i);
		Vapor->UpdateInstanceTransform(i, FTransform(FRotator::ZeroRotator, PosicionesVapor[i], FVector(Escala, Escala, Escala * 0.45f)), true, i == PosicionesVapor.Num() - 1, true);
	}
}

void ANexoClimaDirector::AplicarEstadoCiudad(const FNexoEstadoCiudad& Estado)
{
	const bool bCambio = !FMath::IsNearlyEqual(IntensidadNeon, Estado.IntensidadNeon) || bApagon != Estado.bApagonSector;
	IntensidadNeon = Estado.IntensidadNeon;
	bApagon = Estado.bApagonSector;
	if (bCambio)
	{
		ActualizarPostProceso();
		if (Niebla && Niebla->GetComponent())
		{
			Niebla->GetComponent()->SetFogDensity(bApagon ? 0.06f : 0.035f);
		}
	}
}
