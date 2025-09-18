# Principle: 에러를 즉시 처리하라

---

## 1. 핵심 정의

> 에러가 발생한 지점에서 즉시 처리하거나, 명확한 이유와 함께 상위로 전파하라.

## 2. 근거 (Why?)

에러를 즉시 처리하는 것은 문제의 원인과 맥락을 보존하는 가장 효과적인 방법입니다. 에러를 지연시키거나 누적시키면 원인 추적이 어려워지고 시스템 상태가 불일치하게 될 가능성이 높아집니다.

- _문제 발생 지점에서의 정확한 원인 추적 가능_
- _에러 전파 경로 최소화로 복잡성 감소_
- _빠른 실패 원칙으로 시스템 안정성 확보_
- _디버깅 효율성 및 개발 생산성 향상_
- _시스템 상태의 일관성과 예측 가능성 유지_

## 3. 구현 (How?)

에러를 즉시 처리하기 위해서는 각 연산 후 바로 상태를 확인하고 적절한 조치를 취해야 합니다.

### 해야 할 것

- 각 연산 수행 후 즉시 에러 상태 확인
- 에러 발생 시 즉시 로깅 및 상황 기록
- 복구 가능한 에러는 해당 지점에서 복구 시도
- 복구 불가능한 에러는 명확한 메시지와 함께 상위 전파
- 에러 발생 시 리소스 정리 및 상태 복원

### 하지 말아야 할 것

- 에러를 변수에 저장하고 나중에 처리
- 에러가 발생했음에도 계속 진행
- 에러를 무시하거나 숨기는 행위
- 모호한 에러 메시지나 컨텍스트 손실
- 부분적으로만 완료된 상태 방치

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Handle errors at point of occurrence
function readConfiguration(path):
    file = openFile(path)
    if file is error:
        log("Cannot open config file: " + path)
        return error("Configuration not found")

    data = parseJSON(file)
    if data is error:
        log("Invalid JSON in config: " + path)
        closeFile(file)
        return error("Configuration format invalid")

    closeFile(file)
    return data

// Check and handle immediately
function processUserData(userId):
    user = getUser(userId)
    if user is null:
        return error("User not found: " + userId)

    // Continue only if no error
    return transform(user)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Delayed error handling - problematic
function processMultipleSteps():
    error = null

    // Step 1
    result1 = doStep1()
    if result1 is error:
        error = result1  // Save for later?

    // Step 2 - continues despite error
    result2 = doStep2()

    // Much later...
    if error is not null:
        // Which step failed? Context lost
        handle(error)

// Hiding errors
function loadData():
    try:
        return readFile("data.json")
    catch:
        return {}  // Silent failure, returns empty
```
