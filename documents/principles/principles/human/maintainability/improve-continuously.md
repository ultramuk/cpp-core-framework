# Principle: 지속적으로 개선하라

---

## 1. 핵심 정의

> 코드베이스를 지속적으로 리팩토링하고 개선하여 기술 부채를 관리한다.

## 2. 근거 (Why?)

지속적인 개선은 소프트웨어의 품질을 유지하고 개발 생산성을 보장하는 핵심 요소입니다. 기술 부채가 누적되면 개발 속도가 급격히 저하되고 버그 발생률이 증가하여 결국 시스템의 유지보수가 불가능해집니다.

- _기술 부채 축적을 방지합니다_
- _코드 품질을 유지합니다_
- _개발 속도를 유지합니다_
- _버그 발생을 감소시킵니다_
- _팀 사기를 향상시킵니다_

## 3. 구현 (How?)

정기적인 리팩토링 일정을 수립하고, 작은 개선사항들을 지속적으로 적용하여 코드의 품질을 점진적으로 향상시켜야 합니다.

### 해야 할 것

- 정기적인 리팩토링 일정을 수립하라
- 개선사항을 추적하고 측정하라
- 작은 단위로 점진적으로 개선하라
- TODO와 FIXME 주석을 적극 활용하라
- 코드 리뷰를 통해 개선점을 공유하라

### 하지 말아야 할 것

- "나중에 할 일"을 무한정 미루지 마라
- 임시방편을 영구적으로 방치하지 마라
- 개선을 위한 시간을 확보하지 않는 실수를 하지 마라
- 완벽한 해결책을 기다리며 아무것도 하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Incremental improvements
function processData(input):
    // TODO: Replace with efficient algorithm next sprint
    // FIXME: Add input validation
    // REFACTOR: Extract magic numbers to constants

    result = slowAlgorithm(input)  // Temporary solution
    return result

// Track and measure improvements
// Before: O(n²) complexity, 500ms average
// After: O(n log n) complexity, 50ms average
function optimizedSort(data):
    // Replaced bubble sort with merge sort
    // 10x performance improvement
    return mergeSort(data)

// Regular refactoring schedule
// Week 1: Address TODO items
// Week 2: Improve test coverage
// Week 3: Optimize bottlenecks
// Week 4: Clean up technical debt
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Accumulated technical debt
function legacyProcessor():
    // TODO: Fix this hack (added 2019)
    // Still using deprecated API
    // Temporary workaround became permanent

    try:
        // Multiple nested try-catch blocks
        try:
            // Hardcoded values everywhere
            timeout = 5000  // Should be configurable
            retries = 3     // Magic number

            // Copy-pasted code from 5 other places
            // Never refactored
        catch:
            // Ignore all errors
    catch:
        // More error suppression

// Avoiding improvements
// "If it works, don't touch it"
// "We'll rewrite it someday"
// "No time for refactoring"
```
