// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "PS_PlayerController.generated.h"

UCLASS()
class PIXELSTREAMING_API APS_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable)
	void TranscriptFromWav();
};
