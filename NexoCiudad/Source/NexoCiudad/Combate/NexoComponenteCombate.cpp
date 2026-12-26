#include "NexoComponenteCombate.h"
#include "NexoPersonaje.h"
#include "NexoProyectil.h"
#include "NexoImplantesComponent.h"
#include "NexoGameState.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

UNexoComponenteCombate::UNexoComponenteCombate()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UNexoComponenteCombate::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	Cadencia = FMath::Max(0.f, Cadencia - DeltaTime);
	EnfriamientoCuerpo = FMath::Max(0.f, EnfriamientoCuerpo - DeltaTime);
}

void UNexoComponenteCombate::Disparar()
{
	ANexoPersonaje* P = Cast<ANexoPersonaje>(GetOwner());
	if (!P || Cadencia > 0.f || !P->ConsumirEnergia(3.5f))
	{
		return;
	}

	Cadencia = 0.14f;
	UCameraComponent* Cam = P->ObtenerCamaraActiva();
	const FVector Origen = Cam ? Cam->GetComponentLocation() : P->GetActorLocation() + FVector(0, 0, 60);
	const FVector Dir = Cam ? Cam->GetForwardVector() : P->GetActorForwardVector();

	FActorSpawnParameters Params;
	Params.Owner = P;
	Params.Instigator = P;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ANexoProyectil* Proy = GetWorld()->SpawnActor<ANexoProyectil>(Origen + Dir * 80.f, Dir.Rotation(), Params))
	{
		const float Bonus = P->Implantes ? P->Implantes->BonusDano() : 0.f;
		Proy->Inicializar(P, DanoArma + Bonus, FLinearColor(0.15f, 0.95f, 1.f));
		Proy->Movimiento->Velocity = Dir * Proy->Movimiento->InitialSpeed;
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
	}
}

void UNexoComponenteCombate::GolpeCuerpoACuerpo()
{
	ANexoPersonaje* P = Cast<ANexoPersonaje>(GetOwner());
	if (!P || EnfriamientoCuerpo > 0.f)
	{
		return;
	}
	EnfriamientoCuerpo = 0.55f;

	const FVector Inicio = P->GetActorLocation();
	const FVector Fin = Inicio + P->GetActorForwardVector() * 180.f;
	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(NexoCuerpo), false, P);
	if (GetWorld()->SweepSingleByChannel(Hit, Inicio, Fin, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(55.f), Params))
	{
		const float Bonus = P->Implantes ? P->Implantes->BonusDano() : 0.f;
		UGameplayStatics::ApplyDamage(Hit.GetActor(), DanoCuerpo + Bonus, P->GetController(), P, nullptr);
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
	}
}
