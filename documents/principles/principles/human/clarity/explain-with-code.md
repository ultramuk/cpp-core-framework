# Principle: 코드로 설명하라

---

## 1. 핵심 정의

> 주석 대신 코드 자체가 의도와 동작을 설명하도록 하라.

## 2. 근거 (Why?)

주석은 코드와 별도로 관리되어 시간이 지나면서 부정확해지거나 거짓말이 됩니다. 반면 코드는 컴파일러가 검증하므로 항상 진실을 말하며, 스스로 설명하는 코드는 유지보수성을 크게 향상시킵니다.

- _주석과 코드 간 불일치로 인한 혼란을 방지합니다_
- _코드 자체의 품질을 향상시킵니다_
- _주석 유지보수 부담을 제거합니다_
- _컴파일러가 검증 가능한 문서화를 제공합니다_
- _가독성과 이해도를 동시에 향상시킵니다_

## 3. 구현 (How?)

### 해야 할 것

- 의미 있는 함수명과 변수명을 사용하라
- 복잡한 조건을 명명된 변수로 추출하라
- 비즈니스 로직을 의도가 드러나는 함수로 분리하라
- 매직 넘버 대신 명명된 상수를 사용하라

### 하지 말아야 할 것

- 코드가 하는 일을 단순히 반복하는 주석을 작성하지 마라
- 코드를 명확히 하는 대신 주석으로 설명하려 하지 마라
- 거짓말하거나 오래된 주석을 그대로 두지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Extract meaningful functions instead of comments
function isEligibleForDiscount(age, membershipLevel) {
    return age >= 65 || membershipLevel == "GOLD"
}

// Use descriptive variable names
daysUntilExpiration = 30
maxRetryAttempts = 3
minimumPasswordLength = 8

// Extract conditions to named variables
isWeekend = (day == 'SAT' || day == 'SUN')
if (isWeekend) {
    applyWeekendRates()
}

// Self-documenting business logic
if (isEligibleForDiscount(user.age, user.membership)) {
    applyDiscount(order)
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Comments that explain unclear code
// Check if user is 65 or older for senior discount
if (a >= 65) {                    // age should be clear from variable name
    applyDiscount()
}

// Magic numbers require comments
expire(30)                        // 30 what? days? minutes?
setLimit(5)                       // 5 what? why 5?

// Cryptic conditions need explanation
// Check if weekend (0=Sunday, 6=Saturday)
if (d == 6 || d == 0) {          // code should be self-evident
    useWeekendPricing()
}

// Comments that lie or become outdated
// Calculates monthly fee (actually calculates daily fee)
calculateFee()
```
