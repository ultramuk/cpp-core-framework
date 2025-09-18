# Principle: 전역변수를 사용하지 마라

---

## 1. 핵심 정의

> 전역 범위의 변수 사용을 피하고 명시적인 의존성 전달을 선호해야 한다.

## 2. 근거 (Why?)

전역 변수는 코드의 예측 가능성을 해치고 숨겨진 의존성을 만들어냅니다. 이는 테스트 작성을 어렵게 하고, 멀티스레딩 환경에서 동시성 문제를 일으킬 수 있으며, 코드 간의 결합도를 증가시킵니다.

- _예측 불가능한 부작용을 방지합니다._
- _테스트 어려움을 해소합니다._
- _동시성 문제를 방지합니다._
- _코드 결합도를 감소시킵니다._
- _디버깅 복잡성을 감소시킵니다._

## 3. 구현 (How?)

전역 변수 대신 함수 매개변수나 클래스 멤버를 통해 의존성을 명시적으로 전달하고, 상태가 필요한 경우 적절한 범위의 컨테이너나 모듈을 사용해야 합니다.

### 해야 할 것

- 의존성을 함수 매개변수로 명시적 전달하기
- 클래스나 모듈로 상태 캡슐화하기
- 국지적 범위에서 변수 사용하기
- 설정 값은 의존성 주입으로 처리하기

### 하지 말아야 할 것

- 전역 범위에 변수 선언하지 않기
- 전역 객체에 임의 속성 추가하지 않기
- 숨겨진 의존성 만들지 않기
- 전역 상태를 직접 수정하지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Parameter passing instead of globals
function processData(data, config, logger) {
    // All dependencies passed explicitly
    logger.info('Processing data...')
    return transform(data, config)
}

// Module scope encapsulation
class ConfigManager {
    private state = {}

    getConfig() {
        return copy(this.state)  // Controlled access
    }
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Global pollution
var currentUser = null  // Global scope
var appConfig = {}      // Shared mutable state
window.userData = {}    // Browser global

// Hidden dependencies
function calculate() {
    // Where do these come from?
    return globalRate * globalValue
}

// Global state mutation
function processLogin(user) {
    currentUser = user      // Side effect
    isAuthenticated = true  // Another global
}
```
