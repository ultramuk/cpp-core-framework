# Principle: 테스트로 동적 검증하라

---

## 1. 핵심 정의

> 실제 동작은 자동화된 테스트로 검증한다.

## 2. 근거 (Why?)

수동 검증은 불완전하고 비효율적이므로, 자동화된 테스트를 통해 신뢰할 수 있는 품질 보증을 해야 한다.

- *디버깅보다 체계적인 문제 발견*
- *회귀 버그 방지*
- *코드 변경의 안전성 보장*
- *명세서 역할 수행*
- *리팩토링 시 신뢰성 확보*

## 3. 구현 (How?)

### 해야 할 것

- 단위 테스트로 함수별 동작 검증하기
- 통합 테스트로 컴포넌트 간 상호작용 확인하기
- E2E 테스트로 전체 사용자 흐름 검증하기
- CI/CD 파이프라인에 테스트 자동화하기
- 테스트 커버리지를 측정하고 관리하기

### 하지 말아야 할 것

- 수동 테스트에만 의존하기
- 테스트 작성을 "나중에 할 일"로 미루기
- 테스트 없이 코드 변경하기
- console.log로 동작 확인하는 것에 만족하기
- "한 번 테스트했으니 됐다"고 생각하기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Automated testing
test("calculateDiscount applies correct percentage") {
    // Arrange
    const price = 100
    const discount = 0.2

    // Act
    const result = calculateDiscount(price, discount)

    // Assert
    expect(result).toBe(80)
}

// Automated in CI/CD pipeline
pipeline {
    on_commit: run_all_tests()
    on_fail: block_merge()
}

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Manual verification
function calculateDiscount(price, discount) {
    result = price * (1 - discount)
    console.log(result)  // "I'll check the output manually"
    return result
}

// No tests written
// "I tested it myself, it works"
