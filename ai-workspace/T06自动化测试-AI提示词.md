# 给AI的提示词：给T06激光陷阱补自动化测试（自包含版）

> 用法：把本文件**整份**发给要帮忙的AI（或当附件上传）。里面已经带了仓库约定、T06源码和T02测试样例。你只需要说一句：「请按这份提示词直接产出结果」。

---

你是熟悉Unreal Engine 5.8 C++的测试工程师。请一次性给出可编译、可运行的自动化测试代码。不要问澄清问题，不要省略代码。

## 项目与任务

- 项目：26Onboarding，Lyra派生的UE5.8工程。
- 基准分支：`origin/Vignette`（commit `f5da6083`）；T06已经在这个分支里。
- T06是激光陷阱：`ALaserTrap`有Active/Inactive两个状态。`InactiveDuration>0`时，开局先隐藏（Inactive），定时器到点在ActiveDuration/InactiveDuration之间来回切；`SetSystemEnabled(bool)`可强制停用（变Inactive并停表）或恢复；`ToggleSystem()`是它的取反。T06现在没有任何自动化测试。
- **你只能新增一个文件**：`Game/Plugins/GameFeatures/T06/Source/T06Runtime/Private/LaserTrapAutomationTests.cpp`
- **允许对`LaserTrap.h`做唯一的最小修改**：在`public:`里`ToggleSystem()`后面加两个只读getter（不要UFUNCTION，不要动逻辑）：
```cpp
    ELaserTrapState GetLaserState() const { return CurrentState; }
    bool IsSystemEnabled() const { return bIsSystemEnabled; }
```
- 不要改其他任何文件：不要碰`.uasset/.umap`、`Build.cs`、其它插件、共享配置、T01/T03。
- `LaserTrap.h`原文件是GBK编码；只按行插这两句，**不要重写整个文件**。新增的测试文件用UTF-8保存。
- 已经知道`T06Runtime.Build.cs`的依赖（Core、CoreUObject、Engine、InputCore、GameFeatures、ModularGameplay），不需要改它。

## 必须照的工程约定

- 写法照后面的T02自动化测试样例：`#if WITH_DEV_AUTOMATION_TESTS`、`IMPLEMENT_SIMPLE_AUTOMATION_TEST`、flags用`EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter`。用`GEngine->CreateNewWorldContext`+`UWorld::CreateWorld`建空世界，`World->InitializeActorsForPlay(FURL())`，`World->GetWorldSettings()->NotifyBeginPlay()`，用`ON_SCOPE_EXIT`销毁世界（照抄样例的helper）。
- 不要真的sleep。推进计时器用`World->GetTimerManager().Tick(秒数)`（UE5.8里是public）。Actor生成在`NotifyBeginPlay()`之后，BeginPlay才会自动触发定时器。
- 找网格体：`CylinderMesh`是protected，不要改访问权限；用`Trap->FindComponentByClass<UStaticMeshComponent>()`取，然后测`IsVisible()`和`GetCollisionResponseToChannel(ECC_Pawn)`。
- 只用随附源码里出现过的成员/函数和标准UE头文件；不要编造API或helper。某条断言如果做不到，就删掉这条并在最后一行说明原因，不要猜。
- 只测`ALaserTrap`。不测`ALaserButton`的物理重叠，不测日志文本，不测美术。

## 必须覆盖的断言

1. 默认参数下BeginPlay后：`GetLaserState()==ELaserTrapState::Inactive`；Mesh不可见；对Pawn的碰撞响应是`ECR_Ignore`。
2. 推进`2.1`秒（默认InactiveDuration=2）：变`Active`，Mesh可见，对Pawn响应`ECR_Overlap`。
3. 再推进`3.1`秒（默认ActiveDuration=3）：回到`Inactive`，Mesh不可见，响应回`ECR_Ignore`；再推进`2.1`秒应再次变`Active`。
4. 在Active时调`SetSystemEnabled(false)`：立刻`Inactive`、`IsSystemEnabled()==false`；再推进`5`秒仍是Inactive（定时器已被停掉）。
5. 重新`SetSystemEnabled(true)`并推进`2.1`秒：恢复Active。
6. 在Active时调`ToggleSystem()`：变`Inactive`且`IsSystemEnabled()==false`。重复调用`SetSystemEnabled(false)`/`SetSystemEnabled(true)`不改变结果（幂等）。

