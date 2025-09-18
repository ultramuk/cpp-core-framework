# Principle: 코드를 더 나은 상태로 남겨라

---

## 1. 핵심 정의

> 코드를 수정할 때마다 이전보다 조금이라도 더 나은 상태로 만든다.

## 2. 근거 (Why?)

보이스카웃 규칙(Boy Scout Rule)으로도 알려진 이 원칙은 작은 개선이 누적되어 큰 변화를 만든다는 철학에 기반합니다. 매번 코드를 만질 때마다 조금씩 개선하면 시간이 지날수록 코드베이스의 전반적인 품질이 향상됩니다.

- _점진적 품질 향상을 가능하게 합니다_
- _기술 부채를 감소시킵니다_
- _팀 문화를 개선합니다_
- _코드 소유권 의식을 제고합니다_
- _지속 가능한 개발을 지원합니다_

## 3. 구현 (How?)

코드를 수정하는 모든 기회를 개선의 기회로 활용하여, 주변 코드도 함께 정리하고 개선해야 합니다.

### 해야 할 것

- 변수명을 더 명확하게 개선하라
- 주석 처리된 죽은 코드를 제거하라
- 매직 넘버를 상수로 추출하라
- 누락된 검증 로직을 추가하라
- 중복 코드를 함수로 추출하라

### 하지 말아야 할 것

- 기능 추가만 하고 주변 정리를 무시하지 마라
- 복사-붙여넣기로 중복을 늘리지 마라
- 임시 해결책을 그대로 방치하지 마라
- "내 코드가 아니니까"라는 마음가짐을 갖지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Small improvements while working
function updateUser(userId, data):
    // Fixed: was getUserById_old
    user = getUserById(userId)  // Better naming

    // Added: validation that was missing
    if not isValidUserData(data):
        return error("Invalid user data")

    // Refactored: extracted magic number
    MAX_NAME_LENGTH = 100  // Was hardcoded as 100
    if data.name.length > MAX_NAME_LENGTH:
        return error("Name too long")

    // Cleaned: removed commented old code
    user.update(data)

    // Added: proper error handling
    return success(user)

// Boy Scout Rule checklist:
// ✓ Renamed confusing variables
// ✓ Added missing validation
// ✓ Extracted magic numbers
// ✓ Removed dead code
// ✓ Added error handling
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Making code worse
function processOrder(order):
    // Just copy-pasting because deadline
    // Same code as in processInvoice()...

    // Quick hack - will fix later (never happens)
    global.tempOrderData = order

    // Commenting out instead of removing
    // validateOrder(order)
    // checkInventory(order)

    // Making it more complex
    if order.type == "A" or (order.type == "B" and order.urgent):
        if order.customer.vip or order.amount > 1000:
            // Nested complexity keeps growing...

// Ignoring improvements:
// "Not my code, not my problem"
// "Just fix the bug, don't refactor"
// "Someone else will clean it up"
```
