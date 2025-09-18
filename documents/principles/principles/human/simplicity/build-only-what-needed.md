# Principle: 필요한 것만 만들어라

---

## 1. 핵심 정의

> 실제로 필요한 기능만 구현하고, 추측 기반 개발을 금지해야 한다.

## 2. 근거 (Why?)

현재 요구사항에 기반하여 개발함으로써 코드베이스를 간결하게 유지하고 개발 효율성을 극대화할 수 있습니다. 미래의 요구사항을 추측하여 미리 구현하는 것은 종종 불필요한 복잡성을 야기하고 유지보수 비용을 증가시킵니다.

- _불필요한 복잡성을 방지합니다._
- _개발 시간을 단축시킵니다._
- _유지보수 부담을 감소시킵니다._
- _코드베이스를 간결하게 유지합니다._
- _실제 요구사항에 집중할 수 있게 합니다._

## 3. 구현 (How?)

현재 명확히 정의된 요구사항만을 구현하고, 추후 필요할 것 같은 기능은 실제로 필요해질 때까지 기다려야 합니다.

### 해야 할 것

- 현재 요구사항에 명시된 기능만 구현하기
- YAGNI(You Aren't Gonna Need It) 원칙 적용하기
- 최소 기능으로 시작하여 점진적으로 확장하기
- 실제 사용 사례에 기반한 개발하기

### 하지 말아야 할 것

- 미래에 필요할 것 같은 기능 미리 구현하지 않기
- 사용되지 않는 포맷이나 옵션 추가하지 않기
- 추측에 기반한 확장성 고려하지 않기
- 과도하게 일반화된 솔루션 만들지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Build minimal viable functionality
class UserService {
    createUser(name, email) {
        // Only essential fields
        return { id: generateId(), name, email }
    }

    // Add features when actually needed
    // NOT implementing: avatars, preferences, etc.
}

// YAGNI principle
function processOrder(items) {
    // Handle current requirements only
    return calculateTotal(items)
    // Don't build for "what if" scenarios
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Over-engineering
class ConfigManager {
    // 5 formats but only using JSON
    parseXML(data) { ... }
    parseYAML(data) { ... }
    parseJSON(data) { ... }  // Only this is used
    parseTOML(data) { ... }
    parseINI(data) { ... }
}

// Speculative features
class User {
    // 20 fields "for future use"
    name, email, avatar, theme, language,
    timezone, notifications, permissions,
    preferences, settings, metadata...
    // Only name and email are actually used
}
```
