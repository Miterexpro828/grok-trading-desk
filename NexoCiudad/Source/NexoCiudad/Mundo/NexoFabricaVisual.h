#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "NexoFabricaVisual.generated.h"

class UStaticMesh;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UHierarchicalInstancedStaticMeshComponent;
class USceneComponent;
class AActor;

UCLASS()
class NEXOCIUDAD_API UNexoFabricaVisual : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UStaticMesh* MallaCubo();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UStaticMesh* MallaCilindro();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UStaticMesh* MallaEsfera();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UStaticMesh* MallaPlano();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UStaticMesh* MallaCono();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UMaterialInterface* MaterialBase();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UMaterialInterface* MaterialEmisivo();

	UFUNCTION(BlueprintCallable, Category = "Nexo|Visual")
	static UMaterialInstanceDynamic* CrearDinamico(UObject* Outer, const FLinearColor& Color, float Emision = 0.f, float Rugosidad = 0.45f, float Metalico = 0.1f);

	static UStaticMeshComponent* CrearPieza(AActor* Owner, USceneComponent* Padre, UStaticMesh* Malla, const FVector& RelLoc, const FRotator& RelRot, const FVector& Escala, const FLinearColor& Color, float Emision = 0.f, bool bColision = false);

	static UHierarchicalInstancedStaticMeshComponent* CrearHISM(AActor* Owner, USceneComponent* Padre, UStaticMesh* Malla, const FLinearColor& Color, float Emision, bool bColision);
};
