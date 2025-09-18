# Principle: 인터페이스를 먼저 설계하라

---

## 1. 핵심 정의

> 구현보다 인터페이스(API, 계약)를 먼저 정의하여 명확한 경계와 책임을 설정하라.

## 2. 근거 (Why?)

인터페이스 우선 설계는 시스템의 구조를 명확히 하고 각 구성요소 간의 계약을 사전에 정의함으로써 개발 과정의 혼란을 줄이고 품질을 향상시킵니다. 이는 특히 팀 개발과 장기 유지보수에서 큰 이점을 제공합니다.

- _구성요소 간 명확한 계약 정의로 오해 방지_
- _독립적인 개발 및 테스트로 병렬 작업 가능_
- _인터페이스 기반 테스트 작성으로 검증 용이_
- _구현 변경 시 클라이언트 코드 영향 최소화_
- _의존성 역전을 통한 유연한 아키텍처 구성_

## 3. 구현 (How?)

인터페이스 우선 설계를 위해서는 구현 전에 모든 계약과 책임을 명확히 정의해야 합니다.

### 해야 할 것

- 구현 전 인터페이스 계약 명확히 정의
- 입력/출력 매개변수와 반환값 타입 명시
- 예외 상황과 에러 처리 방법 문서화
- 인터페이스 기반 목(mock) 테스트 작성
- 인터페이스를 통한 의존성 주입 패턴 사용

### 하지 말아야 할 것

- 구체적 구현에 직접 의존하는 코드 작성
- 모호하거나 불완전한 인터페이스 정의
- 구현 변경 시마다 인터페이스 수정
- 인터페이스 없이 바로 구현체 노출
- 계약 위반 가능성이 있는 구현 허용

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Define interface contract first
interface DataStore:
    function get(key: String) -> Value
    function put(key: String, value: Value) -> Boolean
    function delete(key: String) -> Boolean
    function exists(key: String) -> Boolean

// Use interface in business logic
class OrderService:
    store: DataStore

    function constructor(store: DataStore):
        this.store = store

    function saveOrder(order: Order):
        // Work with interface, not implementation
        return store.put(order.id, order)

// Implement interface later
class FileDataStore implements DataStore:
    function get(key: String) -> Value:
        // Specific file-based implementation
        return readFromFile(key)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Implementation without interface
class DataHandler:
    // Adding methods as needed
    function saveData(data):
        // What format is data?
        // What does it return?

    function processStuff(input):
        // Vague contract
        // Parameters unclear
        // Return type unknown
```
