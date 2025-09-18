# Principle: 암시적 타입 변환을 피하라

---

## 1. 핵심 정의

> 타입 변환은 명시적으로 수행하고, 언어의 자동 변환에 의존하지 마라.

## 2. 근거 (Why?)

암시적 타입 변환은 코드의 동작을 예측하기 어렵게 만들고 숨겨진 버그의 원인이 됩니다. 명시적 변환을 통해 개발자의 의도를 명확히 하고 타입 안정성을 확보할 수 있습니다.

- _예측 가능하고 일관된 프로그램 동작 보장_
- _타입 관련 버그의 조기 발견 및 방지_
- _코드에서 개발자의 의도와 목적 명확화_
- _강력한 타입 시스템 활용으로 안정성 향상_
- _디버깅 및 코드 추적 용이성 확보_

## 3. 구현 (How?)

암시적 변환을 피하기 위해서는 모든 타입 변환을 명시적으로 수행하고 검증해야 합니다.

### 해야 할 것

- 모든 타입 변환을 명시적 함수 호출로 수행
- 타입 변환 전 입력값 유효성 검증
- 엄격한 비교 연산자 사용 (=== vs ==)
- 타입 체크를 통한 안전한 변환
- 타입 변환 실패 시 적절한 에러 처리

### 하지 말아야 할 것

- 언어의 자동 타입 변환에 의존
- 모호한 truthy/falsy 검사 사용
- 느슨한 비교 연산자 사용
- 타입 검증 없는 변환 수행
- 변환 결과에 대한 검증 생략

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Explicit type conversion
function processUserInput(input):
    // Convert number to string explicitly
    ageText = toString(age)

    // Convert string to number with validation
    if isNumeric(input):
        value = toNumber(input)
    else:
        return error("Input must be numeric")

    // Explicit null check
    if data is not null:
        process(data)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Implicit conversion - unclear intent
function calculateTotal(price, quantity):
    // Mixing string and number without conversion
    total = price + quantity  // "10" + 5 = "105" or 15?

    // Truthy/falsy check - what about empty string?
    if userInput:
        process(userInput)

    // Unclear comparison
    if value == null:  // null or undefined?
        handleEmpty()
```
