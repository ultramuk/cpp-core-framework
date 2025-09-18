# Principle: 포매팅을 자동화하라

---

## 1. 핵심 정의

> 코드 스타일과 포매팅은 도구가 자동으로 처리한다.

## 2. 근거 (Why?)

개발자는 창의적 문제 해결에 집중해야 하며, 포매팅과 같은 기계적 작업은 도구가 담당해야 한다.

- *포매팅 논쟁에 시간 낭비 방지*
- *일관된 코드 스타일 보장*
- *코드 리뷰에서 본질에 집중*
- *인간 실수 제거*
- *팀 전체의 즉각적 통일성*

## 3. 구현 (How?)

### 해야 할 것

- 자동 포매팅 도구 설정 (Prettier, Black, rustfmt 등)
- 저장 시 자동 포매팅 활성화
- Pre-commit hook에 포매팅 검증 추가
- CI에서 포매팅 규칙 준수 검증
- 팀 전체가 동일한 포매팅 설정 사용

### 하지 말아야 할 것

- 수동으로 포매팅 조정하기
- 개인별 포매팅 선호도 반영하기
- 포매팅 도구 없이 코드 작성하기
- 코드 리뷰에서 포매팅 문제 지적하기
- 포매팅 설정을 자주 변경하기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Automated formatting
configure_formatter() {
    tool: "Prettier"
    on_save: true
    pre_commit_hook: enabled
    ci_validation: required
}

// Result: Consistent code style
if (condition) {
    doSomething()  // Automatically formatted
}

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Manual formatting
function process() {
  // Different indentation styles
    if(condition){
doSomething() // Inconsistent spacing
        }
}

// Code review comment: "Please fix indentation"
