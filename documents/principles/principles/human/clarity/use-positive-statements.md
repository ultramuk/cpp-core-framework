# Principle: 긍정문으로 작성하라

---

## 1. 핵심 정의

> 조건문과 변수명은 부정보다 긍정 형태로 표현하라.

## 2. 근거 (Why?)

부정형 표현은 인간의 뇌가 처리하기 어려우며, 특히 이중 부정이나 복합 부정 조건은 논리적 오류를 유발하기 쉽습니다. 긍정형 표현은 코드의 의도를 명확하게 하고 인지 부하를 줄여줍니다.

- _인지 처리 속도를 향상시킵니다_
- _논리 오류 가능성을 감소시킵니다_
- _이중 부정으로 인한 혼란을 방지합니다_
- _코드 의도를 명확하게 표현합니다_
- _디버깅 시 직관적 이해를 돕습니다_

## 3. 구현 (How?)

### 해야 할 것

- 불린 변수를 긍정형 이름으로 명명하라
- 조건문을 긍정 조건부터 처리하라
- 상태를 나타내는 플래그를 긍정형으로 정의하라
- 함수명을 긍정적 동작으로 표현하라

### 하지 말아야 할 것

- 이중 부정이나 복합 부정을 만들지 마라
- 부정형 변수명을 사용하지 마라
- 논리를 복잡하게 만드는 부정 조건을 사용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Use positive naming for flags and conditions
isEnabled = true           // not isDisabled
hasPermission = checkUser() // not noPermission
canExecute = validate()    // not cannotExecute
isVisible = show()         // not isHidden

// Structure conditions positively
if (isLoggedIn) {
    processUserRequest()   // handle logged in state
} else {
    redirectToLogin()      // handle not logged in
}

// Use positive flags
includeHeader = true
allowCache = true
enableLogging = true

// Clear positive logic flow
if (isValidUser && hasAccess) {
    grantPermission()
} else {
    denyAccess()
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Negative naming creates confusion
isNotValid = false        // confusing double negative
disableCache = true       // negative action
noPermission = true       // negative state
isInvisible = false       // what does false mean here?

// Complex negative conditions are hard to read
if (!isNotEnabled) {      // double negative confusion
    doSomething()
}
if (!hasNoErrors) {       // triple negative thinking required
    handleError()
}

// Multiple negations are cognitive burden
if (!isDisabled == false) { // what state is this really?
    execute()
}
isNotInvalid = !isValid   // reader must decode multiple negations

// Nested negative logic creates confusion
if (!isNotAuthorized) {
    if (!cannotAccess) {
        processRequest()   // when does this actually run?
    }
}
```
