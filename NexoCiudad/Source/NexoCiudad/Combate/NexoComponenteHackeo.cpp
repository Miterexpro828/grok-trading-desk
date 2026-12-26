#include "NexoComponenteHackeo.h"
#include "NexoPersonaje.h"
#include "NexoEnemigo.h"
#include "NexoTerminalHackeable.h"
#include "NexoGameState.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

UNexoComponenteHackeo::UNexoComponenteHackeo()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UNexoComponenteHackeo::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	EnfriamientoEMP = FMath::Max(0.f, EnfriamientoEMP - DeltaTime);
	EnfriamientoEscudo = FMath::Max(0.f, EnfriamientoEscudo - DeltaTime);
	EnfriamientoSobrecarga = FMath::Max(0.f, EnfriamientoSobrecarga - DeltaTime);

	if (bEscudoActivo)
	{
		TiempoEscudo -= DeltaTime;
		if (TiempoEscudo <= 0.f)
		{
			bEscudoActivo = false;
		}
	}

	if (bEscanerActivo)
	{
		TiempoEscaner -= DeltaTime;
		if (TiempoEscaner <= 0.f)
		{
			bEscanerActivo = false;
		}
	}
}

bool UNexoComponenteHackeo::ConsumirEnergia(float Coste)
{
	if (ANexoPersonaje* P = Cast<ANexoPersonaje>(GetOwner()))
	{
		return P->ConsumirEnergia(Coste);
	}
	return false;
}

bool UNexoComponenteHackeo::ActivarEscaner()
{
	if (!ConsumirEnergia(8.f))
	{
		return false;
	}
	bEscanerActivo = true;
	TiempoEscaner = 8.f;

	TArray<AActor*> Terminales;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoTerminalHackeable::StaticClass(), Terminales);
	for (AActor* A : Terminales)
	{
		if (ANexoTerminalHackeable* T = Cast<ANexoTerminalHackeable>(A))
		{
			T->MarcarEscaneado(true);
		}
	}

	TArray<AActor*> Enemigos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoEnemigo::StaticClass(), Enemigos);
	for (AActor* A : Enemigos)
	{
		if (ANexoEnemigo* E = Cast<ANexoEnemigo>(A))
		{
			E->MarcarEscaneado(true);
		}
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(TEXT("Escaner cuantico activo: terminales y hostiles revelados.")), 3.f);
		GS->EstablecerAlerta(ENexoEstadoAlerta::Sigilo);
	}
	return true;
}

bool UNexoComponenteHackeo::ActivarPulsoEMP()
{
	if (EnfriamientoEMP > 0.f || !ConsumirEnergia(22.f))
	{
		return false;
	}
	EnfriamientoEMP = 9.f;

	const FVector Origen = GetOwner()->GetActorLocation();
	TArray<FOverlapResult> Hits;
	FCollisionShape Esfera = FCollisionShape::MakeSphere(900.f);
	GetWorld()->OverlapMultiByChannel(Hits, Origen, FQuat::Identity, ECC_Pawn, Esfera);

	int32 Afectados = 0;
	for (const FOverlapResult& Hit : Hits)
	{
		if (ANexoEnemigo* E = Cast<ANexoEnemigo>(Hit.GetActor()))
		{
			E->AplicarEMP(3.5f);
			++Afectados;
		}
	}

	DrawDebugSphere(GetWorld(), Origen, 900.f, 24, FColor::Cyan, false, 1.2f);
	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(FString::Printf(TEXT("Pulso EMP: %d sistemas interrumpidos."), Afectados)), 3.f);
	}
	return true;
}

bool UNexoComponenteHackeo::ActivarEscudoFase()
{
	if (EnfriamientoEscudo > 0.f || !ConsumirEnergia(18.f))
	{
		return false;
	}
	bEscudoActivo = true;
	TiempoEscudo = 4.5f;
	EnfriamientoEscudo = 12.f;
	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(TEXT("Escudo de fase en linea.")), 2.5f);
	}
	return true;
}

bool UNexoComponenteHackeo::ActivarSobrecarga()
{
	if (EnfriamientoSobrecarga > 0.f || !ConsumirEnergia(26.f))
	{
		return false;
	}
	EnfriamientoSobrecarga = 14.f;

	TArray<AActor*> Enemigos;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ANexoEnemigo::StaticClass(), Enemigos);
	int32 Afectados = 0;
	const FVector Origen = GetOwner()->GetActorLocation();
	for (AActor* A : Enemigos)
	{
		if (ANexoEnemigo* E = Cast<ANexoEnemigo>(A))
		{
			if (FVector::Dist(Origen, E->GetActorLocation()) < 1400.f)
			{
				E->AplicarSobrecarga(22.f);
				++Afectados;
			}
		}
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(FString::Printf(TEXT("Sobrecarga de redes: %d objetivos quemados."), Afectados)), 3.f);
		GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
	}
	return true;
}

bool UNexoComponenteHackeo::HackearActor(AActor* Objetivo)
{
	if (ANexoTerminalHackeable* T = Cast<ANexoTerminalHackeable>(Objetivo))
	{
		if (!ConsumirEnergia(12.f))
		{
			return false;
		}
		return T->Hackear(Cast<APawn>(GetOwner()));
	}
	if (ANexoEnemigo* E = Cast<ANexoEnemigo>(Objetivo))
	{
		if (!ConsumirEnergia(16.f))
		{
			return false;
		}
		E->AplicarEMP(5.f);
		return true;
	}
	return false;
}
