// Fill out your copyright notice in the Description page of Project Settings.


#include "MyPawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
// Sets default values
AMyPawn::AMyPawn()
{
    // 1. 루트 컴포넌트 설정 (캡슐 충돌체)
    CollisionComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("MyCollision_New"));
    RootComponent = CollisionComp;

    // 2. 메쉬 부착
    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MyMesh_New"));
    MeshComp->SetupAttachment(RootComponent);

    // 3. 스프링 암 부착
    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("MySpringArm_New"));
    SpringArmComp->SetupAttachment(RootComponent);

    // 4. 카메라 부착 (스프링 암 끝에 달기)
    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("MyCamera_New"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);

    // 5. 물리 끄기
    CollisionComp->SetSimulatePhysics(false);
    MeshComp->SetSimulatePhysics(false);
}

// Called when the game starts or when spawned
void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
	
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        // 2. Enhanced Input 로컬 플레이어 서브시스템을 가져옵니다.
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            // 3. 디테일 창에서 넣은 IMC를 등록
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }
}

// Called every frame
void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 1. 중력 계산 (속도는 계속 쌓임)
    VerticalVelocity += -980.0f * DeltaTime;

    // 2. 바닥에 닿아있는지 체크하며 이동
    FHitResult Hit;
    FVector GravityStep = FVector(0, 0, VerticalVelocity * DeltaTime);

    // Sweep을 true로 해서 이동 시도
    AddActorWorldOffset(GravityStep, true, &Hit);

    // 바닥에 부딪혔다면?
    if (Hit.IsValidBlockingHit())
    {
        // 1. 떨어지는 속도를 0으로 초기화 (더 이상 안 떨어지게)
        VerticalVelocity = 0.0f;
        // 바닥에 닿았으니 땅 위 상태
        bIsFalling = false; 
    }
    else
    {
        // 바닥에 안닿았으니 공중 상태
        bIsFalling = true;
    }
}


// Called to bind functionality to input
void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
    

    // 1. 일반 InputComponent를 EnhancedInputComponent로 형변환(Casting) 합니다.
    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {

        // 2. IA_Move 액션과 Move 함수를 바인딩 (Triggered: 누르고 있을 때 실행)
        EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMyPawn::Move);

        // 3. IA_Look 액션과 Look 함수를 바인딩
        EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMyPawn::Look);

        //4. IA_UpDown 상하 이동 바인딩
        EnhancedInputComponent->BindAction(IA_UpDown, ETriggerEvent::Triggered, this, &AMyPawn::MoveUpDown);

        //5. IA_Roll 바인딩
        EnhancedInputComponent->BindAction(IA_Roll, ETriggerEvent::Triggered, this, &AMyPawn::Roll);
    }


}



void AMyPawn::Look(const FInputActionValue& Value)
{
    // 1. 마우스의 X, Y 이동값을 가져오기
    FVector2D LookInput = Value.Get<FVector2D>();

    if (Controller)
    {
        // 2. 좌우 회전 (Yaw) 계산: 마우스 X값만큼 회전
        FRotator NewRotation = GetActorRotation();
        

        if (Controller)
        {
            // 1. 몸통은 좌우(Yaw)로만 회전
            AddActorWorldRotation(FRotator(0, LookInput.X, 0));

            // 2. 위아래(Pitch)는 스프링암(카메라 지지대)만 회전
            if (SpringArmComp)
            {
                FRotator NewArmRotation = SpringArmComp->GetRelativeRotation();
                NewArmRotation.Pitch = FMath::Clamp(NewArmRotation.Pitch + LookInput.Y, -80.0f, 80.0f);
                SpringArmComp->SetRelativeRotation(NewArmRotation);
            }
        }
    }
}

void AMyPawn::Move(const FInputActionValue& Value)
{
    // 1. 입력값(WASD)을 Vector2D로 가져오기
    FVector2D MoveInput = Value.Get<FVector2D>();
    float DeltaTime = GetWorld()->GetDeltaSeconds();
    
    // 공중에 있으면 30% 속도, 땅에 있으면 100% 속도 적용 
    float CurrentSpeed = bIsFalling ? 150.f : 500.0f;

    const FRotator Rotation = GetActorRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);
    FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    FVector Right = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddActorWorldOffset(Forward * MoveInput.Y * CurrentSpeed * DeltaTime, true);
    AddActorWorldOffset(Right * MoveInput.X * CurrentSpeed * DeltaTime, true);
}

void AMyPawn::MoveUpDown(const FInputActionValue& Value)
{
    float UpInput = Value.Get<float>(); //스페이스바는 1.0, 쉬프트는 -1.0이 들어온다?
    float DeltaTime = GetWorld()->GetDeltaSeconds();
    float MoveSpeed = 800.f;

    if (UpInput > 0.0f)
    {
        //스페이스바를 누르고 있으면 누적된 중력 속도를 0으로 초기화하여 추락을 멈추게 한다.
        VerticalVelocity = 0.0f;
    }
    //비행체니까 나의 머리 위(UpVector) 방향으로 이동한다.
    FVector UpDirection = GetActorUpVector();
    AddActorLocalOffset(UpDirection * UpInput * MoveSpeed * DeltaTime, true);
}

void AMyPawn::Roll(const FInputActionValue& Value)
{
    float RollInput = Value.Get<float>(); // Q(-1.0), E(1.0)
    float DeltaTime = GetWorld()->GetDeltaSeconds();
    float RollSpeed = 100.0f; // 회전 속도

    // 현재 회전값에 Roll(기울기)만 더해줍니다.
    AddActorLocalRotation(FRotator(0, 0, RollInput * RollSpeed * DeltaTime));
}
