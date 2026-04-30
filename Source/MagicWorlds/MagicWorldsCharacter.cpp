// Copyright Epic Games, Inc. All Rights Reserved.

#include "MagicWorldsCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "MagicWorlds.h"

#include "Audio/VoiceComponent.h"

AMagicWorldsCharacter::AMagicWorldsCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	VoiceComponent = CreateDefaultSubobject<UVoiceComponent>(TEXT("VoiceComponent"));
}

void AMagicWorldsCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMagicWorldsCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AMagicWorldsCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMagicWorldsCharacter::Look);
	}
	else
	{
		UE_LOG(LogMagicWorlds, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AMagicWorldsCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AMagicWorldsCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AMagicWorldsCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AMagicWorldsCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AMagicWorldsCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AMagicWorldsCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

/*

===========================================================================
PASSO 5 — Como usar no Blueprint (Push to Talk)
===========================================================================

No seu PlayerCharacter Blueprint (ou no Widget Blueprint):

1. No EventGraph, adicione o componente VoiceComponent ao seu Character
   (Add Component → busque "VoiceComponent")

2. Configure a tecla Push to Talk:
   - Vá em Edit → Project Settings → Input
   - Em Action Mappings, adicione: "PushToTalk" → tecla Espaço (ou qualquer outra)

3. No EventGraph do Character:

   [Event PushToTalk Pressed]
		→ [VoiceComponent → StartRecording]
		→ [Widget → Set Text "🔴 Ouvindo..."]

   [Event PushToTalk Released]
		→ [VoiceComponent → StopAndTranscribe]
		→ [Widget → Set Text "⏳ Processando..."]

4. Para pegar o resultado do Whisper:
   - Clique no VoiceComponent no painel de componentes
   - No Inspector (Detail Panel), role até "Events"
   - Clique no "+" do evento "OnTranscriptionReady"
   - Isso cria um nó no EventGraph automaticamente

   [Event OnTranscriptionReady (TranscribedText)]
		→ [MagicBot → SendQuestionToAPI (TranscribedText)]
		→ [Widget → Set Text "Enviando para Einstein..."]

   [Event OnTranscriptionError (ErrorMessage)]
		→ [Widget → Set Text (ErrorMessage)]
		→ [Print String (ErrorMessage)]   ← para debug

*/