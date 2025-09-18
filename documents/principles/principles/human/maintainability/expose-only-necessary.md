# Principle: 필요한 것만 노출하라

---

## 1. 핵심 정의

> 모듈이나 클래스의 인터페이스는 최소한으로 유지하고, 내부 구현은 숨긴다.

## 2. 근거 (Why?)

최소한의 인터페이스 노출은 정보 은닉의 핵심 원칙으로, 시스템의 복잡성을 줄이고 유지보수성을 향상시킵니다. 불필요한 세부사항을 숨김으로써 사용자는 핵심 기능에만 집중할 수 있고, 개발자는 내부 구현을 자유롭게 변경할 수 있습니다.

- _캡슐화를 강화합니다_
- _의존성을 최소화합니다_
- _변경 자유도를 확보합니다_
- _API를 단순화합니다_
- _오용을 방지합니다_

## 3. 구현 (How?)

public 인터페이스를 설계할 때는 사용자가 반드시 필요로 하는 기능만 노출하고, 나머지는 private으로 유지해야 합니다.

### 해야 할 것

- 최소한의 public 메서드만 노출하라
- 내부 구현 세부사항을 private으로 유지하라
- 인터페이스 설계를 우선적으로 고려하라
- 접근 제한자를 적극 활용하라

### 하지 말아야 할 것

- 편의를 위해 모든 것을 public으로 만들지 마라
- 내부 상태를 직접 노출하지 마라
- 구현 세부사항에 의존하는 인터페이스를 만들지 마라
- 보안에 민감한 정보를 노출하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Minimal public interface
class PaymentProcessor:
    // Only expose what clients need
    function processPayment(amount: Number, cardNumber: String) -> Boolean:
        if not validateCard(cardNumber):
            return false

        token = tokenizeCard(cardNumber)
        result = chargeCard(token, amount)
        return result.success

    // Keep implementation details private
    private function validateCard(number: String) -> Boolean:
        // Internal validation logic

    private function tokenizeCard(number: String) -> Token:
        // Security implementation

    private function chargeCard(token: Token, amount: Number) -> Result:
        // Payment gateway integration
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Over-exposure - everything is public
class DatabaseConnection:
    // All internals exposed
    connectionString: String
    password: String  // Security risk!
    connectionPool: Array
    internalCache: Map
    debugMode: Boolean
    tempBuffer: Buffer

    connect(): void
    disconnect(): void
    executeRawSQL(): void  // Dangerous!
    dropAllTables(): void  // Why is this public?
    getInternalState(): Object
    resetEverything(): void
```
