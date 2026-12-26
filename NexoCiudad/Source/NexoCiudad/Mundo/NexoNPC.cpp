#include "NexoNPC.h"
#include "NexoFabricaVisual.h"
#include "NexoGameState.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ANexoNPC::ANexoNPC()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->InitCapsuleSize(38.f, 90.f);
	GetCharacterMovement()->MaxWalkSpeed = 160.f;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ANexoNPC::BeginPlay()
{
	Super::BeginPlay();
	ConstruirVisual(ColorRopa);
}

void ANexoNPC::ConfigurarRutina(const TArray<FVector>& EnRuta, ENexoFaccion EnFaccion, const FLinearColor& Color)
{
	Ruta = EnRuta;
	Faccion = EnFaccion;
	ColorRopa = Color;
}

void ANexoNPC::ConstruirVisual(const FLinearColor& Color)
{
	USceneComponent* Raiz = GetCapsuleComponent();
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCilindro(), FVector(0, 0, -18), FRotator::ZeroRotator, FVector(0.42f, 0.32f, 0.62f), Color);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaEsfera(), FVector(0, 0, 58), FRotator::ZeroRotator, FVector(0.3f), FLinearColor(0.5f, 0.38f, 0.32f));
}

void ANexoNPC::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Ruta.Num() == 0)
	{
		return;
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		if (GS->EstadoCiudad.bToqueDeQueda)
		{
			GetCharacterMovement()->MaxWalkSpeed = 90.f;
		}
	}

	if (Espera > 0.f)
	{
		Espera -= DeltaSeconds;
		return;
	}

	const FVector Destino = Ruta[Indice];
	const FVector Dir = (Destino - GetActorLocation()).GetSafeNormal2D();
	AddMovementInput(Dir, 1.f);
	if (FVector::Dist2D(GetActorLocation(), Destino) < 90.f)
	{
		Indice = (Indice + 1) % Ruta.Num();
		Espera = FMath::FRandRange(0.4f, 2.2f);
	}
}
