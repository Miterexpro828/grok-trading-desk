#pragma once

#include "CoreMinimal.h"
#include "Sound/SoundWaveProcedural.h"
#include "NexoOndaProcedural.generated.h"

UENUM()
enum class ENexoCapaAudio : uint8
{
	Exploracion,
	Sigilo,
	Combate,
	Lluvia,
	Ciudad
};

UCLASS()
class NEXOCIUDAD_API UNexoOndaProcedural : public USoundWaveProcedural
{
	GENERATED_BODY()

public:
	UNexoOndaProcedural(const FObjectInitializer& ObjectInitializer);

	void Configurar(ENexoCapaAudio EnCapa, int32 EnSampleRate = 22050);
	void EstablecerIntensidad(float EnIntensidad);

	virtual int32 OnGeneratePCMAudio(TArray<uint8>& OutAudio, int32 NumSamples) override;

protected:
	ENexoCapaAudio Capa = ENexoCapaAudio::Exploracion;
	float Intensidad = 0.6f;
	float FaseA = 0.f;
	float FaseB = 0.f;
	float FaseC = 0.f;
	int32 SampleRateLocal = 22050;
	FRandomStream Rng;
};
