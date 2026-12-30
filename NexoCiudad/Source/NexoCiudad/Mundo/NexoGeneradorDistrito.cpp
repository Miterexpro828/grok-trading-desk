#include "NexoGeneradorDistrito.h"
#include "NexoFabricaVisual.h"
#include "NexoTerminalHackeable.h"
#include "NexoEnemigo.h"
#include "NexoNPC.h"
#include "NexoVehiculo.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/RectLightComponent.h"
#include "Components/BrushComponent.h"
#include "Engine/PointLight.h"
#include "Engine/RectLight.h"
#include "Engine/World.h"
#include "Builders/CubeBuilder.h"
#include "NavMesh/NavMeshBoundsVolume.h"
#include "NavMesh/RecastNavMesh.h"
#include "NavigationSystem.h"

ANexoGeneradorDistrito::ANexoGeneradorDistrito()
{
	PrimaryActorTick.bCanEverTick = true;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Raiz"));
}

void ANexoGeneradorDistrito::BeginPlay()
{
	Super::BeginPlay();

	Edificios = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(0.04f, 0.045f, 0.055f), 0.f, true);
	Ventanas = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(0.35f, 0.7f, 1.f), 3.5f, false);
	NeonCian = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(0.05f, 0.95f, 1.f), 14.f, false);
	NeonMagenta = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(1.f, 0.08f, 0.72f), 14.f, false);
	NeonAmbar = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(1.f, 0.55f, 0.08f), 12.f, false);
	Calles = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FLinearColor(0.03f, 0.035f, 0.04f), 0.f, true);
	Hologramas = UNexoFabricaVisual::CrearHISM(this, RootComponent, UNexoFabricaVisual::MallaPlano(), FLinearColor(0.2f, 0.8f, 1.f), 10.f, false);

	ConstruirSuelo();
	ConstruirManzanas();
	ConstruirAutopista();
	ConstruirPuentesDeLuz();
	ConstruirCallejonMision();
	SembrarLucesNeon();
	SembrarJugabilidad();
	ConstruirNavegacion();
}

void ANexoGeneradorDistrito::AgregarCaja(UHierarchicalInstancedStaticMeshComponent* HISM, const FVector& Loc, const FVector& Escala, const FRotator& Rot)
{
	if (HISM)
	{
		HISM->AddInstance(FTransform(Rot, Loc, Escala), true);
	}
}

void ANexoGeneradorDistrito::ConstruirSuelo()
{
	AgregarCaja(Calles, FVector(0.f, 0.f, -20.f), FVector(90.f, 90.f, 0.4f));
	const float Mitad = (Celdas * TamanoCelda) * 0.5f;
	for (int32 i = 0; i <= Celdas; ++i)
	{
		const float P = -Mitad + i * TamanoCelda;
		AgregarCaja(Calles, FVector(P, 0.f, 2.f), FVector(1.6f, Mitad / 50.f, 0.08f));
		AgregarCaja(Calles, FVector(0.f, P, 2.f), FVector(Mitad / 50.f, 1.6f, 0.08f));
	}
}

