# Principle: 의존성을 명시적으로 선언하라

---

## 1. 핵심 정의

> 모든 의존성을 명확하게 선언하고, 암시적이거나 숨겨진 의존성을 회피한다.

## 2. 근거 (Why?)

명시적인 의존성 선언은 코드의 투명성을 높이고 시스템의 구조를 명확하게 만듭니다. 숨겨진 의존성은 테스트와 유지보수를 어렵게 만들며, 예상치 못한 부작용을 야기할 수 있습니다.

- _의존성 추적이 가능합니다_
- _테스트 용이성을 제공합니다_
- _모듈 독립성을 확보합니다_
- _순환 의존을 방지합니다_
- _코드 이해도를 향상시킵니다_

## 3. 구현 (How?)

모든 의존성을 생성자, 매개변수, 또는 명시적인 import를 통해 선언하여 코드의 의존 관계를 명확하게 드러내야 합니다.

### 해야 할 것

- 생성자 주입을 통해 의존성을 전달하라
- 함수 매개변수로 의존성을 명시하라
- 명시적인 import 구문을 사용하라
- 의존성을 인터페이스로 추상화하라

### 하지 말아야 할 것

- 전역 변수에 의존하지 마라
- 싱글톤 패턴을 남용하지 마라
- 서비스 로케이터 패턴을 사용하지 마라
- 정적 메서드에 의존하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Constructor injection
class OrderService {
    constructor(database, emailService, logger) {
        this.database = database       // All dependencies explicit
        this.emailService = emailService
        this.logger = logger
    }

    processOrder(order) {
        this.logger.info('Processing order')
        // Dependencies clearly visible
    }
}

// Explicit imports
import { validateUser } from './validators'
import { EmailService } from './email'
import { DatabaseClient } from './database'

// Parameter passing
function calculateTotal(items, taxRate, discountRate) {
    // All dependencies as parameters
    return items.reduce((sum, item) => sum + item.price, 0) * taxRate
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Hidden dependencies
class UserService {
    updateUser(user) {
        // Where do these come from?
        const config = globalConfig          // Global variable
        const db = DatabaseSingleton.get()  // Singleton
        const logger = getCurrentLogger()   // Static method
        // Dependencies not visible in signature
    }
}

// Service locator anti-pattern
class PaymentProcessor {
    process(payment) {
        // Runtime dependency lookup
        const gateway = ServiceLocator.find('PaymentGateway')
        const validator = ServiceLocator.find('Validator')
        // Hard to test, unclear dependencies
    }
}

// Global state dependency
function calculateTax(amount) {
    return amount * window.TAX_RATE  // Hidden global dependency
}
```
