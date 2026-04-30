#include "Core/Online/OnlineSystem.h"
#include "Kismet/GameplayStatics.h"

void UOnlineSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	Subsystem = IOnlineSubsystem::Get();
	if (!Subsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("No OnlineSubsystem found!"));
		return;
	}

	Identity = Subsystem->GetIdentityInterface();
	Sessions = Subsystem->GetSessionInterface();

	if (!Identity.IsValid() || !Sessions.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Identity or Sessions interface invalid"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("OnlineSystem initialized with subsystem: %s"), *Subsystem->GetSubsystemName().ToString());
}

void UOnlineSystem::Deinitialize()
{
	Super::Deinitialize();
	UE_LOG(LogTemp, Warning, TEXT("OnlineSystem deinitialized"));
}

//
// LOGIN WITH DEV AUTH
//
void UOnlineSystem::LoginWithDevAuth(const FString& UserId)
{
	if (!Identity.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Identity interface invalid"));
		return;
	}

	FOnlineAccountCredentials Credentials;
	Credentials.Type = TEXT("developer"); // For Dev Auth Tool
	Credentials.Id = UserId;
	Credentials.Token = TEXT("localhost:12345"); // Host and port from Dev Auth Tool (usually localhost:6547)

	OnLoginCompleteHandle = Identity->AddOnLoginCompleteDelegate_Handle(
		0,
		FOnLoginCompleteDelegate::CreateUObject(this, &UOnlineSystem::OnLoginComplete)
	);

	Identity->Login(0, Credentials);
	UE_LOG(LogTemp, Warning, TEXT("Attempting DevAuth login with %s"), *UserId);
}

void UOnlineSystem::OnLoginComplete(int32 LocalUserNum, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& Error)
{
	Identity->ClearOnLoginCompleteDelegate_Handle(LocalUserNum, OnLoginCompleteHandle);

	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Login successful! UserId: %s"), *UserId.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Login failed: %s"), *Error);
	}
}

//
// CREATE SESSION
//
void UOnlineSystem::CreateSession(int32 NumPublicConnections)
{
	if (!Sessions.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Sessions interface invalid"));
		return;
	}

	// Destroy existing session first if it exists
	FNamedOnlineSession* ExistingSession = Sessions->GetNamedSession(FName("GameSession"));
	if (ExistingSession)
	{
		UE_LOG(LogTemp, Warning, TEXT("Destroying existing session before creating new one"));
		Sessions->DestroySession(FName("GameSession"));
	}

	FOnlineSessionSettings Settings;
	Settings.bIsLANMatch = false;
	Settings.bUsesPresence = false; // Changed to false for EOS
	Settings.bUseLobbiesIfAvailable = true; // EOS-specific
	Settings.NumPublicConnections = NumPublicConnections;
	Settings.bAllowJoinInProgress = true;
	Settings.bShouldAdvertise = true;
	Settings.bAllowInvites = true;
	Settings.bUsesStats = false;
	Settings.bAllowJoinViaPresence = true;
	Settings.bAllowJoinViaPresenceFriendsOnly = false;

	// CRITICAL: Add search key for EOS session discovery
	Settings.Set(FName("SEARCH_KEY"), FString("MagicWorldsGame"), EOnlineDataAdvertisementType::ViaOnlineService);

	OnCreateSessionCompleteHandle = Sessions->AddOnCreateSessionCompleteDelegate_Handle(
		FOnCreateSessionCompleteDelegate::CreateUObject(this, &UOnlineSystem::OnCreateSessionComplete)
	);

	Sessions->CreateSession(0, FName("GameSession"), Settings);
	UE_LOG(LogTemp, Warning, TEXT("Creating session with %d max players"), NumPublicConnections);
}

void UOnlineSystem::OnCreateSessionComplete(FName SessionName, bool bWasSuccessful)
{
	Sessions->ClearOnCreateSessionCompleteDelegate_Handle(OnCreateSessionCompleteHandle);

	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Session created successfully: %s"), *SessionName.ToString());

		// Host needs to travel to the game map as a listen server
		UWorld* World = GetWorld();
		if (World)
		{
			// Change "YourMapName" to your actual multiplayer map (on Editor, right click on map and select option "copy package path")
			World->ServerTravel("/Game/School_Of_Magic/Maps/School_Of_Magic_Demo?listen");
			OnConnectionCompleted.Broadcast(true);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Session creation failed"));
	}
}

