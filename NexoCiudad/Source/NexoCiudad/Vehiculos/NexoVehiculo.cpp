#include "NexoVehiculo.h"
#include "NexoPersonaje.h"
#include "NexoFabricaVisual.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"

ANexoVehiculo::ANexoVehiculo()
{
	PrimaryActorTick.bCanEverTick = true;

	Caja = CreateDefaultSubobject<UBoxComponent>(TEXT("Caja"));
	Caja->InitBoxExtent(FVector(140.f, 70.f, 40.f));
	Caja->SetCollisionProfileName(TEXT("Pawn"));
	RootComponent = Caja;

	Carroceria = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Carroceria"));
	Carroceria->SetupAttachment(RootComponent);
	Carroceria->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Brazo = CreateDefaultSubobject<USpringArmComponent>(TEXT("Brazo"));
	Brazo->SetupAttachment(RootComponent);
	Brazo->TargetArmLength = 520.f;
	Brazo->bUsePawnControlRotation = true;
	Brazo->SocketOffset = FVector(0.f, 0.f, 80.f);

	Camara = CreateDefaultSubobject<UCameraComponent>(TEXT("Camara"));
	Camara->SetupAttachment(Brazo);

	Faro = CreateDefaultSubobject<UPointLightComponent>(TEXT("Faro"));
	Faro->SetupAttachment(RootComponent);
	Faro->SetRelativeLocation(FVector(140.f, 0.f, 10.f));
	Faro->SetIntensity(8000.f);
	Faro->SetAttenuationRadius(1400.f);
	Faro->SetLightColor(FLinearColor(0.7f, 0.9f, 1.f));

	AutoPossessAI = EAutoPossessAI::Disabled;
}

void ANexoVehiculo::BeginPlay()
{
	Super::BeginPlay();
	ConstruirVisual(ColorVehiculo);
}

void ANexoVehiculo::Configurar(bool bJugable, bool bAereo, const FLinearColor& Color)
{
	bEsJugable = bJugable;
	bEsAereo = bAereo;
	ColorVehiculo = Color;
	if (HasActorBegunPlay())
	{
		ConstruirVisual(ColorVehiculo);
	}
}

void ANexoVehiculo::ConstruirVisual(const FLinearColor& Color)
{
	if (UStaticMesh* Cubo = UNexoFabricaVisual::MallaCubo())
	{
		Carroceria->SetStaticMesh(Cubo);
		Carroceria->SetRelativeScale3D(bEsAereo ? FVector(2.2f, 0.9f, 0.35f) : FVector(2.6f, 1.2f, 0.55f));
		if (UMaterialInstanceDynamic* MID = UNexoFabricaVisual::CrearDinamico(this, Color, 1.5f, 0.25f, 0.7f))
		{
			Carroceria->SetMaterial(0, MID);
		}
	}
	UNexoFabricaVisual::CrearPieza(this, RootComponent, UNexoFabricaVisual::MallaCubo(), FVector(0, 0, 38), FRotator::ZeroRotator, FVector(1.2f, 1.0f, 0.35f), Color * 0.4f, 0.4f);
	UNexoFabricaVisual::CrearPieza(this, RootComponent, UNexoFabricaVisual::MallaEsfera(), FVector(120, 40, -10), FRotator::ZeroRotator, FVector(0.28f), FLinearColor(0.02f, 0.02f, 0.02f));
	UNexoFabricaVisual::CrearPieza(this, RootComponent, UNexoFabricaVisual::MallaEsfera(), FVector(120, -40, -10), FRotator::ZeroRotator, FVector(0.28f), FLinearColor(0.02f, 0.02f, 0.02f));
}

void ANexoVehiculo::Ocupar(ANexoPersonaje* Conductor)
{
	ConductorActual = Conductor;
	bSigueRuta = false;
}

void ANexoVehiculo::Desocupar()
{
	ConductorActual = nullptr;
	Velocidad = 0.f;
}

void ANexoVehiculo::SeguirRuta(const TArray<FVector>& Puntos, float EnVelocidad)
{
	Ruta = Puntos;
	VelocidadRuta = EnVelocidad;
	IndiceRuta = 0;
	bSigueRuta = Puntos.Num() > 1;
}

void ANexoVehiculo::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("AcelerarVehiculo"), this, &ANexoVehiculo::Acelerar);
	PlayerInputComponent->BindAxis(TEXT("GirarVehiculo"), this, &ANexoVehiculo::Girar);
	PlayerInputComponent->BindAxis(TEXT("MirarYaw"), this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis(TEXT("MirarPitch"), this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAction(TEXT("Vehiculo"), IE_Pressed, this, &ANexoVehiculo::Salir);
}

void ANexoVehiculo::Acelerar(float Valor) { EntradaAcelerar = Valor; }
void ANexoVehiculo::Girar(float Valor) { EntradaGiro = Valor; }

void ANexoVehiculo::Salir()
{
	if (ConductorActual)
	{
		ConductorActual->SalirVehiculo();
	}
}

void ANexoVehiculo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bSigueRuta && !ConductorActual)
	{
		TickRuta(DeltaSeconds);
		return;
	}

	if (!ConductorActual)
	{
		return;
	}

	Velocidad = FMath::FInterpTo(Velocidad, EntradaAcelerar * (bEsAereo ? 2800.f : 2200.f), DeltaSeconds, 2.2f);
	AddActorWorldOffset(GetActorForwardVector() * Velocidad * DeltaSeconds, true);
	AddActorWorldRotation(FRotator(0.f, EntradaGiro * 70.f * DeltaSeconds, 0.f));
	if (bEsAereo)
	{
		AddActorWorldOffset(FVector(0.f, 0.f, EntradaAcelerar * 200.f * DeltaSeconds), true);
	}
}

void ANexoVehiculo::TickRuta(float DeltaSeconds)
{
	if (!Ruta.IsValidIndex(IndiceRuta))
	{
		IndiceRuta = 0;
	}
	const FVector Destino = Ruta[IndiceRuta];
	const FVector Actual = GetActorLocation();
	const FVector Dir = (Destino - Actual).GetSafeNormal();
	SetActorLocation(Actual + Dir * VelocidadRuta * DeltaSeconds);
	if (!Dir.IsNearlyZero())
	{
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), Dir.Rotation(), DeltaSeconds, 3.f));
	}
	if (FVector::Dist(Actual, Destino) < 180.f)
	{
		IndiceRuta = (IndiceRuta + 1) % Ruta.Num();
	}
}
