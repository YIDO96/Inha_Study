Unreal Engine C++ Development Skills & Conventions
This guide defines the mandatory rules and guidelines that Claude must follow when writing, modifying, and refactoring C++ code for this Unreal Engine project.

1. Unreal Engine C++ Fundamentals & Macro Rules
Class Conventions:

All UCLASS declarations must adhere to the project's header inclusion rules.

Within the #include list at the top of the header file, #include "ClassClassName.generated.h" must strictly be the last included header.

Class naming prefix conventions: U (inheriting from UObject), A (inheriting from AActor), F (plain C++ structs/classes), E (Enum), I (Interface), S (Slate UI).

Reflection Macros (UCLASS, UPROPERTY, UFUNCTION):

When declaring variables, default to UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom") or restrict visibility to the minimum required scope.

UObject pointer member variables must explicitly declare UPROPERTY() to prevent garbage collection (GC) memory leaks and dangling pointers.

Functions accessible from Blueprints must be declared with UFUNCTION(BlueprintCallable, Category = "Custom").

Smart Pointers & Memory Management:

For UObject-based objects, use raw pointers with UPROPERTY() or TObjectPtr<T> (recommended for UE5).

For non-UObject C++ objects, use TSharedPtr, TWeakPtr, or TUniquePtr (do NOT use standard std::shared_ptr).

2. Coding Standards & Naming Conventions
UE Official Style Guide:

Adhere to CamelCase naming conventions (e.g., bIsActive, HealthPoints).

Boolean variables must strictly use the b prefix (e.g., bIsPending, bHasItem).

Always use nullptr instead of NULL or 0.

Do NOT use C++ Standard Library containers (std::vector, std::string, std::map) → Always use Unreal-native containers (TArray, FString / FName / FText, TMap).

String Handling Rules:

Identifiers and dictionary keys: FName

Localized strings / UI display: FText (e.g., using LOCTEXT or NSLOCTEXT)

Dynamic string manipulation: FString (always wrap string literals in the TEXT("...") macro)

3. Project Structure & Build Configuration
Module Headers:

The first #include in a .cpp file must be the precompiled header (PCH) for that module or the primary class header.

Build.cs Management:

When referencing external modules or Engine modules (e.g., UMG, EnhancedInput, AIModule), instruct the user to add them to PublicDependencyModuleNames or PrivateDependencyModuleNames in ProjectName.Build.cs.

4. Performance & Best Practices
Logging:

Do NOT use std::cout. Always use UE_LOG(LogTemp, Warning, TEXT("...")).

Constructor & BeginPlay Separation:

CreateDefaultSubobject<T> must ONLY be called inside the class constructor.

Gameplay logic, world spawning, and cross-actor references must be handled in BeginPlay() or custom initialization methods.

Cast vs CastChecked:

For safe dynamic type casting, use Cast<T>() followed by a nullptr validation check.

5. Claude Code Assistant Response Protocol
When generating or modifying C++ code, always review and present both the corresponding .h header file and .cpp implementation file together.

In the event of a compilation error, prioritize checking for missing module dependencies in Build.cs or misplaced .generated.h includes as the primary root causes.

6. Scope Limit & Engine Source Exclusion
Engine Directory Search Ban:

Strictly prohibit directory traversal, searching, or reading files within the Unreal Engine installation paths (e.g., Engine/Source/, Engine/Intermediate/, Engine/Plugins/).

Never attempt to directly inspect or parse the engine's internal C++ implementation source code.

Project Scope Focus:

Restrict all file searches and code analysis strictly to user project C++ code inside the project root Source/ folder.

If the API or signature of an Unreal Engine class (e.g., AActor, UCharacterMovementComponent) is uncertain, rely on internal pre-trained knowledge or prompt the user for clarification instead of searching engine source files.