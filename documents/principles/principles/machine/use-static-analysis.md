# Principle: 정적 검증을 활용하라

---

## 1. 핵심 정의

> 실행 전에 발견할 수 있는 문제는 정적 분석 도구로 차단한다.

## 2. 근거 (Why?)

정적 분석은 런타임 오류보다 훨씬 저렴한 비용으로 문제를 발견하고 예방할 수 있는 강력한 도구이다.

- *런타임 전 오류 발견*
- *잠재적 버그 사전 방지*
- *코드 품질 자동 검증*
- *보안 취약점 조기 발견*
- *일관된 코드 품질 유지*

## 3. 구현 (How?)

### 해야 할 것

- 타입 체커 활용하기 (TypeScript, Flow 등)
- 린터 도구 설정하기 (ESLint, Pylint 등)
- 정적 보안 분석 도구 사용하기
- 코드 복잡도 측정 도구 적용하기
- CI/CD에서 정적 분석 강제하기

### 하지 말아야 할 것

- 정적 분석 경고를 무시하기
- @ts-ignore나 eslint-disable로 우회하기
- any 타입으로 타입 체킹 회피하기
- 정적 분석 없이 코드 배포하기
- "빠르게 하기 위해" 정적 분석 건너뛰기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Static analysis catches issues early
function processUser(user: User): string {
    // TypeScript ensures user is not null
    return user.name.toUpperCase()
}

// ESLint configuration
rules {
    "no-unused-vars": "error"
    "no-unreachable": "error"
    "complexity": ["error", 10]
}

// Caught at compile time, not runtime

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Runtime errors waiting to happen
function processUser(user) {
    // No type checking
    return user.name.toUpperCase()  // Crashes if user is null
}

// Ignoring warnings
// @ts-ignore
// eslint-disable-next-line
const data: any = fetchData()  // Bypassing all checks
