// Fill out your copyright notice in the Description page of Project Settings.


#include "PickupActor.h"

#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
APickupActor::APickupActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>("PickupMesh");

	CollisionComp = CreateDefaultSubobject<USphereComponent>("CollisionMesh");
	CollisionComp->SetCollisionProfileName("Pickup");
	CollisionComp->SetGenerateOverlapEvents(true);
	RootComponent = CollisionComp;

	PickupMesh->SetupAttachment(CollisionComp);
}

// Called when the game starts or when spawned
void APickupActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void APickupActor::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	CollisionComp->OnComponentBeginOverlap.AddDynamic(this, &APickupActor::OnPickup);
}

// Called every frame
void APickupActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APickupActor::OnPickup_Implementation(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UGameplayStatics::PlaySound2D(GetWorld(), PickupSound);
}

