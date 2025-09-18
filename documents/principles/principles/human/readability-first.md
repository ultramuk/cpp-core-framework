# Principle: 가독성을 최우선으로 하라

---

## 1. 핵심 정의

> 모든 코드 작성 결정에서 가독성이 최우선이다.

## 2. 근거 (Why?)

가독성을 최우선으로 해야 하는 이유는 코드의 본질적 특성에서 비롯된다.

- *코드는 작성보다 읽는 횟수가 압도적으로 많음*
- *이해하기 쉬운 코드가 수정하기도 쉬움*
- *버그 발견과 디버깅 시간 단축*
- *팀 전체의 생산성 향상*
- *유지보수 비용 절감*

## 3. 구현 (How?)

### 해야 할 것

- 명확하고 의도가 드러나는 변수명과 함수명 사용
- 간단하고 직관적인 로직 구조 유지
- 코드의 흐름을 쉽게 따라갈 수 있도록 작성
- 복잡한 로직은 단계별로 분해하여 표현

### 하지 말아야 할 것

- 영리함을 위해 가독성을 희생하는 코드 작성
- 압축된 형태의 복잡한 표현식 사용
- 의미 없는 짧은 변수명 사용
- 중첩된 삼항 연산자나 복잡한 조건문 사용

## 4. 코드 예시

**Good: 가독성을 우선한 코드**

```plaintext
// Good: Readability over cleverness
function calculateDiscountedPrice(originalPrice, discountPercentage) {
    const discountAmount = originalPrice * (discountPercentage / 100)
    const finalPrice = originalPrice - discountAmount
    return finalPrice
}

// Clear intent, easy to understand
if (user.isActive && user.hasValidSubscription) {
    grantAccess(user)
}
```

**Bad: 영리하지만 읽기 어려운 코드**

```plaintext
// Bad: Clever but unreadable
const p = (o, d) => o * (1 - d / 100)

// Compressed logic sacrificing clarity
return u.a && u.s ? g(u) : u.t ? r(u) : null

// Nested ternary operators for "efficiency"
const x = a ? b ? c : d : e ? f : g
```
