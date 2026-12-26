#include "NexoOndaProcedural.h"
#include "Sound/SoundGroups.h"

UNexoOndaProcedural::UNexoOndaProcedural(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	Rng.Initialize(1337);
	NumChannels = 1;
	SampleRate = 22050;
	Duration = 10000.f;
	SoundGroup = SOUNDGROUP_Default;
	bLooping = true;
}

void UNexoOndaProcedural::Configurar(ENexoCapaAudio EnCapa, int32 EnSampleRate)
{
	Capa = EnCapa;
	SampleRateLocal = EnSampleRate;
	SampleRate = EnSampleRate;
	NumChannels = 1;
	Duration = 10000.f;
	bLooping = true;
}

void UNexoOndaProcedural::EstablecerIntensidad(float EnIntensidad)
{
	Intensidad = FMath::Clamp(EnIntensidad, 0.f, 1.f);
}

int32 UNexoOndaProcedural::OnGeneratePCMAudio(TArray<uint8>& OutAudio, int32 NumSamples)
{
	OutAudio.SetNumUninitialized(NumSamples * sizeof(int16));
	int16* Destino = reinterpret_cast<int16*>(OutAudio.GetData());
	const float Dt = 1.f / float(SampleRateLocal);

	float FreqA = 110.f;
	float FreqB = 164.8f;
	float FreqC = 220.f;
	if (Capa == ENexoCapaAudio::Sigilo)
	{
		FreqA = 73.4f; FreqB = 98.f; FreqC = 146.8f;
	}
	else if (Capa == ENexoCapaAudio::Combate)
	{
		FreqA = 82.4f; FreqB = 123.5f; FreqC = 246.9f;
	}

	for (int32 i = 0; i < NumSamples; ++i)
	{
		float Muestra = 0.f;
		if (Capa == ENexoCapaAudio::Lluvia)
		{
			Muestra = (Rng.FRand() * 2.f - 1.f) * 0.18f;
			Muestra += FMath::Sin(FaseA) * 0.02f;
			FaseA += 2.f * PI * 40.f * Dt;
		}
		else if (Capa == ENexoCapaAudio::Ciudad)
		{
			Muestra = (Rng.FRand() * 2.f - 1.f) * 0.04f;
			Muestra += FMath::Sin(FaseA) * 0.03f;
			FaseA += 2.f * PI * 55.f * Dt;
		}
		else
		{
			const float Env = 0.55f + 0.45f * FMath::Sin(FaseC * 0.25f);
			Muestra += FMath::Sin(FaseA) * 0.16f * Env;
			Muestra += FMath::Sin(FaseB) * 0.10f;
			Muestra += FMath::Sin(FaseC) * 0.06f;
			if (Capa == ENexoCapaAudio::Combate)
			{
				Muestra += ((FMath::Sin(FaseA * 0.5f) > 0.f) ? 0.05f : -0.05f);
			}
			FaseA += 2.f * PI * FreqA * Dt;
			FaseB += 2.f * PI * FreqB * Dt;
			FaseC += 2.f * PI * FreqC * Dt;
		}

		Muestra *= Intensidad;
		Destino[i] = int16(FMath::Clamp(Muestra, -1.f, 1.f) * 32767.f);
	}
	return NumSamples;
}