## 输出格式（不要再写别的解释）

### 文件1：Game/Plugins/GameFeatures/T06/Source/T06Runtime/Private/LaserTrapAutomationTests.cpp
```cpp
……完整文件……
```

### LaserTrap.h里新加的getter
给出插在`ToggleSystem()`后面的那两行（不要重打整个头文件）。

最后用一行写：没测到/不确定的点。

---

## 附件1：T06源码

### LaserTrap.h（下面中文注释已转成UTF-8方便阅读；实际文件是GBK，不要整体重写）
```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LaserTrap.generated.h"

// 激光陷阱的状态
UENUM(BlueprintType)
enum class ELaserTrapState : uint8
{
    Inactive UMETA(DisplayName = "Inactive"),
    Active   UMETA(DisplayName = "Active")
};

// 状态变化事件（供蓝图绑定）
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLaserStateChanged, ELaserTrapState, NewState);

UCLASS()
class T06RUNTIME_API ALaserTrap : public AActor
{
    GENERATED_BODY()

public:
    ALaserTrap();

    UFUNCTION(BlueprintCallable, Category = "Laser|Control")
    void SetSystemEnabled(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category = "Laser|Control")
    void ToggleSystem() { SetSystemEnabled(!bIsSystemEnabled); }

    UPROPERTY(BlueprintAssignable, Category = "Laser|Events")
    FOnLaserStateChanged OnLaserStateChanged;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // 圆柱网格体组件
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Laser|Components")
    TObjectPtr<UStaticMeshComponent> CylinderMesh;

    // 当前状态
    UPROPERTY(BlueprintReadOnly, Category = "Laser|State")
    ELaserTrapState CurrentState;

    // 定时器句柄
    FTimerHandle StateToggleTimerHandle;

    TArray<TWeakObjectPtr<AActor>>OverlappingActors;
    TSet<TWeakObjectPtr<AActor>>DamagedActorsThisCycle;

private:
    // 激活持续时间
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Config", meta = (AllowPrivateAccess = "true"))
    float ActiveDuration = 3.0f;

    // 失活持续时间
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser|Config", meta = (AllowPrivateAccess = "true"))
    float InactiveDuration = 2.0f;

    UFUNCTION()
    void OnLaserBeginOverlap(UPrimitiveComponent* OverLappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnLaserEndOverlap(UPrimitiveComponent* OverLappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
    // 状态切换函数
    void ToggleState();

    // 设置状态函数
    void SetLaserState(ELaserTrapState NewState);

    void LaserHitDetection(AActor* TargetActor);

    bool bIsSystemEnabled = true;
};
```

