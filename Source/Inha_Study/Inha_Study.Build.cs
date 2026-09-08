// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.IO;

public class Inha_Study : ModuleRules
{
	public Inha_Study(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore", "EnhancedInput",
            "NavigationSystem", "AIModule",
            "GameplayAbilities","GameplayTasks","GameplayTags"});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		PublicIncludePaths.AddRange(new string[]
		{
            Path.Combine(ModuleDirectory, "Debugs"),
            Path.Combine(ModuleDirectory, "Tags"),

            Path.Combine(ModuleDirectory, "Character"),
            Path.Combine(ModuleDirectory, "GameMode"),
            Path.Combine(ModuleDirectory, "Controllers"),

            Path.Combine(ModuleDirectory, "Enemys"),

            Path.Combine(ModuleDirectory, "DataAssets"),
            Path.Combine(ModuleDirectory, "DataAssets/Input"),

            Path.Combine(ModuleDirectory, "Interfaces"),

            Path.Combine(ModuleDirectory, "Animation"),
            Path.Combine(ModuleDirectory, "Animation/Enemy"),

            Path.Combine(ModuleDirectory, "Components"),
            Path.Combine(ModuleDirectory, "Components"),
            Path.Combine(ModuleDirectory, "Components/Input"),
            Path.Combine(ModuleDirectory, "Components/Weapon"),
            Path.Combine(ModuleDirectory, "Components/Enemy"),

            Path.Combine(ModuleDirectory, "Weapons"),
            Path.Combine(ModuleDirectory, "Weapons/Rifle"),

            Path.Combine(ModuleDirectory, "GameAbilitySystem"),
            Path.Combine(ModuleDirectory, "GameAbilitySystem/GameAbility"),
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
