#include "NexoTerminalHackeable.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "NexoFabricaVisual.h"
#include "NexoPersonaje.h"
#include "NexoSistemaMisiones.h"
#include "NexoGameState.h"
#include "NexoDron.h"

ANexoTerminalHackeable::ANexoTerminalHackeable()
{
	PrimaryActorTick.bCanEverTick = true;

	Caja = CreateDefaultSubobject<UBoxComponent>(TEXT("Caja"));
	Caja->InitBoxExtent(FVector(40.f, 28.f, 70.f));
	Caja->SetCollisionProfileName(TEXT("BlockAll"));
	RootComponent = Caja;

	Malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Malla"));
	Malla->SetupAttachment(RootComponent);
	Malla->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Luz = CreateDefaultSubobject<UPointLightComponent>(TEXT("Luz"));
	Luz->SetupAttachment(RootComponent);
	Luz->SetRelativeLocation(FVector(0.f, 0.f, 80.f));
	Luz->SetIntensity(4000.f);
	Luz->SetAttenuationRadius(500.f);
	Luz->SetLightColor(FLinearColor(1.f, 0.2f, 0.75f));
}

void ANexoTerminalHackeable::BeginPlay()
{
	Super::BeginPlay();
	if (UStaticMesh* Cubo = UNexoFabricaVisual::MallaCubo())
	{
		Malla->SetStaticMesh(Cubo);
		Malla->SetRelativeScale3D(FVector(0.45f, 0.28f, 1.2f));
		if (UMaterialInstanceDynamic* MID = UNexoFabricaVisual::CrearDinamico(this, FLinearColor(0.9f, 0.15f, 0.7f), 8.f))
		{
			Malla->SetMaterial(0, MID);
		}
	}
}

void ANexoTerminalHackeable::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const float Pulso = 0.65f + 0.35f * FMath::Sin(GetWorld()->TimeSeconds * (bHackeada ? 2.f : 6.f));
	Luz->SetIntensity((bEscaneada ? 7000.f : 3800.f) * Pulso);
	if (bHackeada)
	{
		Luz->SetLightColor(FLinearColor(0.1f, 1.f, 0.55f));
	}
	else if (bEscaneada)
	{
		Luz->SetLightColor(FLinearColor(0.2f, 0.9f, 1.f));
	}
}

bool ANexoTerminalHackeable::Hackear(APawn* Hacker)
{
	if (bHackeada)
	{
		return false;
	}
	bHackeada = true;

	ANexoPersonaje* P = Cast<ANexoPersonaje>(Hacker);
	if (!P)
	{
		P = Cast<ANexoPersonaje>(GetWorld()->GetFirstPlayerController() ? GetWorld()->GetFirstPlayerController()->GetPawn() : nullptr);
	}

	if (P && P->Misiones)
	{
		if (bEsPrincipal)
		{
			P->Misiones->AvanzarTrasHackeo();
			if (P->Inventario)
			{
				FNexoObjetoInventario Nucleo;
				Nucleo.Id = TEXT("nucleo_datos");
				Nucleo.Nombre = FText::FromString(TEXT("Nucleo de datos"));
				Nucleo.Tipo = ENexoTipoObjeto::Mision;
				Nucleo.Cantidad = 1;
				P->Inventario->AgregarObjeto(Nucleo);
			}
		}
		else
		{
			if (IdTerminal == TEXT("nodo_1")) P->Misiones->CompletarObjetivo(TEXT("contrato_lluvia"), TEXT("nodo_1"));
			if (IdTerminal == TEXT("nodo_2")) P->Misiones->CompletarObjetivo(TEXT("contrato_lluvia"), TEXT("nodo_2"));
			if (IdTerminal == TEXT("nodo_3")) P->Misiones->CompletarObjetivo(TEXT("contrato_lluvia"), TEXT("nodo_3"));
			if (P->Inventario) P->Inventario->AgregarCreditos(80);
		}
	}

	if (ANexoGameState* GS = GetWorld()->GetGameState<ANexoGameState>())
	{
		GS->MostrarMensaje(FText::FromString(TEXT("Terminal hackeada. NEXO confirma acceso.")), 3.5f);
	}
	return true;
}

void ANexoTerminalHackeable::MarcarEscaneado(bool bMarcado)
{
	bEscaneada = bMarcado;
}
