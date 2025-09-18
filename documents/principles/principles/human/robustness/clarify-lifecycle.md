# Principle: 라이프사이클을 명확히 하라

---

## 1. 핵심 정의

> 프로그램이나 객체의 수명을 초기화-동작-종료 단계로 명확히 구분하고, 각 단계에서만 해당 작업을 수행하라.

## 2. 근거 (Why?)

명확한 라이프사이클 관리를 통해 리소스의 생성과 해제를 예측 가능하게 만들 수 있습니다. 이는 메모리 누수와 같은 치명적인 문제를 방지하고 시스템의 안정성을 보장합니다.

- _리소스 관리의 예측 가능성 확보_
- _메모리 누수 및 리소스 누수 방지_
- _상태 변화 추적 및 디버깅 용이성_
- _시스템 전체의 안정성 향상_
- _코드의 의도와 동작 명확화_

## 3. 구현 (How?)

라이프사이클을 명확히 하기 위해서는 각 단계의 역할을 명확히 정의하고 분리해야 합니다.

### 해야 할 것

- 초기화-동작-종료 단계 명확히 구분
- 각 단계별 전용 메서드 구현
- 리소스 할당과 해제의 대칭성 유지
- 상태 체크를 통한 단계별 보호
- RAII(Resource Acquisition Is Initialization) 패턴 적용

### 하지 말아야 할 것

- 동작 중 리소스 할당/해제 혼재
- 조건부 정리로 인한 누수 위험
- 라이프사이클 단계 무시한 메서드 호출
- 불완전한 초기화 상태에서의 동작
- 종료 단계에서의 새로운 리소스 생성

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Clear lifecycle phases
class ResourceManager:
    resources: List
    isInitialized: Boolean

    // Phase 1: Initialize - allocate all resources
    function initialize():
        resources = allocateResources(100)
        connections = createConnections(10)
        buffers = allocateBuffers(1024)

        if any allocation failed:
            cleanup()
            return false

        isInitialized = true
        return true

    // Phase 2: Operation - use resources without allocation
    function process(data):
        if not isInitialized:
            return error("Not initialized")

        // Use pre-allocated resources only
        buffer = getBuffer()
        result = transform(data, buffer)
        releaseBuffer(buffer)

        return result

    // Phase 3: Cleanup - release all resources
    function cleanup():
        for each resource in resources:
            release(resource)

        for each connection in connections:
            close(connection)

        isInitialized = false
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Mixed lifecycle - unclear phases
function processData():
    // Allocating during operation phase
    buffer = allocate(1024)

    result = compute(buffer)

    // Conditional cleanup - memory leak risk
    if result.isValid():
        free(buffer)
    // What if invalid? Memory leaked

    // Late initialization mixed with operation
    if database is null:
        database = createDatabase()

    // Creating resources mid-operation
    tempFile = createTempFile()
    // When is this cleaned up?
```
