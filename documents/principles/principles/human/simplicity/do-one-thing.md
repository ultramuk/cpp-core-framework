# Principle: 한 번에 한 가지만 처리하라

---

## 1. 핵심 정의

> 함수, 메서드, 모듈은 한 번에 하나의 작업만 수행해야 한다.

## 2. 근거 (Why?)

단일 책임 원칙은 코드의 이해성과 유지보수성을 크게 향상시킵니다. 하나의 함수나 클래스가 여러 가지 일을 수행하면 변경 시 예상치 못한 부작용이 발생할 수 있으며, 테스트와 디버깅이 복잡해집니다.

- _코드 이해도를 향상시킵니다._
- _테스트 작성을 용이하게 만듭니다._
- _재사용성을 증가시킵니다._
- _디버깅을 단순화합니다._
- _부작용을 최소화합니다._

## 3. 구현 (How?)

각 함수와 클래스는 명확하고 단일한 목적을 가져야 하며, 그 목적은 이름에서 명확히 드러나야 합니다. 복잡한 작업은 여러 개의 작은 함수로 분해해야 합니다.

### 해야 할 것

- 함수는 하나의 명확한 책임만 갖기
- 함수명이 수행하는 작업을 정확히 표현하기
- 복잡한 로직을 작은 함수들로 분해하기
- 각 클래스는 하나의 개념만 담당하기

### 하지 말아야 할 것

- 하나의 함수에서 여러 작업 수행하지 않기
- "and"나 "or"로 연결되는 복합 작업 만들지 않기
- 부작용을 일으키는 함수 만들지 않기
- 여러 추상화 레벨을 한 함수에 섞지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Single responsibility functions
function calculateTax(amount, rate) {
    // Only calculates tax
    return amount * rate
}

function formatCurrency(amount) {
    // Only formats money display
    return '$' + amount.toFixed(2)
}

function validateEmail(email) {
    // Only validates email format
    return email.includes('@') && email.includes('.')
}

// Clear separation of concerns
class UserValidator {
    validate(user) {
        // Only validation logic
        return user.name && user.email
    }
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Doing too many things
function processUser(userData) {
    // Validates data
    validateUserData(userData)
    // Saves to database
    saveToDatabase(userData)
    // Sends welcome email
    sendWelcomeEmail(userData.email)
    // Updates analytics
    trackUserRegistration(userData)
    // Logs activity
    logUserActivity('registration', userData)
    // Too many responsibilities!
}

// Mixed concerns
class OrderProcessor {
    process(order) {
        calculateTotal(order)     // Math
        validatePayment(order)    // Validation
        updateInventory(order)    // Database
        sendConfirmation(order)   // Email
        generateInvoice(order)    // Document
        // Should be separate classes
    }
}
```
