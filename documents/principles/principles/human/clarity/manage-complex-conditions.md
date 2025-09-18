# Principle: 복잡한 조건을 명시적으로 관리하라

---

## 1. 핵심 정의

> 복잡한 조건은 명확한 이름의 변수나 함수로 분리하라.

## 2. 근거 (Why?)

복잡한 조건식은 가독성을 해치고 오류를 유발합니다. 조건을 의미 단위로 분리하고 명명하면 비즈니스 로직이 명확해지고 유지보수성이 향상됩니다.

- _비즈니스 로직의 이해도를 향상시킵니다_
- _조건별 의미 파악을 용이하게 합니다_
- _개별 조건에 대한 테스트 가능성을 증가시킵니다_
- _조건 로직의 재사용성을 향상시킵니다_
- _복잡한 조건에서 실수를 방지합니다_

## 3. 구현 (How?)

### 해야 할 것

- 복잡한 조건을 명명된 변수로 분리하라
- 비즈니스 로직을 의도가 드러나는 함수로 추출하라
- 조기 반환(guard clause)을 사용하여 중첩을 줄여라
- 각 조건의 비즈니스 의미를 명확히 표현하라

### 하지 말아야 할 것

- 모든 조건을 한 줄에 나열하지 마라
- 깊이 중첩된 조건문을 만들지 마라
- 매직 넘버와 암호화된 조건을 사용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Break complex conditions into named variables
isWeekend = (day == 'SAT' || day == 'SUN')
isHoliday = holidays.includes(date)
isPeakHour = (hour >= 18 && hour <= 21)
isSpecialRate = isWeekend || isHoliday || isPeakHour

// Extract business logic into functions
function isEligibleForPromotion(user) {
    hasMinimumPurchases = (user.purchaseCount >= 10)
    isActiveMember = (user.lastLoginDays < 30)
    hasGoodCredit = (user.creditScore > 700)

    return hasMinimumPurchases && isActiveMember && hasGoodCredit
}

// Use guard clauses for early returns
function processOrder(order) {
    if (!order) return                    // no order to process
    if (!order.items.length) return      // empty order
    if (order.status != 'PENDING') return // already processed

    // main processing logic here
    calculateTotal(order)
    chargeCustomer(order)
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// All conditions crammed into one line - unreadable
if ((day == 'SAT' || day == 'SUN' || holidays.includes(date)) &&
    hour >= 18 && hour <= 21 && user.type == 'PREMIUM') {
    applySpecialRate()  // what triggers this rate?
}

// Deeply nested conditions create pyramid of doom
if (user) {
    if (user.age >= 18) {
        if (user.verified) {
            if (user.balance > 0) {
                processPayment()  // buried logic
            }
        }
    }
}

// Magic numbers and cryptic conditions
if (x > 5 && y < 10 && z % 2 == 0 && flag & 0x04) {
    doSomething()  // what do these numbers mean?
}
```