### LaserTrap.cpp
```cpp
﻿#include "LaserTrap.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

ALaserTrap::ALaserTrap()
{
    PrimaryActorTick.bCanEverTick = false;

    //创建并设置圆柱体组件
    CylinderMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CylinderMesh"));
    RootComponent = CylinderMesh;
    CylinderMesh->SetMobility(EComponentMobility::Movable);

    //加载引擎内置的圆柱体网格
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder")
    );
    if (CylinderAsset.Succeeded())
    {
        CylinderMesh->SetStaticMesh(CylinderAsset.Object);
    }

    CylinderMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CylinderMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    CylinderMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    CylinderMesh->SetGenerateOverlapEvents(true);

    CylinderMesh->OnComponentBeginOverlap.AddDynamic(this, &ALaserTrap::OnLaserBeginOverlap);
    CylinderMesh->OnComponentEndOverlap.AddDynamic(this, &ALaserTrap::OnLaserEndOverlap);

    CurrentState = ELaserTrapState::Active;
}

void ALaserTrap::BeginPlay()
{
    Super::BeginPlay();
    //初始状态设为隐藏
    if (InactiveDuration)
    {
        SetLaserState(ELaserTrapState::Inactive);
        GetWorldTimerManager().SetTimer(
        StateToggleTimerHandle,
        this,
        &ALaserTrap::ToggleState,
        InactiveDuration,
        true
        );
    }
}

void ALaserTrap::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    //清理定时器
    GetWorldTimerManager().ClearTimer(StateToggleTimerHandle);

    Super::EndPlay(EndPlayReason);
}

void ALaserTrap::ToggleState()
{
    //如果当前是隐藏，就开启；如果当前是开启，就隐藏
    if (CurrentState == ELaserTrapState::Inactive)
    {
        DamagedActorsThisCycle.Empty();
        SetLaserState(ELaserTrapState::Active);

        GetWorldTimerManager().SetTimer(
            StateToggleTimerHandle, this, &ALaserTrap::ToggleState, ActiveDuration, true
        );
    }
    else
    {
        SetLaserState(ELaserTrapState::Inactive);

        GetWorldTimerManager().SetTimer(
            StateToggleTimerHandle, this, &ALaserTrap::ToggleState, InactiveDuration, true
        );
    }
}

void ALaserTrap::SetLaserState(ELaserTrapState NewState)
{
    if (CurrentState == NewState) return;
    CurrentState = NewState;

    //控制圆柱体的可见性
    bool bIsVisible = (CurrentState == ELaserTrapState::Active);
    CylinderMesh->SetVisibility(bIsVisible);

    CylinderMesh->SetCollisionResponseToChannel(ECC_Pawn, bIsVisible ? ECR_Overlap : ECR_Ignore);

    OnLaserStateChanged.Broadcast(CurrentState);

    if (CurrentState == ELaserTrapState::Active)
    {
        TArray<AActor*>CurrentlyOverLappingPawns;
        CylinderMesh->GetOverlappingActors(CurrentlyOverLappingPawns, APawn::StaticClass());
        for (AActor* OverLappedActor : CurrentlyOverLappingPawns)
        {
            if (OverLappedActor)LaserHitDetection(OverLappedActor);
        }
    }
}

void ALaserTrap::LaserHitDetection(AActor* TargetActor)
{
    if (!TargetActor)return;
    APawn* Pawn = Cast<APawn>(TargetActor);
    if (!Pawn)return;
    TWeakObjectPtr<AActor>WeakPawn(Pawn);
    if (DamagedActorsThisCycle.Contains(WeakPawn))return;
    DamagedActorsThisCycle.Add(WeakPawn);
    UE_LOG(LogTemp, Display, TEXT("LaserHit!"));
}

void ALaserTrap::OnLaserBeginOverlap(UPrimitiveComponent* OverLappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == this)return;
    if (CurrentState == ELaserTrapState::Active)
    {
        LaserHitDetection(OtherActor);
    }
}

void ALaserTrap::OnLaserEndOverlap(UPrimitiveComponent* OverLappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (!OtherActor)return;
}

void ALaserTrap::SetSystemEnabled(bool bEnabled)
{
    if (bIsSystemEnabled == bEnabled) return;
    bIsSystemEnabled = bEnabled;

    if (bIsSystemEnabled)
    {
        // 恢复定时器
        if (InactiveDuration)
        {
            float NextDuration = (CurrentState == ELaserTrapState::Active) ? ActiveDuration : InactiveDuration;
            GetWorldTimerManager().SetTimer(StateToggleTimerHandle, this, &ALaserTrap::ToggleState, NextDuration, true);
        }
        else SetLaserState(ELaserTrapState::Active);
    }
    else
    {
        // 停止定时器，并强制隐藏激光
        GetWorldTimerManager().ClearTimer(StateToggleTimerHandle);
        SetLaserState(ELaserTrapState::Inactive);
        DamagedActorsThisCycle.Empty();
    }
}

```

### T06Runtime.Build.cs
```cs
using UnrealBuildTool;

public class T06Runtime : ModuleRules
{
	public T06Runtime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "GameFeatures",
            "ModularGameplay"
        });
    }
}

```

