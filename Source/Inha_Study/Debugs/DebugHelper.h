// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

namespace Debug
{
    // 화면에 디버그 메시지 출력 매크로
    /* 사용 예시
    * PRINT_SCREEN("degree : %.2f", degree);
    * PRINT_SCREEN("Attack");
    */
#define PRINT_SCREEN(Format, ...) \
    if (GEngine) GEngine->AddOnScreenDebugMessage(1, 5.0f, FColor::Green, FString::Printf(TEXT(Format), ##__VA_ARGS__))
#define PRINT_SCREEN_KEY(Key, Format, ...) \
    if (GEngine) GEngine->AddOnScreenDebugMessage(Key, 5.0f, FColor::Green, FString::Printf(TEXT(Format), ##__VA_ARGS__))

    // 로그 출력 매크로
    /* 출력 예시
    * LOG_DEBUG("degree : %.2f", degree);
    * LOG_DEBUG("Attack");
    */
#define LOG_DEBUG(Format, ...) \
    UE_LOG(LogTemp, Warning, TEXT(Format), ##__VA_ARGS__)
}