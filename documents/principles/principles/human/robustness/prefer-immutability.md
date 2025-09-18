# Principle: 불변성을 선호하라

---

## 1. 핵심 정의

> 가능한 한 변경 불가능한(immutable) 데이터와 구조를 사용하여 상태 변경을 최소화하라.

## 2. 근거 (Why?)

불변성을 통해 프로그램의 안정성과 예측 가능성을 향상시킬 수 있습니다. 상태 변경을 최소화함으로써 복잡한 버그를 방지하고 동시성 환경에서의 안전성을 확보할 수 있습니다.

- _예측 가능한 동작으로 인한 디버깅 시간 단축_
- _동시성 환경에서의 race condition 방지_
- _부작용 없는 함수로 인한 테스트 용이성 향상_
- _함수형 프로그래밍 패러다임 적용 가능_
- _데이터 일관성 보장_

## 3. 구현 (How?)

불변성을 적용하기 위해서는 데이터 구조와 연산 방식을 변경해야 합니다.

### 해야 할 것

- 불변 데이터 구조 설계
- 새로운 인스턴스를 반환하는 연산 구현
- 복사본을 생성하여 수정하는 패턴 사용
- 상수(const) 키워드 적극 활용
- 불변 컬렉션 라이브러리 사용

### 하지 말아야 할 것

- 직접적인 상태 변경
- 전역 변수의 무분별한 수정
- 참조를 통한 외부 상태 변경
- 멀티스레드 환경에서 공유 가변 상태 사용
- 부작용이 있는 함수 설계

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Immutable data structures
immutable class Point:
    x: Number
    y: Number

    // Return new instance instead of modifying
    function move(dx, dy) -> Point:
        return new Point(x + dx, y + dy)

// Immutable operations
function processOrder(order):
    // Don't modify original
    updatedOrder = order.copy()
    updatedOrder.status = "processed"
    updatedOrder.processedAt = now()

    // Original order unchanged
    return updatedOrder

// Immutable collections
function addItem(list, item):
    // Create new list with item
    return [...list, item]
    // Original list unchanged
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Mutable state - problematic
class UserAccount:
    balance: Number  // Mutable field

    function withdraw(amount):
        // Direct mutation - race condition risk
        balance = balance - amount

    function deposit(amount):
        // Another thread could interfere
        balance = balance + amount

// Global mutable state
global settings = {}

function updateSettings(key, value):
    // Modifying global state
    settings[key] = value
    // Who else is reading/writing?
```