void ANexoGeneradorDistrito::ConstruirManzanas()
{
	const float Mitad = (Celdas * TamanoCelda) * 0.5f;
	FRandomStream Rng(2077);

	for (int32 X = 0; X < Celdas; ++X)
	{
		for (int32 Y = 0; Y < Celdas; ++Y)
		{
			const float CX = -Mitad + X * TamanoCelda + TamanoCelda * 0.5f;
			const float CY = -Mitad + Y * TamanoCelda + TamanoCelda * 0.5f;
			if (FMath::Abs(CX) < 500.f && FMath::Abs(CY) < 500.f)
			{
				continue;
			}

			const float Altura = Rng.FRandRange(900.f, 4200.f);
			const float Ancho = Rng.FRandRange(280.f, 520.f);
			const float Fondo = Rng.FRandRange(280.f, 520.f);
			AgregarCaja(Edificios, FVector(CX, CY, Altura * 0.5f), FVector(Ancho / 100.f, Fondo / 100.f, Altura / 100.f));

			const int32 Pisos = FMath::Clamp(FMath::FloorToInt(Altura / 180.f), 4, 22);
			for (int32 P = 1; P < Pisos; ++P)
			{
				if (Rng.FRand() < 0.35f) continue;
				const float Z = P * 180.f;
				AgregarCaja(Ventanas, FVector(CX, CY + Fondo * 0.51f, Z), FVector(Ancho / 140.f, 0.04f, 0.18f));
				AgregarCaja(Ventanas, FVector(CX + Ancho * 0.51f, CY, Z), FVector(0.04f, Fondo / 140.f, 0.18f));
			}

			if (Rng.FRand() > 0.45f)
			{
				UHierarchicalInstancedStaticMeshComponent* Neon = (Rng.RandRange(0, 2) == 0) ? NeonCian : ((Rng.RandRange(0, 1) == 0) ? NeonMagenta : NeonAmbar);
				AgregarCaja(Neon, FVector(CX, CY + Fondo * 0.55f, Rng.FRandRange(220.f, 700.f)), FVector(Rng.FRandRange(1.2f, 2.8f), 0.08f, 0.35f));
			}

			if (Rng.FRand() > 0.7f)
			{
				AgregarCaja(Hologramas, FVector(CX, CY + Fondo * 0.7f, Rng.FRandRange(400.f, 1100.f)), FVector(4.5f, 1.f, 2.4f), FRotator(0.f, 90.f, 0.f));
			}
		}
	}
}

void ANexoGeneradorDistrito::ConstruirAutopista()
{
	AgregarCaja(Calles, FVector(0.f, -200.f, 380.f), FVector(70.f, 4.2f, 0.25f));
	AgregarCaja(Edificios, FVector(-2800.f, -200.f, 190.f), FVector(1.2f, 1.2f, 3.8f));
	AgregarCaja(Edificios, FVector(0.f, -200.f, 190.f), FVector(1.2f, 1.2f, 3.8f));
	AgregarCaja(Edificios, FVector(2800.f, -200.f, 190.f), FVector(1.2f, 1.2f, 3.8f));
	AgregarCaja(NeonCian, FVector(0.f, -200.f, 410.f), FVector(68.f, 0.08f, 0.08f));
	AgregarCaja(NeonMagenta, FVector(0.f, 40.f, 410.f), FVector(68.f, 0.08f, 0.08f));
}

void ANexoGeneradorDistrito::ConstruirPuentesDeLuz()
{
	AgregarCaja(NeonCian, FVector(450.f, 0.f, 260.f), FVector(8.f, 0.18f, 0.12f));
	AgregarCaja(Calles, FVector(450.f, 0.f, 248.f), FVector(8.2f, 1.4f, 0.12f));
	AgregarCaja(NeonMagenta, FVector(-700.f, 300.f, 320.f), FVector(0.18f, 10.f, 0.12f));
	AgregarCaja(NeonAmbar, FVector(200.f, 900.f, 210.f), FVector(12.f, 0.16f, 0.1f));
}

void ANexoGeneradorDistrito::ConstruirCallejonMision()
{
	AgregarCaja(Edificios, FVector(1950.f, -700.f, 280.f), FVector(2.2f, 6.5f, 5.6f));
	AgregarCaja(Edificios, FVector(2450.f, -700.f, 320.f), FVector(2.4f, 6.5f, 6.4f));
	AgregarCaja(Calles, FVector(2200.f, -950.f, 6.f), FVector(3.2f, 4.5f, 0.08f));
	AgregarCaja(NeonMagenta, FVector(2200.f, -1180.f, 180.f), FVector(1.6f, 0.08f, 0.4f));
}

