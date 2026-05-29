#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ArmaEnemigo.h"
#include "ArmaNormalEnemigo.generated.h"

UCLASS()
class NAVESUSFX2026_API AArmaNormalEnemigo : public AActor, public IArmaEnemigo
{
	GENERATED_BODY()

public:
	AArmaNormalEnemigo();

protected:
	
	virtual void BeginPlay() override;

public:
	// Se llama cada frame
	virtual void Tick(float DeltaTime) override;

	virtual void Disparar(FVector Posicion, FRotator Rotacion) override;
};