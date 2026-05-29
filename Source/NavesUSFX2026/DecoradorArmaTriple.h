// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Decorador.h"
#include "ArmaEnemigo.h"
#include "DecoradorArmaTriple.generated.h"

UCLASS()
class NAVESUSFX2026_API ADecoradorArmaTriple : public ADecorador, public IArmaEnemigo
{
	GENERATED_BODY()

public:
	ADecoradorArmaTriple();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	IArmaEnemigo* ArmaOriginal;

	void SetArmaOriginal(IArmaEnemigo* Arma);
	virtual void Disparar(FVector Posicion, FRotator Rotacion) override;
};
