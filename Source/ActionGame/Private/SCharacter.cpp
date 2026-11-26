// Fill out your copyright notice in the Description page of Project Settings.


#include "SCharacter.h"

#include "KismetTraceUtils.h"
#include "NiagaraFunctionLibrary.h"
#include "SAttributeComponent.h"
#include "SInteractionComponent.h"
#include "SMagicProjectile.h"
#include "AI/NavigationSystemBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
ASCharacter::ASCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SpringArm = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bUsePawnControlRotation = true;
	CameraComp = CreateDefaultSubobject<UCameraComponent>("CameraComp");
	CameraComp->SetupAttachment(SpringArm);
	InteractionComp = CreateDefaultSubobject<USInteractionComponent>("InteractionComp");
	AttributeComp = CreateDefaultSubobject<USAttributeComponent>("AttributeComp");
	
	this->bUseControllerRotationYaw = false;
	this->GetCharacterMovement()->bOrientRotationToMovement = true;
}

void ASCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	AttributeComp->OnHealthChanged.AddDynamic(this, &ASCharacter::OnHealthChanged);
}

void ASCharacter::OnHealthChanged(AActor* InstigatorActor, USAttributeComponent* OwningComp, float NewHealth, float Delta)
{
	AController* InstigatingPlayer = Cast<AController>(InstigatorActor);
	ACharacter* InstigatingCharacter = IsValid(InstigatingPlayer) ? InstigatingPlayer->GetCharacter() : nullptr;
	UGameplayStatics::ApplyDamage(this, Delta, InstigatingPlayer, InstigatingCharacter, UDamageType::StaticClass());

	if (FMath::IsNearlyZero(NewHealth) || FMath::IsNegativeOrNegativeZero(NewHealth))
	{
		DisableInput(nullptr);
		GetMovementComponent()->StopMovementImmediately();
		const float Duration = PlayAnimMontage(DeathMontage);
		UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
		UE_LOG(LogTemp, Warning, TEXT("Death: Montage=%s AnimInstance=%s Duration=%.2f"),
		*GetNameSafe(DeathMontage), *GetNameSafe(AnimInst), Duration);
	}
	
}


// Called when the game starts or when spawned
void ASCharacter::BeginPlay()
{  
	Super::BeginPlay();
	
}

// Called every frame
void ASCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASCharacter::PrimaryAttack()
{
	if (!InputEnabled())
	{
		return;
	}
	this->PlayAnimMontage(AttackAnim);
	UNiagaraFunctionLibrary::SpawnSystemAttached(CastingEffect, GetMesh(), RightHandSocket, FVector::Zero(), FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true);
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ASCharacter::OnPrimaryAttackTimerComplete, 0.2f, false);
}

void ASCharacter::SecondaryAttack()
{
	if (!InputEnabled())
	{
		return;
	}
	this->PlayAnimMontage(AttackAnim2);

	GetWorldTimerManager().SetTimer(SecondaryTimerHandle, this, &ASCharacter::OnSecondaryAttackTimerComplete, 0.2f, false);
}

void ASCharacter::TertiaryAttack()
{
	if (!InputEnabled())
	{
		return;
	}
	this->PlayAnimMontage(AttackAnim3);

	GetWorldTimerManager().SetTimer(TertiaryTimerHandle, this, &ASCharacter::OnTertiaryAttackTimerComplete, 0.2f, false);
}

AActor* ASCharacter::FireProjectileInCameraDirection(UClass* ProjectileClassToSpawn, FName SocketName)
{
	FVector HandLocation = GetMesh()->GetSocketLocation(SocketName);
	FHitResult HitResult;
	FVector RayTraceStart = CameraComp->GetComponentLocation();
	FVector RayTraceEnd;
	float TraceLimit = 5000;
	RayTraceEnd = RayTraceStart + TraceLimit * UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetActorForwardVector();
	const FCollisionQueryParams CollisionQueryParams;
	
	GetWorld()->LineTraceSingleByChannel(HitResult, RayTraceStart, RayTraceEnd, ECollisionChannel::ECC_Visibility);
	//DrawDebugLineTraceSingle(GetWorld(), RayTraceStart, RayTraceEnd, EDrawDebugTrace::Persistent, true, DebugHitResult, FLinearColor::Green, FLinearColor::Red, 5.0);
	FVector ProjectileEnd;
	if (HitResult.bBlockingHit)
	{
		ProjectileEnd = HitResult.ImpactPoint;
	}
	else
	{
		ProjectileEnd = RayTraceEnd;
	}
	//UKismetSystemLibrary::DrawDebugPoint(GetWorld(), ProjectileEnd, 20.0, FLinearColor::Red, 5.0);
	//FRotator ProjectTileRotation = UKismetMathLibrary::FindLookAtRotation(Start, LookAtPos);
	FRotator ProjectTileRotation = FRotationMatrix::MakeFromX(ProjectileEnd - HandLocation).Rotator();
	FTransform SpawnTM = FTransform(ProjectTileRotation, HandLocation);
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.Instigator = this;
	AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(ProjectileClassToSpawn, SpawnTM, SpawnParams);
	
	return SpawnedProjectile;
}


void ASCharacter::OnPrimaryAttackTimerComplete()
{
	TObjectPtr<ASMagicProjectile> Projectile = CastChecked<ASMagicProjectile>(FireProjectileInCameraDirection(ProjectileClass, RightHandSocket));
	UGameplayStatics::PlaySound2D(GetWorld(), Projectile->CastingSound);
}

void ASCharacter::OnSecondaryAttackTimerComplete()
{
	TObjectPtr<ASMagicProjectile> Projectile = CastChecked<ASMagicProjectile>(FireProjectileInCameraDirection(SecondaryProjectileClass, LeftHandSocket));
	UGameplayStatics::PlaySound2D(GetWorld(), Projectile->CastingSound);
}

void ASCharacter::OnTertiaryAttackTimerComplete()
{
	TObjectPtr<ASMagicProjectile> Projectile = CastChecked<ASMagicProjectile>(FireProjectileInCameraDirection(TertiaryProjectileClass, RightHandSocket));
	UGameplayStatics::PlaySound2D(GetWorld(), Projectile->CastingSound);
}