void ANexoGeneradorDistrito::SembrarLucesNeon()
{
	UWorld* World = GetWorld();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const TArray<TPair<FVector, FLinearColor>> Luces = {
		{ FVector(0, 0, 180), FLinearColor(0.1f, 0.9f, 1.f) },
		{ FVector(600, -200, 200), FLinearColor(1.f, 0.1f, 0.7f) },
		{ FVector(-800, 400, 220), FLinearColor(1.f, 0.55f, 0.1f) },
		{ FVector(2100, -1100, 180), FLinearColor(1.f, 0.15f, 0.75f) },
		{ FVector(-400, 600, 200), FLinearColor(0.2f, 1.f, 0.8f) },
		{ FVector(0, -200, 460), FLinearColor(0.2f, 0.7f, 1.f) },
		{ FVector(1200, 800, 240), FLinearColor(1.f, 0.2f, 0.55f) },
		{ FVector(-1600, -900, 210), FLinearColor(0.15f, 0.85f, 1.f) }
	};

	for (const TPair<FVector, FLinearColor>& L : Luces)
	{
		if (APointLight* Luz = World->SpawnActor<APointLight>(L.Key, FRotator::ZeroRotator, Params))
		{
			if (UPointLightComponent* C = Cast<UPointLightComponent>(Luz->GetLightComponent()))
			{
				C->SetIntensity(12000.f);
				C->SetAttenuationRadius(1600.f);
				C->SetLightColor(L.Value);
				C->SetCastShadows(true);
			}
		}
	}
}

void ANexoGeneradorDistrito::SembrarJugabilidad()
{
	UWorld* World = GetWorld();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ANexoTerminalHackeable* T = World->SpawnActor<ANexoTerminalHackeable>(FVector(2100.f, -1200.f, 80.f), FRotator::ZeroRotator, Params))
	{
		T->IdTerminal = TEXT("terminal_mantenimiento");
		T->bEsPrincipal = true;
	}

	auto SembrarNodo = [&](const FVector& Loc, FName Id)
	{
		if (ANexoTerminalHackeable* N = World->SpawnActor<ANexoTerminalHackeable>(Loc, FRotator::ZeroRotator, Params))
		{
			N->IdTerminal = Id;
			N->bEsPrincipal = false;
		}
	};
	SembrarNodo(FVector(-1600.f, 400.f, 80.f), TEXT("nodo_1"));
	SembrarNodo(FVector(900.f, 1600.f, 400.f), TEXT("nodo_2"));
	SembrarNodo(FVector(-2200.f, -1800.f, 80.f), TEXT("nodo_3"));

	for (int32 i = 0; i < 8; ++i)
	{
		const FVector Loc(FMath::FRandRange(1600.f, 2500.f), FMath::FRandRange(-1600.f, -600.f), 120.f);
		if (ANexoEnemigo* E = World->SpawnActor<ANexoEnemigo>(Loc, FRotator::ZeroRotator, Params))
		{
			E->Configurar(ENexoFaccion::Kurogane, FLinearColor(0.95f, 0.12f, 0.22f));
		}
	}

	FRandomStream Rng(99);
	for (int32 i = 0; i < 36; ++i)
	{
		const FVector A(Rng.FRandRange(-2400.f, 2400.f), Rng.FRandRange(-2400.f, 2400.f), 110.f);
		const FVector B = A + FVector(Rng.FRandRange(-700.f, 700.f), Rng.FRandRange(-700.f, 700.f), 0.f);
		const FVector C = A + FVector(Rng.FRandRange(-500.f, 500.f), Rng.FRandRange(-500.f, 500.f), 0.f);
		if (ANexoNPC* NPC = World->SpawnActor<ANexoNPC>(A, FRotator::ZeroRotator, Params))
		{
			const FLinearColor Color(Rng.FRandRange(0.08f, 0.4f), Rng.FRandRange(0.08f, 0.35f), Rng.FRandRange(0.1f, 0.45f));
			NPC->ConfigurarRutina({ A, B, C }, ENexoFaccion::Neutral, Color);
		}
	}

	if (ANexoVehiculo* Coche = World->SpawnActor<ANexoVehiculo>(FVector(280.f, 180.f, 70.f), FRotator(0.f, 20.f, 0.f), Params))
	{
		Coche->Configurar(true, false, FLinearColor(0.05f, 0.7f, 0.85f));
	}

	TArray<FVector> Circuito = {
		FVector(-2600, -200, 430), FVector(2600, -200, 430), FVector(2600, 200, 430), FVector(-2600, 200, 430)
	};
	for (int32 i = 0; i < 5; ++i)
	{
		if (ANexoVehiculo* Trafico = World->SpawnActor<ANexoVehiculo>(Circuito[i % Circuito.Num()] + FVector(i * 220.f, 0, 0), FRotator::ZeroRotator, Params))
		{
			Trafico->Configurar(false, false, FLinearColor(0.7f, 0.15f, 0.2f));
			Trafico->SeguirRuta(Circuito, 900.f + i * 40.f);
		}
	}

	TArray<FVector> RutaAerea = {
		FVector(-3000, -3000, 1600), FVector(3000, -3000, 1800), FVector(3000, 3000, 1500), FVector(-3000, 3000, 1900)
	};
	for (int32 i = 0; i < 6; ++i)
	{
		if (ANexoVehiculo* Aero = World->SpawnActor<ANexoVehiculo>(RutaAerea[i % 4] + FVector(i * 180.f, i * 90.f, 0), FRotator::ZeroRotator, Params))
		{
			Aero->Configurar(false, true, FLinearColor(0.2f, 0.85f, 1.f));
			Aero->SeguirRuta(RutaAerea, 1400.f + i * 80.f);
		}
	}
}

