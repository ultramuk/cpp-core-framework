# Principle: 규칙을 정의하라

---

## 1. 핵심 정의

> 팀 상황에 맞는 명확한 개발 규칙을 수립하라.

## 2. 근거 (Why?)

명확한 규칙이 없으면 개발자마다 다른 방식을 사용하여 일관성이 떨어지고 효율성이 저하됩니다. 정의된 규칙은 팀의 생산성과 코드 품질을 향상시킵니다.

- _팀원 간 일관성을 확보합니다_
- _의사결정 시간을 단축시킵니다_
- _코드 리뷰 효율성을 향상시킵니다_
- _온보딩 프로세스를 개선합니다_
- _품질 기준을 명확화합니다_

## 3. 구현 (How?)

### 해야 할 것

- 명명 규칙을 문서화하고 일관되게 적용하라
- 함수와 클래스 크기 제한을 설정하라
- 들여쓰기와 중첩 수준 규칙을 정의하라
- 브랜치명과 커밋 메시지 형식을 표준화하라
- 코드 리뷰 절차를 명확히 정의하라

### 하지 말아야 할 것

- 구두로만 전달되는 모호한 규칙을 만들지 마라
- 너무 복잡하거나 지키기 어려운 규칙을 설정하지 마라
- 예외 상황에 대한 가이드라인 없이 경직된 규칙만 만들지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Clear naming conventions documented and followed
// Variables: camelCase
userAccountBalance = 1000
isOrderComplete = false

// Constants: UPPER_SNAKE_CASE
MAX_RETRY_COUNT = 3
DEFAULT_TIMEOUT_SECONDS = 30

// Classes: PascalCase
class OrderProcessor {
    processOrder(order) { ... }
}

// Structural rules enforced
function calculateTotal(items) {    // max 20 lines per function
    // max 3 levels of indentation
    if (items.length > 0) {
        for (item in items) {
            if (item.isValid()) {
                total += item.price  // clear and simple
            }
        }
    }
    return total
}

// Process rules defined in documentation
// - Branch naming: feature/ticket-123-description
// - Commit format: "type: description"
// - Code review: minimum 2 approvals
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// No consistent rules - chaos results
userBalance = 1000        // camelCase
user_age = 25            // snake_case
UserName = "john"        // PascalCase - inconsistent!

// "Just figure it out" approach
function doStuff(x, y, z, a, b, c, d, e, f) {  // too many parameters
    if (x) {                                   // no naming standards
        if (y) {
            if (z) {
                if (a) {
                    if (b) {               // too deep nesting
                        // buried logic
                    }
                }
            }
        }
    }
}

// Verbal-only rules that get forgotten
// "Try to keep functions small" - how small?
// "Use good variable names" - what's good?
// "Don't repeat yourself" - when is repetition okay?
```
