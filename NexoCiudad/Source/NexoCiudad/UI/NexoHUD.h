#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "NexoHUD.generated.h"

UCLASS()
class NEXOCIUDAD_API ANexoHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

protected:
	void DibujarBarra(float X, float Y, float W, float H, float Pct, const FLinearColor& Color);
	void DibujarMinimapa(float CX, float CY, float Radio);
	void DibujarBrujula();
	void DibujarTexto(const FString& Texto, float X, float Y, const FLinearColor& Color, float Escala = 1.1f);
};
