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

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString SocketUrl = TEXT("ws://localhost:8080");

private:
	FTimerHandle ReconnectTimer;
	int32 RetryDelaySeconds = 15;

	void ConnectWebSocket();
	void ScheduleReconnect();
};