//
// FIND SESSIONS
//
void UOnlineSystem::FindSessions()
{
	if (!Sessions.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Sessions interface invalid"));
		return;
	}

	SessionSearch = MakeShareable(new FOnlineSessionSearch());
	SessionSearch->bIsLanQuery = false;
	SessionSearch->MaxSearchResults = 50;
	SessionSearch->TimeoutInSeconds = 30.0f;

	// CRITICAL: Match the search key from CreateSession
	SessionSearch->QuerySettings.Set(FName("SEARCH_KEY"), FString("MagicWorldsGame"), EOnlineComparisonOp::Equals);

	OnFindSessionsCompleteHandle = Sessions->AddOnFindSessionsCompleteDelegate_Handle(
		FOnFindSessionsCompleteDelegate::CreateUObject(this, &UOnlineSystem::OnFindSessionsComplete)
	);

	UE_LOG(LogTemp, Warning, TEXT("Searching for sessions..."));
	Sessions->FindSessions(0, SessionSearch.ToSharedRef());
}

void UOnlineSystem::OnFindSessionsComplete(bool bWasSuccessful)
{
	Sessions->ClearOnFindSessionsCompleteDelegate_Handle(OnFindSessionsCompleteHandle);

	if (!bWasSuccessful)
	{
		UE_LOG(LogTemp, Error, TEXT("FindSessions failed"));

		OnFindSessionsCompleted.Broadcast(false);

		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Found %d sessions"), SessionSearch->SearchResults.Num());

	if (SessionSearch->SearchResults.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No sessions found. Make sure host created a session first."));
		return;
	}

	for (int32 i = 0; i < SessionSearch->SearchResults.Num(); i++)
	{
		auto& Result = SessionSearch->SearchResults[i];
		
		FSessionInfo SessionInfo;
		SessionInfo.CurrentPlayers = Result.Session.NumOpenPublicConnections;
		SessionInfo.SessionIndex= i;
		SessionInfo.MaxPlayers = Result.Session.SessionSettings.NumPublicConnections;
		SessionInfo.Ping = Result.PingInMs;
		SessionInfo.SessionName = *Result.GetSessionIdStr();

		AvailableSessions.Push(SessionInfo);

		UE_LOG(LogTemp, Warning, TEXT("Session %d: %s | Ping: %d | Open Slots: %d/%d"),
			i,
			*Result.GetSessionIdStr(),
			Result.PingInMs,
			Result.Session.NumOpenPublicConnections,
			Result.Session.SessionSettings.NumPublicConnections
		);
	}

	OnFindSessionsCompleted.Broadcast(true);
}

//
// JOIN SESSION
//
void UOnlineSystem::JoinSession(FOnlineSessionSearchResult SearchResult)
{
	if (!Sessions.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Sessions interface invalid"));
		return;
	}

	OnJoinSessionCompleteHandle = Sessions->AddOnJoinSessionCompleteDelegate_Handle(
		FOnJoinSessionCompleteDelegate::CreateUObject(this, &UOnlineSystem::OnJoinSessionComplete)
	);

	UE_LOG(LogTemp, Warning, TEXT("Attempting to join session: %s"), *SearchResult.GetSessionIdStr());
	Sessions->JoinSession(0, FName("GameSession"), SearchResult);
}

void UOnlineSystem::JoinFirstSession()
{
	if (!GetWorld())
	{
		UE_LOG(LogTemp, Error, TEXT("World is invalid!"));
		return;
	}

	if (SessionSearch.IsValid() && SessionSearch->SearchResults.Num() > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Joining first session found"));
		JoinSession(SessionSearch->SearchResults[0]);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("No sessions to join!"));
	}
}

void UOnlineSystem::OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result)
{
	Sessions->ClearOnJoinSessionCompleteDelegate_Handle(OnJoinSessionCompleteHandle);

	if (Result == EOnJoinSessionCompleteResult::Success)
	{
		UE_LOG(LogTemp, Warning, TEXT("Joined session successfully!"));

		// CRITICAL: Travel to the server after joining
		FString ConnectInfo;
		if (Sessions->GetResolvedConnectString(SessionName, ConnectInfo))
		{
			UE_LOG(LogTemp, Warning, TEXT("Traveling to: %s"), *ConnectInfo);

			APlayerController* PC = GetWorld()->GetFirstPlayerController();
			if (PC)
			{
				PC->ClientTravel(ConnectInfo, ETravelType::TRAVEL_Absolute);
				OnConnectionCompleted.Broadcast(true);
			}
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to get connect string"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to join session. Result: %d"), (int32)Result);
	}
}

//
// DESTROY SESSION
//
void UOnlineSystem::DestroySession()
{
	if (!Sessions.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("Sessions interface invalid"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Destroying session..."));
	Sessions->DestroySession(FName("GameSession"));
}