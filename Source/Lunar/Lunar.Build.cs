// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Lunar : ModuleRules
{
	public Lunar(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Lunar",
			"Lunar/Variant_Platforming",
			"Lunar/Variant_Platforming/Animation",
			"Lunar/Variant_Combat",
			"Lunar/Variant_Combat/AI",
			"Lunar/Variant_Combat/Animation",
			"Lunar/Variant_Combat/Gameplay",
			"Lunar/Variant_Combat/Interfaces",
			"Lunar/Variant_Combat/UI",
			"Lunar/Variant_SideScrolling",
			"Lunar/Variant_SideScrolling/AI",
			"Lunar/Variant_SideScrolling/Gameplay",
			"Lunar/Variant_SideScrolling/Interfaces",
			"Lunar/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
