# Principle: 의도를 드러내는 이름을 사용하라

---

## 1. 핵심 정의

> 변수, 함수, 클래스 등의 이름이 그 존재 이유와 역할을 명확히 드러내도록 하라.

## 2. 근거 (Why?)

모호하고 축약된 이름은 개발자가 코드를 이해하기 위해 추가적인 시간과 노력을 투자하게 만듭니다. 의도를 드러내는 명명은 코드를 자기 문서화시켜 생산성과 품질을 크게 향상시킵니다.

- _코드 이해 시간을 대폭 단축시킵니다_
- _주석의 필요성을 감소시킵니다_
- _잘못된 사용으로 인한 오류를 방지합니다_
- _코드 리뷰 효율성을 향상시킵니다_
- _디버깅 시 빠른 문제 파악을 가능하게 합니다_

## 3. 구현 (How?)

### 해야 할 것

- 함수명에 수행하는 동작과 목적을 명시하라
- 변수명에 저장하는 데이터의 종류와 의미를 포함하라
- 불린 변수는 질문 형태로 명명하라
- 단위나 타입이 중요한 경우 이름에 포함하라

### 하지 말아야 할 것

- 축약어나 약어로 의미를 모호하게 만들지 마라
- 일반적이고 모호한 이름(data, info, obj)을 사용하지 마라
- 주석이 필요할 정도로 불분명한 이름을 사용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Functions reveal their purpose clearly
function calculateTotalPrice(items, taxRate) {
    return items.sum() * (1 + taxRate)
}

// Variables reveal what they contain
isUserLoggedIn = checkLoginStatus()     // boolean state
maxRetryCount = 3                       // constant with unit
userAccountBalance = 1250.75            // amount in currency
delayInSeconds = 30                     // time with unit

// Classes reveal their responsibility
class EmailValidator {
    validate(email) { return isValidEmail(email) }
}

// Clear purpose and domain context
function processOrderPayment(order, paymentMethod) {
    return chargeCustomer(order.total, paymentMethod)
}

isEligibleForDiscount = (age >= 65 || membershipLevel == "GOLD")
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Unclear names require guessing
function calc(x, y) {           // calculate what?
    return x * y
}

// Generic names reveal nothing
flag = true                     // what kind of flag?
temp = getData()               // temporary what?
data = process()               // what data? what processing?
obj = new Thing()              // what kind of object?

// Abbreviated names save characters but lose meaning
usr = getCurrentUsr()          // user?
val = getVal()                 // value of what?
ret = calc()                   // return what?

// Context-free names
function handle(item) {         // handle how?
    process(item)              // process what?
}
```
