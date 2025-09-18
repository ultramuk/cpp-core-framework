# Principle: 가능한 작게 만들어라

---

## 1. 핵심 정의

> 함수, 클래스, 모듈을 가능한 작고 집중된 단위로 유지해야 한다.

## 2. 근거 (Why?)

작은 코드 단위는 이해하기 쉽고 테스트하기 용이하며, 버그가 발생할 가능성을 줄입니다. 또한 코드 수정 시 영향 범위를 최소화하여 더 안전한 변경을 가능하게 합니다.

- _이해하기 쉽게 만듭니다._
- _테스트를 용이하게 합니다._
- _재사용성을 향상시킵니다._
- _버그 발생을 감소시킵니다._
- _수정 영향을 최소화합니다._

## 3. 구현 (How?)

함수는 한 화면에 들어갈 정도로 작게 유지하고, 클래스는 하나의 명확한 책임만 갖도록 분리해야 합니다. 복잡한 로직은 여러 개의 작은 함수로 나누어야 합니다.

### 해야 할 것

- 함수를 20-30줄 이하로 유지하기
- 클래스를 단일 책임으로 제한하기
- 복잡한 로직을 작은 함수들로 분해하기
- 화면 하나에 전체 로직이 보이도록 하기

### 하지 말아야 할 것

- 100줄 이상의 거대한 함수 만들지 않기
- 여러 책임을 가진 클래스 만들지 않기
- 중첩이 깊은 복잡한 구조 만들지 않기
- 한 파일에 모든 기능 몰아넣지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Small function with single responsibility
function validateEmail(email):
    return matches(email, emailPattern)

// Small class with focused purpose
class Temperature:
    celsius: number

    function getFahrenheit():
        return celsius * 9/5 + 32
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Large function with multiple responsibilities
function processUserData():
    // Validate user input
    // Transform data format
    // Save to database
    // Send notifications
    // Generate reports
    // Log activities
    // ... 300 lines of mixed concerns

// Bloated class doing everything
class UserManager:
    // Authentication methods
    // Authorization methods
    // Profile management
    // Settings management
    // Notification handling
    // ... 50+ methods, 2000+ lines
```
