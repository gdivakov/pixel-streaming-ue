// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "IWebSocket.h"

#include "PS_GameInstance.generated.h"

UCLASS()
class PIXELSTREAMING_API UPS_GameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	virtual void Init() override;
	TSharedPtr<IWebSocket> WebSocket;

	virtual void Shutdown() override;
};