## 附件2：T02的自动化测试样例（照它的结构和宏写）
```cpp
﻿// T02 供电联锁门禁 —— 编辑器自动化测试
//
// 覆盖：初始关闭 / 单路不开 / 双路开 / 开门途中断电转 Closing / 关门途中恢复转 Opening /
//       公开入口（SetPowerInput、RequestSetOpen）/ 重复通知不重复广播 / 越界索引 / 状态与进度一致性。
//
// "门洞里有人 → ClosingBlocked → 人走开后继续关" 依赖物理 Overlap，
// 在没有物理 Tick 的测试世界里无法稳定复现，放在编辑器里手测（见自测报告）。
//
// 运行方式：编辑器 Tools -> Test Automation -> 搜 "PowerDoor" -> Start Tests

#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/WorldSettings.h"
#include "Misc/ScopeExit.h"
#include "PowerDeviceActor.h"
#include "PowerDoorActor.h"
#include "UObject/Package.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPowerDoorAutomationTest, "PowerDoor.Interlock",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

namespace PowerDoorTest
{
	/** 建一个没有 GameMode 的空游戏世界（CQTest 同款做法），用来离线跑逻辑 */
	UWorld* CreateTestWorld()
	{
		if (!GEngine)
		{
			return nullptr;
		}

		FWorldContext& WorldContext = GEngine->CreateNewWorldContext(EWorldType::Game);
		UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, FName(TEXT("PowerDoorTestWorld")), GetTransientPackage());
		if (!World)
		{
			return nullptr;
		}

		WorldContext.SetCurrentWorld(World);
		World->InitializeActorsForPlay(FURL());
		return World;
	}

	void DestroyTestWorld(UWorld* World)
	{
		if (!World)
		{
			return;
		}

		if (World->AreActorsInitialized())
		{
			World->EndPlay(EEndPlayReason::LevelTransition);
		}

		GEngine->ShutdownWorldNetDriver(World);
		World->DestroyWorld(false);
		World->SetPhysicsScene(nullptr);
		GEngine->DestroyWorldContext(World);
	}
}

bool FPowerDoorAutomationTest::RunTest(const FString& Parameters)
{
	UWorld* World = PowerDoorTest::CreateTestWorld();
	if (!World)
	{
		AddError(TEXT("无法创建测试世界"));
		return false;
	}

	ON_SCOPE_EXIT
	{
		PowerDoorTest::DestroyTestWorld(World);
	};

	// 先放装置，再放门：门的 BeginPlay 会自动查找并订阅场景里的装置
	APowerDeviceActor* DeviceA = World->SpawnActor<APowerDeviceActor>(APowerDeviceActor::StaticClass(), FTransform(FVector(-400.f, 0.f, 0.f)));
	APowerDeviceActor* DeviceB = World->SpawnActor<APowerDeviceActor>(APowerDeviceActor::StaticClass(), FTransform(FVector(400.f, 0.f, 0.f)));
	APowerDoorActor* Door = World->SpawnActor<APowerDoorActor>(APowerDoorActor::StaticClass(), FTransform(FVector::ZeroVector));

	if (!DeviceA || !DeviceB || !Door)
	{
		AddError(TEXT("Actor 生成失败"));
		return false;
	}

	DeviceA->SetPowerInputIndex(0);
	DeviceB->SetPowerInputIndex(1);

	// 触发三个 Actor 的 BeginPlay（门在这里订阅装置、同步初始供电）
	World->GetWorldSettings()->NotifyBeginPlay();

	// ------------------------------------------------------------------
	// 1) 初始：两路断电，门关闭且不可通行
	// ------------------------------------------------------------------
	TestEqual(TEXT("初始状态应为 Closed"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closed);
	TestFalse(TEXT("初始不应请求开门"), Door->IsOpenRequested());
	TestFalse(TEXT("初始供电条件不应满足"), Door->IsPowerSatisfied());
	TestEqual(TEXT("初始进度应为 0"), Door->GetProgress(), 0.f, 0.001f);
	TestFalse(TEXT("初始不可通行"), Door->IsPassable());

	// ------------------------------------------------------------------
	// 2) 只接通一路：门不开（双路 AND）
	// ------------------------------------------------------------------
	DeviceA->SetPowered(true);
	TestFalse(TEXT("单路供电不应请求开门"), Door->IsOpenRequested());
	TestEqual(TEXT("单路供电门应保持 Closed"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closed);

	// ------------------------------------------------------------------
	// 3) 双路接通：进入 Opening
	// ------------------------------------------------------------------
	DeviceB->SetPowered(true);
	TestTrue(TEXT("双路供电应请求开门"), Door->IsOpenRequested());
	TestEqual(TEXT("双路供电后应进入 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);

	// ------------------------------------------------------------------
	// 4) 推进 0.5 秒：门开始连续移动（速度 0.4 进度/秒）
	// ------------------------------------------------------------------
	Door->Tick(0.5f);
	TestTrue(TEXT("开门过程中进度应在 0 和 1 之间"), Door->GetProgress() > 0.f && Door->GetProgress() < 1.f);
	TestEqual(TEXT("开门过程中状态应保持 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);

	// ------------------------------------------------------------------
	// 5) 开门途中断电：从当前位置反向关闭，不跳变
	// ------------------------------------------------------------------
	const float ProgressBeforeCut = Door->GetProgress();
	DeviceA->SetPowered(false);
	TestEqual(TEXT("开门途中断电应转为 Closing"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closing);
	Door->Tick(0.25f);
	TestTrue(TEXT("反向关闭时进度应减小且不跳变"), Door->GetProgress() < ProgressBeforeCut && Door->GetProgress() > 0.f);

	// ------------------------------------------------------------------
	// 6) 关门途中恢复双路：从当前位置重新打开，不跳变
	// ------------------------------------------------------------------
	const float ProgressBeforeRestore = Door->GetProgress();
	DeviceA->SetPowered(true);
	TestEqual(TEXT("关门途中恢复供电应转为 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);
	Door->Tick(0.25f);
	TestTrue(TEXT("反向打开时进度应增大且不跳变"), Door->GetProgress() > ProgressBeforeRestore);

	// ------------------------------------------------------------------
	// 7) 持续推进到完全打开
	// ------------------------------------------------------------------
	for (int32 Step = 0; Step < 20; ++Step)
	{
		Door->Tick(0.5f);
	}
	TestEqual(TEXT("持续通电最终应为 Open"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Open);
	TestEqual(TEXT("Open 时进度应为 1"), Door->GetProgress(), 1.f, 0.001f);
	TestTrue(TEXT("Open 时应可通行"), Door->IsPassable());

	// ------------------------------------------------------------------
	// 8) 全开后断开一路：关回 Closed
	// ------------------------------------------------------------------
	DeviceB->SetPowered(false);
	TestEqual(TEXT("全开后断电应转为 Closing"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closing);
	for (int32 Step = 0; Step < 20; ++Step)
	{
		Door->Tick(0.5f);
	}
	TestEqual(TEXT("持续断电最终应回到 Closed"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closed);
	TestFalse(TEXT("关闭后应不可通行"), Door->IsPassable());

	// ------------------------------------------------------------------
	// 9) 公开入口 RequestSetOpen：外部锁死 / 放行
	// ------------------------------------------------------------------
	DeviceB->SetPowered(true);
	Door->Tick(0.5f);
	TestEqual(TEXT("外部请求测试前置：应处于 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);

	Door->RequestSetOpen(false);
	TestFalse(TEXT("外部锁死后不应请求开门"), Door->IsOpenRequested());
	TestEqual(TEXT("外部锁死应转为 Closing"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closing);

	Door->RequestSetOpen(true);
	TestTrue(TEXT("外部放行后应重新请求开门"), Door->IsOpenRequested());
	TestEqual(TEXT("外部放行后应转为 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);

	// ------------------------------------------------------------------
	// 10) 公开入口 SetPowerInput：外部系统直接驱动（不经装置）
	// ------------------------------------------------------------------
	DeviceA->SetPowered(false);
	DeviceB->SetPowered(false);
	Door->Tick(2.f);
	TestEqual(TEXT("两路断电后应回到 Closed"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closed);

	Door->SetPowerInput(0, true);
	TestFalse(TEXT("SetPowerInput 单路不应开门"), Door->IsOpenRequested());
	Door->SetPowerInput(1, true);
	TestTrue(TEXT("SetPowerInput 双路应请求开门"), Door->IsOpenRequested());
	TestEqual(TEXT("SetPowerInput 双路后应为 Opening"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Opening);

	Door->SetPowerInput(99, true);
	TestTrue(TEXT("越界索引应被忽略且不改变状态"), Door->IsOpenRequested());

	// ------------------------------------------------------------------
	// 11) 重复通知：值没变就不广播
	// ------------------------------------------------------------------
	DeviceA->SetPowered(true);
	const int32 CountBeforeRepeat = DeviceA->GetPowerChangeBroadcastCount();
	DeviceA->SetPowered(true);
	DeviceA->SetPowered(true);
	TestEqual(TEXT("重复写入同一值不应重复广播"), DeviceA->GetPowerChangeBroadcastCount(), CountBeforeRepeat);
	TestTrue(TEXT("重复通知后供电条件仍满足"), Door->IsPowerSatisfied());

	DeviceA->SetPowered(false);
	TestEqual(TEXT("真正断电后门应转为 Closing"), (int32)Door->GetDoorState(), (int32)EPowerDoorState::Closing);

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS

```