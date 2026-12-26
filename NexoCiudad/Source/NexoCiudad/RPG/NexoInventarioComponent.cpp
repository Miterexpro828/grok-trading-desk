#include "NexoInventarioComponent.h"

UNexoInventarioComponent::UNexoInventarioComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UNexoInventarioComponent::SembrarKitInicial()
{
	Objetos.Reset();

	FNexoObjetoInventario Estimulante;
	Estimulante.Id = TEXT("estimulante");
	Estimulante.Nombre = FText::FromString(TEXT("Estimulante neural"));
	Estimulante.Descripcion = FText::FromString(TEXT("Restaura 40 de salud."));
	Estimulante.Tipo = ENexoTipoObjeto::Consumible;
	Estimulante.Cantidad = 3;
	Estimulante.Valor = 40;
	AgregarObjeto(Estimulante);

	FNexoObjetoInventario Celda;
	Celda.Id = TEXT("celda");
	Celda.Nombre = FText::FromString(TEXT("Celda de energia"));
	Celda.Descripcion = FText::FromString(TEXT("Restaura 35 de energia."));
	Celda.Tipo = ENexoTipoObjeto::Consumible;
	Celda.Cantidad = 3;
	Celda.Valor = 35;
	AgregarObjeto(Celda);

	FNexoObjetoInventario Nucleo;
	Nucleo.Id = TEXT("nucleo_datos");
	Nucleo.Nombre = FText::FromString(TEXT("Nucleo de datos"));
	Nucleo.Descripcion = FText::FromString(TEXT("Fragmento cifrado del Consorcio Aurora."));
	Nucleo.Tipo = ENexoTipoObjeto::Mision;
	Nucleo.Cantidad = 0;
	Nucleo.Valor = 0;
	AgregarObjeto(Nucleo);
}

void UNexoInventarioComponent::AgregarObjeto(const FNexoObjetoInventario& Objeto)
{
	for (FNexoObjetoInventario& Existente : Objetos)
	{
		if (Existente.Id == Objeto.Id)
		{
			Existente.Cantidad += Objeto.Cantidad;
			return;
		}
	}
	Objetos.Add(Objeto);
}

bool UNexoInventarioComponent::ConsumirObjeto(FName Id)
{
	for (FNexoObjetoInventario& Existente : Objetos)
	{
		if (Existente.Id == Id && Existente.Cantidad > 0)
		{
			Existente.Cantidad -= 1;
			return true;
		}
	}
	return false;
}

bool UNexoInventarioComponent::GastarCreditos(int32 Cantidad)
{
	if (Creditos < Cantidad)
	{
		return false;
	}
	Creditos -= Cantidad;
	return true;
}

void UNexoInventarioComponent::AgregarCreditos(int32 Cantidad)
{
	Creditos = FMath::Max(0, Creditos + Cantidad);
}

int32 UNexoInventarioComponent::ContarObjeto(FName Id) const
{
	for (const FNexoObjetoInventario& Existente : Objetos)
	{
		if (Existente.Id == Id)
		{
			return Existente.Cantidad;
		}
	}
	return 0;
}