void ANexoGeneradorDistrito::ConstruirNavegacion()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (UHierarchicalInstancedStaticMeshComponent* HISM : { Edificios.Get(), Calles.Get() })
	{
		if (!HISM)
		{
			continue;
		}
		HISM->SetCanEverAffectNavigation(true);
		HISM->bFillCollisionUnderneathForNavmesh = false;
	}

	const float Mitad = (Celdas * TamanoCelda) * 0.5f + 800.f;
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ANavMeshBoundsVolume* Volumen = World->SpawnActor<ANavMeshBoundsVolume>(FVector(0.f, 0.f, 250.f), FRotator::ZeroRotator, Params);
	if (!Volumen)
	{
		return;
	}

	UCubeBuilder* Builder = NewObject<UCubeBuilder>(Volumen);
	Builder->X = Mitad * 2.f;
	Builder->Y = Mitad * 2.f;
	Builder->Z = 1400.f;
	Builder->Build(World, Volumen);

	if (UBrushComponent* Brocha = Volumen->GetBrushComponent())
	{
		Brocha->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	Volumen->SetActorHiddenInGame(true);

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World);
	if (!NavSys)
	{
		return;
	}

	NavSys->OnNavigationBoundsUpdated(Volumen);
	if (ARecastNavMesh* Recast = Cast<ARecastNavMesh>(NavSys->GetDefaultNavDataInstance(FNavigationSystem::Create)))
	{
		Recast->RuntimeGeneration = ERuntimeGenerationType::Dynamic;
		Recast->AgentRadius = 42.f;
		Recast->AgentHeight = 192.f;
	}
	NavSys->Build();
}

void ANexoGeneradorDistrito::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	AnimarHologramas(DeltaSeconds);
}

void ANexoGeneradorDistrito::AnimarHologramas(float DeltaSeconds)
{
	TiempoAnim += DeltaSeconds;
	if (Hologramas)
	{
		Hologramas->SetRelativeRotation(FRotator(0.f, FMath::Sin(TiempoAnim * 0.4f) * 4.f, 0.f));
	}
}
