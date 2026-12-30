#include "NexoEnemigo.h"
#include "NexoFabricaVisual.h"
#include "NexoPersonaje.h"
#include "NexoProyectil.h"
#include "NexoGameState.h"
#include "AIController.h"
#include "Navigation/PathFollowingComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

ANexoEnemigo::ANexoEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCapsuleComponent()->InitCapsuleSize(40.f, 92.f);
	GetCapsuleComponent()->SetCanEverAffectNavigation(false);
	GetCharacterMovement()->MaxWalkSpeed = 340.f;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ANexoEnemigo::BeginPlay()
{
	Super::BeginPlay();
	ConstruirVisual(ColorCuerpo);
}

void ANexoEnemigo::Configurar(ENexoFaccion EnFaccion, const FLinearColor& Color)
{
	Faccion = EnFaccion;
	ColorCuerpo = Color;
}

void ANexoEnemigo::ConstruirVisual(const FLinearColor& Color)
{
	USceneComponent* Raiz = GetCapsuleComponent();
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCilindro(), FVector(0, 0, -16), FRotator::ZeroRotator, FVector(0.5f, 0.36f, 0.68f), Color * 0.25f);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaEsfera(), FVector(0, 0, 60), FRotator::ZeroRotator, FVector(0.34f), Color, 2.5f);
	UNexoFabricaVisual::CrearPieza(this, Raiz, UNexoFabricaVisual::MallaCubo(), FVector(16, 0, 20), FRotator::ZeroRotator, FVector(0.1f, 0.38f, 0.12f), Color, 6.f);
}

void ANexoEnemigo::DetenerRuta()
{
	bPersiguiendo = false;
	TiempoReplan = 0.f;
	if (AAIController* AI = Cast<AAIController>(GetController()))
	{
		AI->StopMovement();
	}
}

void ANexoEnemigo::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Salud <= 0.f)
	{
		if (bPersiguiendo)
		{
			DetenerRuta();
		}
		TiempoVidaTrasMuerte += DeltaSeconds;
		if (TiempoVidaTrasMuerte > 2.5f)
		{
			Destroy();
		}
		return;
	}

	if (TiempoEMP > 0.f)
	{
		TiempoEMP -= DeltaSeconds;
		bDesactivado = TiempoEMP > 0.f;
		if (bDesactivado)
		{
			DetenerRuta();
		}
		return;
	}
	bDesactivado = false;
	PerseguirYDisparar(DeltaSeconds);
}

void ANexoEnemigo::PerseguirYDisparar(float DeltaSeconds)
{
	ANexoPersonaje* Jugador = Cast<ANexoPersonaje>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!Jugador)
	{
		return;
	}

	const float Dist = FVector::Dist(GetActorLocation(), Jugador->GetActorLocation());
	if (Dist < 2800.f)
	{
		TiempoReplan -= DeltaSeconds;
		if (TiempoReplan <= 0.f)
		{
			TiempoReplan = 0.5f;
			bPersiguiendo = true;
			if (AAIController* AI = Cast<AAIController>(GetController()))
			{
				const EPathFollowingRequestResult::Type Resultado = AI->MoveToActor(Jugador, 520.f, true, true, true, nullptr, true);
				if (Resultado == EPathFollowingRequestResult::Failed)
				{
					const FVector Dir = (Jugador->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
					AddMovementInput(Dir, 1.f);
				}
			}
		}
		if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
		{
			if (Dist < 1800.f)
			{
				GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
			}
		}
	}
	else if (bPersiguiendo)
	{
		DetenerRuta();
	}

	Cadencia -= DeltaSeconds;
	if (Dist < 1600.f && Cadencia <= 0.f)
	{
		Cadencia = 1.15f;
		const FVector Origen = GetActorLocation() + FVector(0, 0, 50);
		const FVector Dir = (Jugador->GetActorLocation() + FVector(0, 0, 40) - Origen).GetSafeNormal();
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.Instigator = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		if (ANexoProyectil* P = GetWorld()->SpawnActor<ANexoProyectil>(Origen + Dir * 70.f, Dir.Rotation(), Params))
		{
			P->Inicializar(this, 9.f, ColorCuerpo);
			P->Movimiento->Velocity = Dir * 3800.f;
			P->Movimiento->InitialSpeed = 3800.f;
			P->Movimiento->MaxSpeed = 3800.f;
		}
	}
}

float ANexoEnemigo::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (Salud <= 0.f)
	{
		return 0.f;
	}
	Salud -= DamageAmount;
	if (Salud <= 0.f)
	{
		Salud = 0.f;
		DetenerRuta();
		GetCharacterMovement()->DisableMovement();
		SetActorEnableCollision(false);
		if (ANexoPersonaje* P = Cast<ANexoPersonaje>(UGameplayStatics::GetPlayerPawn(this, 0)))
		{
			if (P->Inventario)
			{
				P->Inventario->AgregarCreditos(35);
			}
			P->Experiencia += 25;
		}
	}
	return DamageAmount;
}

void ANexoEnemigo::MarcarEscaneado(bool bMarcado)
{
	bEscaneado = bMarcado;
}

void ANexoEnemigo::AplicarEMP(float Duracion)
{
	TiempoEMP = Duracion;
	bDesactivado = true;
	DetenerRuta();
}

void ANexoEnemigo::AplicarSobrecarga(float Dano)
{
	TakeDamage(Dano, FDamageEvent(), nullptr, nullptr);
}
