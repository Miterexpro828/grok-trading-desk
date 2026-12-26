#pragma once

#include "CoreMinimal.h"
#include "NexoTipos.generated.h"

UENUM(BlueprintType)
enum class ENexoFaccion : uint8
{
	Neutral		UMETA(DisplayName = "Neutral"),
	Aurora		UMETA(DisplayName = "Consorcio Aurora"),
	Kurogane	UMETA(DisplayName = "Kurogane-Kai"),
	Vigilia		UMETA(DisplayName = "Vigilia Municipal"),
	NexoLibre	UMETA(DisplayName = "Nexo Libre")
};

UENUM(BlueprintType)
enum class ENexoEstadoAlerta : uint8
{
	Exploracion	UMETA(DisplayName = "Exploracion"),
	Sigilo		UMETA(DisplayName = "Sigilo"),
	Combate		UMETA(DisplayName = "Combate")
};

UENUM(BlueprintType)
enum class ENexoHabilidadHackeo : uint8
{
	EscanerCuantico		UMETA(DisplayName = "Escaner Cuantico"),
	PulsoEMP			UMETA(DisplayName = "Pulso EMP"),
	EscudoFase			UMETA(DisplayName = "Escudo de Fase"),
	SobrecargaRedes		UMETA(DisplayName = "Sobrecarga de Redes")
};

UENUM(BlueprintType)
enum class ENexoTipoObjeto : uint8
{
	Consumible	UMETA(DisplayName = "Consumible"),
	Arma		UMETA(DisplayName = "Arma"),
	Implante	UMETA(DisplayName = "Implante"),
	Mision		UMETA(DisplayName = "Objeto de mision"),
	Credito		UMETA(DisplayName = "Creditos")
};

UENUM(BlueprintType)
enum class ENexoEstadoMision : uint8
{
	Bloqueada	UMETA(DisplayName = "Bloqueada"),
	Disponible	UMETA(DisplayName = "Disponible"),
	Activa		UMETA(DisplayName = "Activa"),
	Completada	UMETA(DisplayName = "Completada"),
	Fallida		UMETA(DisplayName = "Fallida")
};

UENUM(BlueprintType)
enum class ENexoClima : uint8
{
	Despejado	UMETA(DisplayName = "Despejado"),
	Llovizna	UMETA(DisplayName = "Llovizna"),
	Lluvia		UMETA(DisplayName = "Lluvia"),
	Tormenta	UMETA(DisplayName = "Tormenta")
};

UENUM(BlueprintType)
enum class ENexoVistaCamara : uint8
{
	TerceraPersona	UMETA(DisplayName = "Tercera persona"),
	PrimeraPersona	UMETA(DisplayName = "Primera persona")
};

USTRUCT(BlueprintType)
struct FNexoObjetoInventario
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	FName Id = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	FText Nombre;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	FText Descripcion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	ENexoTipoObjeto Tipo = ENexoTipoObjeto::Consumible;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	int32 Cantidad = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventario")
	int32 Valor = 0;
};

USTRUCT(BlueprintType)
struct FNexoImplante
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	FName Id = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	FText Nombre;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	FText Descripcion;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	int32 Coste = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	bool bDesbloqueado = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	float BonusSalud = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	float BonusEnergia = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	float BonusDano = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Implantes")
	float BonusVelocidad = 0.f;
};

USTRUCT(BlueprintType)
struct FNexoObjetivoMision
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FName Id = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FText Texto;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FVector Ubicacion = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	bool bCompletado = false;
};

USTRUCT(BlueprintType)
struct FNexoMision
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FName Id = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FText Titulo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	FText Resumen;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	ENexoEstadoMision Estado = ENexoEstadoMision::Disponible;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	TArray<FNexoObjetivoMision> Objetivos;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	int32 RecompensaCreditos = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	int32 RecompensaExperiencia = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mision")
	bool bEsPrincipal = true;
};

USTRUCT(BlueprintType)
struct FNexoEstadoCiudad
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ciudad")
	bool bApagonSector = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ciudad")
	bool bToqueDeQueda = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ciudad")
	bool bPuentesAbiertos = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ciudad")
	ENexoFaccion ControlDistrito = ENexoFaccion::Vigilia;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ciudad")
	float IntensidadNeon = 1.f;
};
