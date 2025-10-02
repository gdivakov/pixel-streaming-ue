// Fill out your copyright notice in the Description page of Project Settings.


#include "PS_PlayerController.h"
#include "PS_GameInstance.h"

void APS_PlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void APS_PlayerController::TranscriptFromWav()
{
	TObjectPtr<UPS_GameInstance> GameInstance = Cast<UPS_GameInstance>(GetGameInstance());

	if (!GameInstance) {
		return;
	}

	if (GameInstance->WebSocket->IsConnected()) {
		GameInstance->WebSocket->Send("transcript");
	}
}