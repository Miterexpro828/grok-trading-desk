#include "NexoDron.h"
#include "NexoPersonaje.h"
#include "NexoFabricaVisual.h"
#include "NexoEnemigo.h"
#include "NexoTerminalHackeable.h"
#include "NexoProyectil.h"
#include "NexoComponenteHackeo.h"
#include "NexoGameState.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ANexoDron::ANexoDron()
{
	PrimaryActorTick.bCanEverTick = true;

	Colision = CreateDefaultSubobject<USphereComponent>(TEXT("Colision"));
	Colision->InitSphereRadius(28.f);
	Colision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	RootComponent = Colision;

	Nucleo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Nucleo"));
	Nucleo->SetupAttachment(RootComponent);
	Nucleo->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Foco = CreateDefaultSubobject<USpotLightComponent>(TEXT("Foco"));
	Foco->SetupAttachment(RootComponent);
	Foco->SetIntensity(18000.f);
	Foco->SetOuterConeAngle(28.f);
	Foco->SetAttenuationRadius(2200.f);
	Foco->SetLightColor(FLinearColor(0.55f, 0.9f, 1.f));
	Foco->SetRelativeRotation(FRotator(-50.f, 0.f, 0.f));

	LuzAmbiente = CreateDefaultSubobject<UPointLightComponent>(TEXT("LuzAmbiente"));
	LuzAmbiente->SetupAttachment(RootComponent);
	LuzAmbiente->SetIntensity(2500.f);
	LuzAmbiente->SetAttenuationRadius(420.f);
	LuzAmbiente->SetLightColor(FLinearColor(0.2f, 0.85f, 1.f));
}

void ANexoDron::BeginPlay()
{
	Super::BeginPlay();
	ConstruirVisual();
}

void ANexoDron::ConstruirVisual()
{
	if (UStaticMesh* Esfera = UNexoFabricaVisual::MallaEsfera())
	{
		Nucleo->SetStaticMesh(Esfera);
		Nucleo->SetRelativeScale3D(FVector(0.42f));
		if (UMaterialInstanceDynamic* MID = UNexoFabricaVisual::CrearDinamico(this, FLinearColor(0.15f, 0.9f, 1.f), 10.f, 0.15f, 0.8f))
		{
			Nucleo->SetMaterial(0, MID);
		}
	}
	UNexoFabricaVisual::CrearPieza(this, RootComponent, UNexoFabricaVisual::MallaCilindro(), FVector(0, 0, 0), FRotator(90, 0, 0), FVector(0.55f, 0.08f, 0.08f), FLinearColor(0.08f, 0.1f, 0.12f), 0.f);
	UNexoFabricaVisual::CrearPieza(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FVector(22, 0, 0), FRotator::ZeroRotator, FVector(0.18f, 0.08f, 0.08f), FLinearColor(1.f, 0.2f, 0.7f), 8.f);
}

void ANexoDron::AsignarDuenio(ANexoPersonaje* EnDuenio)
{
	Duenio = EnDuenio;
}

void ANexoDron::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Duenio)
	{
		return;
	}

	CadenciaDisparo = FMath::Max(0.f, CadenciaDisparo - DeltaSeconds);
	TiempoOrden = FMath::Max(0.f, TiempoOrden - DeltaSeconds);
	Orbitar(DeltaSeconds);
	IluminarZona();
	AsistirCombate(DeltaSeconds);
}

void ANexoDron::Orbitar(float DeltaSeconds)
{
	AnguloOrbita += DeltaSeconds * 1.15f;
	const FVector Centro = Duenio->GetActorLocation() + FVector(0.f, 0.f, 130.f);
	const FVector Destino = Centro + FVector(FMath::Cos(AnguloOrbita) * 160.f, FMath::Sin(AnguloOrbita) * 160.f, 40.f + FMath::Sin(AnguloOrbita * 2.f) * 18.f);
	SetActorLocation(FMath::VInterpTo(GetActorLocation(), Destino, DeltaSeconds, 4.5f));

	if (AActor* Amenaza = BuscarAmenaza())
	{
		const FRotator Mirada = (Amenaza->GetActorLocation() - GetActorLocation()).Rotation();
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), Mirada, DeltaSeconds, 6.f));
	}
	else
	{
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), Duenio->GetActorRotation(), DeltaSeconds, 3.f));
	}
}

void ANexoDron::IluminarZona()
{
	const bool bOscuro = Duenio->GetActorLocation().Z < 250.f;
	Foco->SetVisibility(true);
	Foco->SetIntensity(bOscuro ? 22000.f : 9000.f);
}

AActor* ANexoDron::BuscarAmenaza() const
{
	TArray<AActor*> Enemigos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoEnemigo::StaticClass(), Enemigos);
	AActor* Mejor = nullptr;
	float MejorDist = 1800.f;
	const FVector Origen = Duenio ? Duenio->GetActorLocation() : GetActorLocation();
	for (AActor* A : Enemigos)
	{
		if (ANexoEnemigo* E = Cast<ANexoEnemigo>(A))
		{
			if (E->Salud <= 0.f) continue;
			const float D = FVector::Dist(Origen, E->GetActorLocation());
			if (D < MejorDist)
			{
				MejorDist = D;
				Mejor = E;
			}
		}
	}
	return Mejor;
}

AActor* ANexoDron::BuscarTerminalCercana() const
{
	TArray<AActor*> Terminales;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoTerminalHackeable::StaticClass(), Terminales);
	AActor* Mejor = nullptr;
	float MejorDist = 900.f;
	for (AActor* A : Terminales)
	{
		if (ANexoTerminalHackeable* T = Cast<ANexoTerminalHackeable>(A))
		{
			if (T->bHackeada) continue;
			const float D = FVector::Dist(GetActorLocation(), T->GetActorLocation());
			if (D < MejorDist)
			{
				MejorDist = D;
				Mejor = T;
			}
		}
	}
	return Mejor;
}

void ANexoDron::AsistirCombate(float DeltaSeconds)
{
	AActor* Amenaza = BuscarAmenaza();
	if (!Amenaza)
	{
		EstadoActual = TEXT("Orbita");
		return;
	}

	EstadoActual = TEXT("Asistencia");
	if (CadenciaDisparo <= 0.f)
	{
		CadenciaDisparo = 0.7f;
		const FVector Dir = (Amenaza->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.Instigator = Duenio;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ANexoProyectil* P = GetWorld()->SpawnActor<ANexoProyectil>(GetActorLocation() + Dir * 40.f, Dir.Rotation(), Params))
		{
			P->Inicializar(Duenio, 8.f, FLinearColor(0.3f, 1.f, 0.7f));
			P->Movimiento->Velocity = Dir * 5000.f;
		}
	}
}

void ANexoDron::EjecutarOrdenContextual()
{
	if (ANexoTerminalHackeable* T = Cast<ANexoTerminalHackeable>(BuscarTerminalCercana()))
	{
		EstadoActual = TEXT("Hackeo");
		T->Hackear(Duenio);
		if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
		{
			GS->MostrarMensaje(FText::FromString(TEXT("NEXO: terminal comprometida.")), 3.f);
		}
		return;
	}

	if (Duenio && Duenio->Hackeo)
	{
		Duenio->Hackeo->ActivarEscaner();
		EstadoActual = TEXT("Escaneo");
		if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
		{
			GS->MostrarMensaje(FText::FromString(TEXT("NEXO: escaneo de sector completado.")), 3.f);
		}
	}
}
