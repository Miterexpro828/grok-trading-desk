#include "NexoSistemaMisiones.h"
#include "NexoGameInstance.h"
#include "NexoGameState.h"
#include "Kismet/GameplayStatics.h"

UNexoSistemaMisiones::UNexoSistemaMisiones()
{
	PrimaryComponentTick.bCanEverTick = false;
}

static FNexoObjetivoMision Obj(FName Id, const TCHAR* Texto, const FVector& Loc)
{
	FNexoObjetivoMision O;
	O.Id = Id;
	O.Texto = FText::FromString(Texto);
	O.Ubicacion = Loc;
	return O;
}

void UNexoSistemaMisiones::SembrarCampana()
{
	Misiones.Reset();

	FNexoMision Principal;
	Principal.Id = TEXT("nucleo_robado");
	Principal.Titulo = FText::FromString(TEXT("El nucleo robado"));
	Principal.Resumen = FText::FromString(TEXT("Un nucleo de datos de Aurora desaparecio en Puerto Neon. Recuperalo y decide quien controla el distrito."));
	Principal.Estado = ENexoEstadoMision::Activa;
	Principal.bEsPrincipal = true;
	Principal.RecompensaCreditos = 1200;
	Principal.RecompensaExperiencia = 400;
	Principal.Objetivos.Add(Obj(TEXT("llegar_callejon"), TEXT("Llega al callejon de servicio bajo la autopista"), FVector(1800.f, -900.f, 120.f)));
	Principal.Objetivos.Add(Obj(TEXT("hackear_terminal"), TEXT("Hackea la terminal de mantenimiento"), FVector(2100.f, -1200.f, 140.f)));
	Principal.Objetivos.Add(Obj(TEXT("decidir"), TEXT("Elige a quien entregar el nucleo (F1 Aurora / F2 Kurogane / F3 Nexo Libre)"), FVector(2100.f, -1200.f, 140.f)));
	Principal.Objetivos.Add(Obj(TEXT("sobrevivir"), TEXT("Sobrevive a la emboscada del distrito"), FVector(0.f, 0.f, 120.f)));
	Principal.Objetivos.Add(Obj(TEXT("extraer"), TEXT("Extrae hacia la plaza de neon"), FVector(-400.f, 600.f, 120.f)));
	Misiones.Add(Principal);

	FNexoMision Contrato;
	Contrato.Id = TEXT("contrato_lluvia");
	Contrato.Titulo = FText::FromString(TEXT("Contrato: ecos bajo la lluvia"));
	Contrato.Resumen = FText::FromString(TEXT("La Vigilia paga por desactivar tres nodos de interferencia en los tejados bajos."));
	Contrato.Estado = ENexoEstadoMision::Disponible;
	Contrato.bEsPrincipal = false;
	Contrato.RecompensaCreditos = 450;
	Contrato.RecompensaExperiencia = 150;
	Contrato.Objetivos.Add(Obj(TEXT("nodo_1"), TEXT("Desactiva el nodo del mercado"), FVector(-1600.f, 400.f, 140.f)));
	Contrato.Objetivos.Add(Obj(TEXT("nodo_2"), TEXT("Desactiva el nodo del puente"), FVector(900.f, 1600.f, 420.f)));
	Contrato.Objetivos.Add(Obj(TEXT("nodo_3"), TEXT("Desactiva el nodo del muelle"), FVector(-2200.f, -1800.f, 140.f)));
	Misiones.Add(Contrato);

	MisionActivaId = Principal.Id;
	PasoNarrativo = 0;
}

FNexoMision* UNexoSistemaMisiones::Buscar(FName Id)
{
	for (FNexoMision& M : Misiones)
	{
		if (M.Id == Id) return &M;
	}
	return nullptr;
}

const FNexoMision* UNexoSistemaMisiones::Buscar(FName Id) const
{
	for (const FNexoMision& M : Misiones)
	{
		if (M.Id == Id) return &M;
	}
	return nullptr;
}

bool UNexoSistemaMisiones::ActivarMision(FName Id)
{
	if (FNexoMision* M = Buscar(Id))
	{
		M->Estado = ENexoEstadoMision::Activa;
		MisionActivaId = Id;
		OnMisionActualizada.Broadcast(Id);
		return true;
	}
	return false;
}

void UNexoSistemaMisiones::MarcarObjetivo(FNexoMision& Mision, int32 Indice)
{
	if (Mision.Objetivos.IsValidIndex(Indice))
	{
		Mision.Objetivos[Indice].bCompletado = true;
	}
	OnMisionActualizada.Broadcast(Mision.Id);
}

bool UNexoSistemaMisiones::CompletarObjetivo(FName IdMision, FName IdObjetivo)
{
	if (FNexoMision* M = Buscar(IdMision))
	{
		for (FNexoObjetivoMision& O : M->Objetivos)
		{
			if (O.Id == IdObjetivo)
			{
				O.bCompletado = true;
				OnMisionActualizada.Broadcast(IdMision);
				return true;
			}
		}
	}
	return false;
}

FNexoMision UNexoSistemaMisiones::ObtenerMisionActiva() const
{
	if (const FNexoMision* M = Buscar(MisionActivaId))
	{
		return *M;
	}
	return FNexoMision();
}

