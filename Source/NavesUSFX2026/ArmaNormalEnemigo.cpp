// Fill out your copyright notice in the Description page of Project Settings.


#include "ArmaNormalEnemigo.h"
#include "NavesUSFX2026Projectile.h"
#include "Engine/Engine.h" 

// Sets default values
AArmaNormalEnemigo::AArmaNormalEnemigo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AArmaNormalEnemigo::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AArmaNormalEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}



void AArmaNormalEnemigo::Disparar(FVector Posicion, FRotator Rotacion)
{
	if (GetWorld())
	{
		GetWorld()->SpawnActor<ANavesUSFX2026Projectile>(Posicion, Rotacion);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("Arma"));
		}
	}
}

