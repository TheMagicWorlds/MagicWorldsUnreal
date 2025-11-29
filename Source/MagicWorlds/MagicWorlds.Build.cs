// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MagicWorlds : ModuleRules
{
    public MagicWorlds(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "AIModule",
            "StateTreeModule",
            "GameplayStateTreeModule",
            "UMG",
            "Slate",
            "OnlineSubsystem",
            "OnlineSubsystemUtils",
            "Sockets",
            "Networking",
            "OnlineSubsystemEOS"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });

        PublicIncludePaths.AddRange(new string[] {
            "MagicWorlds",
            "MagicWorlds/Variant_Platforming",
            "MagicWorlds/Variant_Platforming/Animation",
            "MagicWorlds/Variant_Combat",
            "MagicWorlds/Variant_Combat/AI",
            "MagicWorlds/Variant_Combat/Animation",
            "MagicWorlds/Variant_Combat/Gameplay",
            "MagicWorlds/Variant_Combat/Interfaces",
            "MagicWorlds/Variant_Combat/UI",
            "MagicWorlds/Variant_SideScrolling",
            "MagicWorlds/Variant_SideScrolling/AI",
            "MagicWorlds/Variant_SideScrolling/Gameplay",
            "MagicWorlds/Variant_SideScrolling/Interfaces",
            "MagicWorlds/Variant_SideScrolling/UI"
        });

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