FNexoObjetivoMision UNexoSistemaMisiones::ObtenerObjetivoActual() const
{
	if (const FNexoMision* M = Buscar(MisionActivaId))
	{
		for (const FNexoObjetivoMision& O : M->Objetivos)
		{
			if (!O.bCompletado)
			{
				return O;
			}
		}
	}
	return FNexoObjetivoMision();
}

FText UNexoSistemaMisiones::TextoDecision() const
{
	if (!bEsperandoDecision)
	{
		return FText::GetEmpty();
	}
	return FText::FromString(TEXT("DECISION: F1 entregar a Aurora  |  F2 vender a Kurogane  |  F3 filtrar a Nexo Libre"));
}

void UNexoSistemaMisiones::AvanzarTrasHackeo()
{
	if (FNexoMision* M = Buscar(TEXT("nucleo_robado")))
	{
		MarcarObjetivo(*M, 0);
		MarcarObjetivo(*M, 1);
		PasoNarrativo = 2;
		bEsperandoDecision = true;
		if (ANexoGameState* GS = GetWorld() ? GetWorld()->GetGameState<ANexoGameState>() : nullptr)
		{
			GS->MostrarMensaje(FText::FromString(TEXT("Nucleo recuperado. El distrito espera tu decision.")), 6.f);
		}
	}
}

void UNexoSistemaMisiones::ResolverDecision(int32 Indice)
{
	if (!bEsperandoDecision)
	{
		return;
	}

	UNexoGameInstance* GI = Cast<UNexoGameInstance>(UGameplayStatics::GetGameInstance(this));
	ANexoGameState* GS = GetWorld() ? GetWorld()->GetGameState<ANexoGameState>() : nullptr;
	if (!GI)
	{
		return;
	}

	bEsperandoDecision = false;
	if (FNexoMision* M = Buscar(TEXT("nucleo_robado")))
	{
		MarcarObjetivo(*M, 2);
	}

	if (Indice == 0)
	{
		GI->AjustarReputacion(ENexoFaccion::Aurora, 25.f);
		GI->AjustarReputacion(ENexoFaccion::Kurogane, -15.f);
		GI->EstadoCiudad.ControlDistrito = ENexoFaccion::Aurora;
		GI->EstadoCiudad.IntensidadNeon = 1.25f;
		GI->EstadoCiudad.bApagonSector = false;
		if (GS) GS->MostrarMensaje(FText::FromString(TEXT("Aurora toma Puerto Neon. Los hologramas corporativos inundan las torres.")), 6.f);
	}
	else if (Indice == 1)
	{
		GI->AjustarReputacion(ENexoFaccion::Kurogane, 25.f);
		GI->AjustarReputacion(ENexoFaccion::Vigilia, -20.f);
		GI->EstadoCiudad.ControlDistrito = ENexoFaccion::Kurogane;
		GI->EstadoCiudad.bToqueDeQueda = true;
		GI->EstadoCiudad.IntensidadNeon = 0.7f;
		if (GS) GS->MostrarMensaje(FText::FromString(TEXT("Kurogane impone toque de queda. Las calles se vacian y el neon baja.")), 6.f);
	}
	else
	{
		GI->AjustarReputacion(ENexoFaccion::NexoLibre, 30.f);
		GI->AjustarReputacion(ENexoFaccion::Aurora, -20.f);
		GI->EstadoCiudad.ControlDistrito = ENexoFaccion::NexoLibre;
		GI->EstadoCiudad.bApagonSector = true;
		GI->EstadoCiudad.bPuentesAbiertos = false;
		GI->EstadoCiudad.IntensidadNeon = 0.45f;
		if (GS) GS->MostrarMensaje(FText::FromString(TEXT("Filtraste el nucleo. Un apagon recorre el sector y los puentes se cierran.")), 6.f);
	}

	if (GS)
	{
		GS->EstadoCiudad = GI->EstadoCiudad;
		GS->EstablecerAlerta(ENexoEstadoAlerta::Combate);
	}
	PasoNarrativo = 3;
}

void UNexoSistemaMisiones::AvanzarTrasCombate()
{
	if (FNexoMision* M = Buscar(TEXT("nucleo_robado")))
	{
		MarcarObjetivo(*M, 3);
		PasoNarrativo = 4;
	}
	if (ANexoGameState* GS = GetWorld() ? GetWorld()->GetGameState<ANexoGameState>() : nullptr)
	{
		GS->EstablecerAlerta(ENexoEstadoAlerta::Exploracion);
		GS->MostrarMensaje(FText::FromString(TEXT("Emboscada rota. Extrae hacia la plaza de neon.")), 5.f);
	}
}

void UNexoSistemaMisiones::AvanzarTrasExtraccion()
{
	if (FNexoMision* M = Buscar(TEXT("nucleo_robado")))
	{
		MarcarObjetivo(*M, 4);
		M->Estado = ENexoEstadoMision::Completada;
		OnMisionActualizada.Broadcast(M->Id);
	}
	PasoNarrativo = 5;
	if (ANexoGameState* GS = GetWorld() ? GetWorld()->GetGameState<ANexoGameState>() : nullptr)
	{
		GS->MostrarMensaje(FText::FromString(TEXT("Mision principal completada. Puerto Neon ya no es el mismo.")), 8.f);
	}
}
