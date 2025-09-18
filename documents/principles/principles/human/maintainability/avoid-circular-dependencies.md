# Principle: 순환 의존성을 만들지 마라

---

## 1. 핵심 정의

> 모듈 간의 의존 관계가 순환하지 않도록 설계하여 단방향 의존성을 유지한다.

## 2. 근거 (Why?)

순환 의존성은 시스템의 복잡성을 증가시키고 유지보수를 어렵게 만듭니다. 단방향 의존성을 유지함으로써 코드의 구조를 명확하게 하고 각 모듈의 역할을 분명히 정의할 수 있습니다.

- _컴파일/빌드 문제를 방지합니다_
- _테스트 독립성을 확보합니다_
- _모듈 재사용성을 향상시킵니다_
- _코드 이해도를 향상시킵니다_
- _리팩토링 용이성을 제공합니다_

## 3. 구현 (How?)

순환 의존성을 방지하기 위해 명확한 계층 구조를 설계하고, 각 모듈의 책임을 분명히 정의해야 합니다.

### 해야 할 것

- 단방향 의존성 구조를 설계하라
- 의존성 그래프를 그려서 순환을 확인하라
- 인터페이스를 통한 추상화를 사용하라
- 계층적 아키텍처를 적용하라

### 하지 말아야 할 것

- 서로 참조하는 클래스를 만들지 마라
- 의존성 방향을 임의로 변경하지 마라
- 순환 의존성을 임시방편으로 해결하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// One-way dependency: Controller -> Service -> Repository
class Controller:
    service: Service

    function handleRequest(data):
        result = service.process(data)
        return formatResponse(result)

class Service:
    repository: Repository

    function process(data):
        validData = validate(data)
        return repository.save(validData)

class Repository:
    // No reference to Service or Controller
    function save(data):
        return database.insert(data)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Circular dependency - both classes reference each other
class OrderService:
    userService: UserService

    function createOrder(userId):
        user = userService.getUser(userId)
        // ...

class UserService:
    orderService: OrderService  // Circular!

    function getUser(id):
        orders = orderService.getUserOrders(id)
        // ...
```
