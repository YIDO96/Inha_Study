---
name: UnrealCpp
description: Use this skill whenever writing, modifying, reviewing, or refactoring C++ code in this Unreal Engine project. Covers UCLASS/UPROPERTY/UFUNCTION macro rules, header/include conventions, naming conventions, smart pointer & memory management (GC safety), and Epic Games coding standards.
---

# Unreal Engine C++ Development Skills & Conventions

This guide defines the mandatory rules and guidelines that Claude must follow when writing, modifying, and refactoring C++ code for this Unreal Engine project.

---

## 1. Unreal Engine C++ Fundamentals & Macro Rules

* **Class Conventions:**
  * All `UCLASS` declarations must adhere to the project's header inclusion rules.
  * Within the `#include` list at the top of the header file, **`#include "ClassClassName.generated.h"` must strictly be the last included header**.
  * Class naming prefix conventions: `U` (inheriting from UObject), `A` (inheriting from AActor), `F` (plain C++ structs/classes), `E` (Enum), `I` (Interface), `S` (Slate UI).

* **Reflection Macros (UCLASS, UPROPERTY, UFUNCTION):**
  * When declaring variables, default to `UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom")` or restrict visibility to the minimum required scope.
  * For components created via `CreateDefaultSubobject`, use `UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")`.
  * For customizable gameplay variables, specify clear categories (e.g., `Category = "Combat|Damage"`) instead of generic names.
  * UObject pointer member variables **must explicitly declare `UPROPERTY()`** to prevent garbage collection (GC) memory leaks and dangling pointers.
  * Functions accessible from Blueprints must be declared with `UFUNCTION(BlueprintCallable, Category = "Custom")`.

* **Smart Pointers & Memory Management:**
  * For UObject-based objects, use raw pointers with `UPROPERTY()` or `TObjectPtr<T>` (recommended for UE5).
  * For non-UObject C++ objects, use `TSharedPtr`, `TWeakPtr`, or `TUniquePtr` (do NOT use standard `std::shared_ptr`).

---

## 2. Coding Standards & Naming Conventions (Epic Games Standard)

* **Type Naming Prefixes & Casing:**
  * All types, classes, and structs MUST begin with an uppercase prefix character (`U`, `A`, `F`, `T`, `I`, `E`, `S`).
  * Boolean variables MUST strictly use lower-case `b` prefix followed by PascalCase (e.g., `bIsPending`, `bHasWeapon`).
  * Function names, variable names, and parameters MUST use **PascalCase** / **UpperCamelCase** (e.g., `PlayerHealth`, `CalculateDamage()`).
  * `snake_case` or `lowerCamelCase` are strictly forbidden for code identifiers.

* **Const Correctness & Parameter Conventions:**
  * Function parameters that are not modified within the function MUST be passed by `const` reference (e.g., `const FVector& InTargetLocation`).
  * Function methods that do not modify class member variables MUST be declared as `const` (e.g., `float GetHealth() const;`).
  * Input parameters SHOULD use the `In` prefix for clarity (e.g., `InDamage`, `InTargetActor`).

* **Brace Style & Formatting (Allman Style):**
  * Use **Allman Style** braces where opening braces `{` are placed on a new line.
  * ALWAYS use braces `{}` for control flow statements (`if`, `for`, `while`), even for single-line blocks.

* **Unreal-Native Types & Container Rules:**
  * Do NOT use standard C++ types/containers (`std::vector`, `std::string`, `std::map`, `int`, `int32_t`).
  * ALWAYS use Unreal-native types and containers:
    * Containers: `TArray`, `TMap`, `TSet`
    * Primitive types: `int32`, `uint32`, `uint8`, `int64`, `float`, `double`
    * Strings: `FName` (Identifiers/Keys), `FText` (UI/Localization), `FString` (Dynamic String Operations)
    * Wrap string literals in the `TEXT("...")` macro.

* **Type Declarations & Auto Keyword:**
  * Do NOT use the `auto` keyword except for initializing with lambdas or binding excessively verbose iterator types. Always explicitly declare type signatures.

* **Enum Declarations:**
  * Always declare Enums as strongly typed scoped enums (`enum class`) wrapped with `UENUM(BlueprintType)`.

---

## 3. Project Structure & Build Configuration

* **Module Headers:**
  * The first `#include` in a `.cpp` file must be the precompiled header (PCH) for that module or the primary class header.
* **Build.cs Management:**
  * When referencing external modules or Engine modules (e.g., `UMG`, `EnhancedInput`, `AIModule`), instruct the user to add them to `PublicDependencyModuleNames` or `PrivateDependencyModuleNames` in `ProjectName.Build.cs`.
  * **Gameplay Ability System (GAS) Dependencies:** Always ensure `"GameplayAbilities"`, `"GameplayTags"`, and `"GameplayTasks"` are present in `Build.cs` when working with GAS.
* **Directory & File Organization:**
  * Keep class headers (`.h`) and implementations (`.cpp`) organized in appropriate subdirectories under `Public/` and `Private/` (or standard project module folders).
  * Never modify generated or build artifact files inside `Intermediate/`, `Saved/`, or `Binaries/` directories.

---

## 4. Performance, Best Practices & GAS Standards

* **Logging:**
  * Do NOT use `std::cout`. Always use `UE_LOG(LogTemp, Warning, TEXT("..."))`.
