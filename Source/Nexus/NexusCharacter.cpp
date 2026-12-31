#include "NexusCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"

ANexusCharacter::ANexusCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 600.0f;
    GetCharacterMovement()->AirControl = 0.35f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 350.0f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->bUsePawnControlRotation = false;
}

void ANexusCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &ANexusCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ANexusCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ANexusCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ANexusCharacter::LookUp);

    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ANexusCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ANexusCharacter::StopSprint);

    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ANexusCharacter::StartJump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ANexusCharacter::StopJump);
}

void ANexusCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        AddMovementInput(Direction, Value);
    }
}

void ANexusCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0, Rotation.Yaw, 0);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        AddMovementInput(Direction, Value);
    }
}

void ANexusCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void ANexusCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void ANexusCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ANexusCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ANexusCharacter::StartJump()
{
    Jump();
}

void ANexusCharacter::StopJump()
{
    StopJumping();
}
