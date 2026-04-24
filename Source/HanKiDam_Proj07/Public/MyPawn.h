// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "InputActionValue.h"
#include "GameFramework/Pawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "MyPawn.generated.h"


UCLASS()
class HANKIDAM_PROJ07_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
    AMyPawn();

    // 부품(컴포넌트)들 선언
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCapsuleComponent* CollisionComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    USkeletalMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    USpringArmComponent* SpringArmComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCameraComponent* CameraComp;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* IA_Move;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
    class UInputAction* IA_Look;

    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputAction* IA_UpDown;

    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputAction* IA_Roll;

    //IMC를 담을 변수
    UPROPERTY(EditAnywhere, Category = "Input")
    class UInputMappingContext* DefaultMappingContext;

protected:
	virtual void BeginPlay() override;

    //wasd 이동 처리를 위한 함수
    void Move(const FInputActionValue& Value);
    //마우스 회전 처리를 위한 함수
    void Look(const FInputActionValue& Value);

    void MoveUpDown(const FInputActionValue& Value);
    void Roll(const FInputActionValue& Value);

    float VerticalVelocity = 0.0f; //현재 수직 속도
    bool bIsFalling = false; // 공중 상태인지 체크하는 변수

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
