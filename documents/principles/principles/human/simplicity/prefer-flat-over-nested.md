# Principle: 중첩보다 평면을 선택하라

---

## 1. 핵심 정의

> 깊은 중첩 구조보다 평평한 구조를 선호하여 코드의 복잡도를 감소시켜야 한다.

## 2. 근거 (Why?)

중첩된 구조는 코드를 읽고 이해하기 어렵게 만들며, 개발자의 인지 부하를 증가시킵니다. 평면적인 구조는 논리의 흐름을 명확하게 하고, 각 조건과 경로를 독립적으로 이해할 수 있게 도와줍니다.

- _가독성을 향상시킵니다._
- _인지 부하를 감소시킵니다._
- _디버깅을 용이하게 만듭니다._
- _테스트 경로를 단순화합니다._
- _수정 시 실수를 감소시킵니다._

## 3. 구현 (How?)

조기 반환(early return)과 가드 절(guard clauses)을 사용하여 중첩을 줄이고, 복잡한 조건문을 분리하여 평면적인 구조를 만들어야 합니다.

### 해야 할 것

- 조기 반환 패턴(early return) 사용하기
- 가드 절(guard clauses)로 예외 상황 먼저 처리하기
- 복잡한 조건을 별도 함수로 분리하기
- 중첩 레벨을 3단계 이하로 제한하기

### 하지 말아야 할 것

- 6단계 이상의 깊은 중첩 만들지 않기
- else-if 체인을 무한정 연결하지 않기
- 조건문 안에 복잡한 로직 포함하지 않기
- 중첩된 루프를 과도하게 사용하지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Early return pattern
function processRequest(request):
    if request is null:
        return error("Request is null")

    if not request.isValid():
        return error("Invalid request")

    if request.size > maxSize:
        return error("Request too large")

    // Core logic with no nesting
    result = process(request)
    return success(result)

// Guard clauses
function updateUser(user, data):
    if user is null:
        return

    if not user.isActive:
        return

    if not hasPermission(user):
        return

    // Main logic at top level
    user.name = data.name
    user.email = data.email
    save(user)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Deep nesting - hard to read
function handleEvent(event):
    if event is not null:
        if event.type == "click":
            if event.target exists:
                if event.target.enabled:
                    if hasPermission(event.user):
                        if validateData(event.data):
                            // 6 levels deep!
                            processEvent(event)

// Multiple nested conditions
function processSensorData():
    if sensor.initialized:
        if sensor.status == READY:
            value = sensor.read()
            if value > 0:
                if value < MAX_THRESHOLD:
                    if buffer.available:
                        if dma.ready:
                            // Too deeply nested
                            store(value)
```