* **Constructor & BeginPlay Separation:**
  * `CreateDefaultSubobject<T>` must ONLY be called inside the class **constructor**.
  * Gameplay logic, world spawning, and cross-actor references must be handled in `BeginPlay()` or custom initialization methods.
* **Cast vs CastChecked:**
  * For safe dynamic type casting, use `Cast<T>()` followed by a `nullptr` validation check. Always use `nullptr` instead of `NULL` or `0`.
* **Defensive Programming & Null Checks:**
  * ALWAYS validate pointers before usage using `IsValid()` (for `UObject` derivative pointers) or standard `nullptr` checks (e.g., `if (!IsValid(TargetActor)) return;`).
  * Always check if `GetWorld()` is valid before calling world-dependent functions.
* **Reuse Engine Features & Native APIs:**
  * **Prefer Native Engine Functions:** Before writing custom math, collision, or utility logic from scratch, always prioritize using existing Unreal Engine helper libraries and native functions (e.g., `UGameplayStatics`, `UKismetMathLibrary`, `UKismetSystemLibrary`, `FMath`, `FVector` built-in methods).
  * **Avoid Reinventing the Wheel:** If Unreal Engine provides a standard built-in function for a requested feature (e.g., line traces, distance checks, angle calculations, timer handling), use the engine's standard implementation rather than implementing custom algorithms.
* **Gameplay Ability System (GAS) Guidelines:**
  * **Core Setup:** Actors using GAS must implement `IAbilitySystemInterface` and override `GetAbilitySystemComponent()`.
  * **Attribute Set Macros:** Always use `GAMEPLAYATTRIBUTE_PROPERTY_GETTER`, `GAMEPLAYATTRIBUTE_VALUE_GETTER`, `GAMEPLAYATTRIBUTE_VALUE_SETTER`, and `GAMEPLAYATTRIBUTE_VALUE_INITTER` macros when declaring attributes in `UAttributeSet`.
  * **Attribute Clamping:** Perform attribute value clamping inside `PreAttributeChange()` and `PostGameplayEffectExecute()`.
  * **GAS Architecture:** Prefer writing core gameplay attributes, custom `UGameplayAbility` base classes, and `UGameplayEffectCalculation` classes in C++, while configuring specific ability parameters, montages, and effect values in Blueprints.
* **Asset Referencing & Performance:**
  * Avoid hardcoding direct asset paths using `FObjectFinder` inside constructors whenever possible.
  * Prefer exposing `TSubclassOf<T>` or `TSoftObjectPtr<T>` as `UPROPERTY` members for asset assignment via the Unreal Editor.
* **C++ vs Blueprint Responsibility:**
  * Heavy calculations, core data structures, algorithms, GAS base logic, and networking logic MUST be written in C++.
  * Visual effects, UI layouts (UMG), audio triggers, and animation graph transitions SHOULD be handled in Blueprints extending C++ base classes.

---

## 5. Claude Code Assistant Response Protocol

* **Strict Interactive Workflow (Plan-First Approach):**
  1. **Phase 1: Feature Planning & Engine API Suggestion**
     * When requested to create or implement a new feature, **DO NOT write, modify, or output full implementation code immediately**.
     * **DO NOT modify any project code files** until explicitly instructed to proceed.
     * First, provide a clean high-level implementation plan that includes:
       * Relevant Unreal Engine / GAS native functions, classes, or structures (e.g., `UGameplayAbility`, `UAttributeSet`, `UGameplayEffect`, `FGameplayTag`) to be used.
       * A step-by-step architectural breakdown of how to achieve the goal.
  2. **Phase 2: Discussion & Refinement**
     * Wait for user feedback, clarification, or discussion regarding the proposed plan.
  3. **Phase 3: Implementation Code Delivery & Auto-Documentation**
     * Only generate C++ code (`.h` and `.cpp` together) or modify source files **AFTER the user explicitly gives approval to proceed** (e.g., "진행하자", "코드 작성해줘", "Proceed").
     * **Automatic Markdown Documentation:** Every time a feature request or task is approved and implemented, **CREATE or UPDATE a `.md` documentation file** (e.g., `Docs/FeatureName.md` or a dedicated feature log) summarizing:
       * Requested Feature & Objectives
       * Utilized Unreal Engine / GAS APIs & Architecture Design
       * Detailed Implementation Details & Key Changes
       * **Troubleshooting & Edge Cases:** Document encountered build/compilation issues, bug fixes, edge cases, performance considerations, and lessons learned during implementation.

* **Code Output Format:**
  * When generating C++ code after confirmation, always review and present both the corresponding `.h` header file and `.cpp` implementation file together.
  * In the event of a compilation error, prioritize checking for missing module dependencies in `Build.cs` (e.g., GAS modules) or misplaced `.generated.h` includes as the primary root causes.

---

## 6. Scope Limit & Engine Source Exclusion

* **Engine Directory Search Ban:**
  * **Strictly prohibit** directory traversal, searching, or reading files within the Unreal Engine installation paths (e.g., `Engine/Source/`, `Engine/Intermediate/`, `Engine/Plugins/`).
  * Never attempt to directly inspect or parse the engine's internal C++ implementation source code.

* **Project Scope Focus:**
  * Restrict all file searches and code analysis strictly to user project C++ code inside the project root `Source/` folder.
  * If the API or signature of an Unreal Engine class (e.g., `UAbilitySystemComponent`, `UGameplayAbility`) is uncertain, rely on **internal pre-trained knowledge** or prompt the user for clarification instead of searching engine source files.