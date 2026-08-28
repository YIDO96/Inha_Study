// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

namespace Debug
{
    // 화면에 디버그 메시지 출력 매크로
#define PRINT_SCREEN(Format, ...) \
    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, FString::Printf(TEXT(Format), ##__VA_ARGS__))

// 로그 출력 매크로
#define LOG_DEBUG(Format, ...) \
    UE_LOG(LogTemp, Warning, TEXT(Format), ##__VA_ARGS__)
}