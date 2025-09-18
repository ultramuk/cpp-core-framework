# Principle: 가장 좁은 범위에서 변수를 선언하라

---

## 1. 핵심 정의

> 변수는 사용되는 곳에 최대한 가깝게, 가장 좁은 범위에서 선언해야 한다.

## 2. 근거 (Why?)

변수의 범위를 최소화함으로써 코드의 복잡성을 줄이고 메모리 사용을 최적화할 수 있습니다. 또한 변수의 생명주기를 명확하게 하여 의도치 않은 수정이나 부작용을 방지할 수 있습니다.

- _변수 추적을 용이하게 만듭니다._
- _메모리 효율성을 향상시킵니다._
- _부작용을 최소화합니다._
- _코드 이해도를 향상시킵니다._
- _리팩토링 안전성을 제공합니다._

## 3. 구현 (How?)

변수는 실제로 필요한 시점에, 사용되는 블록이나 함수 내에서 선언하고, 즉시 초기화하는 것이 좋습니다.

### 해야 할 것

- 변수를 사용하는 지점에 가깝게 선언하기
- 블록 스코프를 활용하여 범위 제한하기
- 변수 선언과 동시에 초기화하기
- 루프 변수는 루프 내에서 선언하기

### 하지 말아야 할 것

- 함수 시작 부분에 모든 변수 일괄 선언하지 않기
- 필요하지 않은 곳에서 변수 선언하지 않기
- 긴 거리를 두고 변수 선언과 사용 분리하지 않기
- 불필요하게 넓은 범위에서 변수 유지하지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Variables declared close to usage
function processOrder(order) {
    for (const item of order.items) {
        const price = item.price      // Used only in loop
        const tax = price * 0.1       // Used only in loop
        const total = price + tax     // Used only in loop
    }
}

// Block scope when needed
if (user.isActive) {
    const sessionToken = generateToken()  // Only in this block
    authenticateUser(sessionToken)
}

// Immediate initialization
const result = performCalculation()  // Declare when ready
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Variables declared too early
function processData() {
    let i, j, temp, result, flag, counter  // All at top
    // 100 lines of other code...

    for (i = 0; i < items.length; i++) {  // Finally used here
        temp = items[i]
        // ...
    }
}

// Unnecessary wide scope
let globalCounter = 0  // Function scope would suffice
function updateCount() {
    globalCounter++
}

// Premature declaration
const expensiveData = loadLargeDataset()  // Loaded early
// 50 lines of unrelated code...
processData(expensiveData)  // Finally used
```
