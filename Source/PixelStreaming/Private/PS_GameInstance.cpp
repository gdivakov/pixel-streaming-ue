// Fill out your copyright notice in the Description page of Project Settings.


#include "PS_GameInstance.h"

#include "WebSocketsModule.h"

void UPS_GameInstance::Init()
{
	Super::Init();

	ConnectWebSocket();
}

void UPS_GameInstance::Shutdown()
{
	if (WebSocket->IsConnected()) {
		WebSocket->Close();
	}

	Super::Shutdown();

}

void UPS_GameInstance::ConnectWebSocket()
{
	if (!FModuleManager::Get().IsModuleLoaded("WebSockets"))
	{
		FModuleManager::Get().LoadModule("WebSockets");
	}

	WebSocket = FWebSocketsModule::Get().CreateWebSocket(SocketUrl);

	WebSocket->OnConnected().AddLambda([]()
		{
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Green, "Server connected");
		});

	WebSocket->OnConnectionError().AddLambda([this](const FString& Error)
		{
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Red, "Server connection error: " + Error);
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Red, FString("Retry in ") + FString::FromInt(RetryDelaySeconds) + FString(" seconds"));

			ScheduleReconnect();
		});

	WebSocket->OnClosed().AddLambda([this](int32 StatusCode, const FString& Reason, bool bWasClean)
		{
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, bWasClean ? FColor::Green : FColor::Red, "Server connection closed, reason: " + Reason);
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Red, FString("Retry in ") + FString::FromInt(RetryDelaySeconds) + FString(" seconds"));

			ScheduleReconnect();
		});

	WebSocket->OnMessage().AddLambda([](const FString& Message)
		{
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Cyan, "Server said : " + Message);
		});

	WebSocket->OnMessageSent().AddLambda([](const FString& Message)
		{
			GEngine->AddOnScreenDebugMessage(-1, 7.0f, FColor::Yellow, "Sent message: " + Message);
		});

	WebSocket->Connect();
}

void UPS_GameInstance::ScheduleReconnect()
{
	if (UWorld* World = GetWorld())
	{
		GetTimerManager().ClearTimer(ReconnectTimer);

		World->GetTimerManager().SetTimer(
			ReconnectTimer,
			this,
			&UPS_GameInstance::ConnectWebSocket,
			RetryDelaySeconds,
			false
		);
	}
}