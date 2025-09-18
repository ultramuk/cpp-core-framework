# Principle: 규칙을 준수하라

---

## 1. 핵심 정의

> 정한 규칙은 예외 없이 모두가 지킨다.

## 2. 근거 (Why?)

규칙의 일관된 적용이 코드베이스의 예측 가능성과 품질을 보장하는 핵심이다.

- *일관성이 가독성의 기초*
- *개인 취향으로 인한 불필요한 논쟁 방지*
- *코드 리뷰 시 본질에 집중 가능*
- *팀 전체의 예측 가능성 향상*
- *자동화 도구의 효과적 활용*

## 3. 구현 (How?)

### 해야 할 것

- 팀 규칙을 문서화하고 공유하기
- 자동화 도구로 규칙 준수 강제하기
- 코드 리뷰에서 규칙 위반 지적하기
- 새로운 팀원에게 규칙 교육하기
- 규칙 변경 시 전체 코드에 일관되게 적용하기

### 하지 말아야 할 것

- "이번만" 예외를 만들기
- 개인 취향으로 규칙 무시하기
- 암묵적인 규칙에만 의존하기
- 규칙 없이 "상식적으로" 판단하기
- 기존 규칙을 임의로 변경하기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Consistent rule enforcement
team_rules {
    naming: "camelCase for variables"
    max_line_length: 80
    test_coverage: "minimum 80%"
}

// Everyone follows the same pattern
function calculateTotal(items) {
    const subtotal = items.reduce(sum)
    const tax = calculateTax(subtotal)
    return subtotal + tax
}

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Inconsistent rule application
function calc_total(items) {  // Breaking naming convention
    // "Just this once, I'll use snake_case"
    const sub_total = items.reduce(sum)
    const Tax = calculateTax(sub_total)  // Inconsistent casing
    return sub_total + Tax
}

// Undocumented "unspoken rule" about error handling
