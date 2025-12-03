// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/SessionListEntry.h"

void USessionListEntry::BroadcastJoinClicked()
{
	OnJoinClicked.Broadcast(SessionIndex);
}
