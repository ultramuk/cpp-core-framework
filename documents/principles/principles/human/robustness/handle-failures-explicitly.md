# Principle: 실패를 명시적으로 처리하라

---

## 1. 핵심 정의

> 모든 실패 가능성을 예상하고, 각 경우에 대한 명확한 처리 방법을 구현하라.

## 2. 근거 (Why?)

예상 가능한 모든 실패 시나리오를 명시적으로 다루는 것은 견고한 시스템을 구축하는 핵심입니다. 실패를 숨기거나 무시하는 것보다 명시적으로 처리하는 것이 장기적으로 훨씬 안전하고 신뢰할 수 있는 코드를 만듭니다.

- _시스템 전체의 안정성과 신뢰성 향상_
- _디버깅 시간 단축 및 문제 원인 추적 용이_
- _사용자에게 명확한 피드백 제공으로 경험 개선_
- _데이터 무결성 보장 및 일관성 유지_
- _예측 가능한 시스템 동작 보장_

## 3. 구현 (How?)

실패를 명시적으로 처리하기 위해서는 모든 가능한 실패 시나리오를 식별하고 각각에 대한 적절한 대응을 정의해야 합니다.

### 해야 할 것

- 모든 실패 케이스를 사전에 식별하고 문서화
- 각 실패 케이스별 명확한 처리 로직 구현
- 실패 시 의미 있는 오류 메시지 제공
- 실패 상황을 로깅하여 추후 분석 가능하게 함
- 예상치 못한 실패에 대한 기본 처리 로직 구현

### 하지 말아야 할 것

- 오류를 무시하거나 숨기는 행위
- 모호하거나 의미 없는 오류 메시지 제공
- 실패 상황에서 성공인 것처럼 거짓 반환
- 예외를 잡고만 두고 아무 처리 안 함
- 실패 원인을 추적할 수 없는 일반적 예외 처리

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Explicit failure handling
function saveDocument(document):
    // Check preconditions
    if document is null:
        return error("Document cannot be null")

    if not document.isValid():
        return error("Document validation failed")

    // Try to save with explicit error cases
    result = database.save(document)

    if result is NetworkError:
        log("Network failure during save")
        return error("Unable to reach database")

    if result is DiskFullError:
        log("Disk space exhausted")
        notifyAdmin("Disk full on database server")
        return error("Storage full")

    if result is Success:
        log("Document saved: " + document.id)
        return success(document.id)

    // Unexpected error - still handle it
    return error("Unknown save error: " + result)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Ignored failures - dangerous
function updateUserProfile(userId, data):
    // No null check
    user = getUser(userId)
    user.name = data.name  // What if user is null?

    // No validation
    user.age = data.age  // What if age is negative?

    // Silent failure
    try:
        saveUser(user)
    catch:
        // Error swallowed - user thinks it saved

    return "Success"  // Lies to caller
```
