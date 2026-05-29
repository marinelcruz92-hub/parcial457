// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Decorador.h"
#include "NavesUSFX2026Projectile.h"
#include "DecoradorProyectilFuego.generated.h"

UCLASS()
class NAVESUSFX2026_API ADecoradorProyectilFuego : public ADecorador
{
	GENERATED_BODY()

public:
	ADecoradorProyectilFuego();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Proyectil")
	ANavesUSFX2026Projectile* ProyectilOriginal;

	void SetProyectilOriginal(ANavesUSFX2026Projectile* Proyectil);

	UFUNCTION()
	void AplicarDanioPorFuego(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
