// Fill out your copyright notice in the Description page of Project Settings.


#include "SAIController.h"

#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
ASAIController::ASAIController()
{

}

// Called when the game starts or when spawned
void ASAIController::BeginPlay()
{
	Super::BeginPlay();

	RunBehaviorTree(BehaviorTree);

	AActor* TargetActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	check(TargetActor);

	GetBlackboardComponent()->SetValueAsObject(TEXT("TargetActor"), TargetActor);
}
