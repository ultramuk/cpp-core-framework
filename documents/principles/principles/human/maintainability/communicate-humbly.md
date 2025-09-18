# Principle: 겸손하게 소통하라

---

## 1. 핵심 정의

> 코드 리뷰, 주석, 커밋 메시지에서 겸손하고 건설적인 태도를 유지한다.

## 2. 근거 (Why?)

겸손한 소통은 팀의 문화와 생산성에 직접적인 영향을 미칩니다. 건설적인 피드백과 열린 마음가짐은 더 나은 코드와 더 강한 팀을 만들며, 모든 구성원이 안전하게 학습하고 성장할 수 있는 환경을 조성합니다.

- _팀 협업을 향상시킵니다_
- _지식 공유를 활성화합니다_
- _심리적 안전감을 조성합니다_
- _학습 문화를 구축합니다_
- _건설적 피드백 문화를 조성합니다_

## 3. 구현 (How?)

모든 커뮤니케이션에서 상대방의 관점을 존중하고, 제안과 질문을 통해 건설적인 대화를 이끌어야 합니다.

### 해야 할 것

- 질문과 제안의 형태로 피드백하라
- 긍정적인 측면을 먼저 언급하라
- 구체적이고 실행 가능한 조언을 제공하라
- 코드의 의도를 명확히 설명하라

### 하지 말아야 할 것

- 단정적이고 비판적인 표현을 사용하지 마라
- 개인을 공격하는 언어를 사용하지 마라
- 이전 개발자를 비하하는 주석을 남기지 마라
- 설명 없이 "틀렸다"고만 하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Constructive code review comments
"What do you think about using a map here for O(1) lookup?"
"If I understand correctly, this validates user input?"
"Have you considered extracting this into a helper function?"
"Nice approach! We could also consider caching the result."

// Clear explanations in code
function complexAlgorithm(data):
    // Using binary search here for performance
    // Time complexity: O(log n)
    // Note: data must be sorted

    // TODO: Consider adding parallel processing
    // Open to suggestions for optimization
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Unconstructive review comments
"This is wrong"
"Why would you do it this way?"
"This code is terrible"
"You clearly don't understand the pattern"

// Dismissive code comments
function badImplementation():
    // Previous dev was an idiot
    // Fixing this garbage code
    // No idea what they were thinking
```
