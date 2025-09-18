# Principle: 글로벌 표준을 따르라

---

## 1. 핵심 정의

> 검증된 업계 표준과 가이드라인을 따른다.

## 2. 근거 (Why?)

개인이나 팀의 주관적 선호보다는 검증된 객관적 기준을 사용해야 효율성과 품질을 보장할 수 있다.

- *검증된 모범 사례 활용*
- *새로운 팀원의 빠른 적응*
- *커뮤니티 지원과 도구 활용 가능*
- *개인 취향이 아닌 객관적 기준 확보*
- *바퀴를 재발명하는 시간 낭비 방지*

## 3. 구현 (How?)

### 해야 할 것

- 언어별 공식 스타일 가이드 채택하기
- 업계 표준 라이브러리와 프레임워크 사용하기
- 표준 API 설계 원칙 따르기 (REST, GraphQL 등)
- 표준 날짜/시간 형식 사용하기 (ISO 8601)
- 검증된 아키텍처 패턴 적용하기

### 하지 말아야 할 것

- 팀만의 독특한 컨벤션 만들기
- 표준과 다른 개인적 선호도 반영하기
- 검증되지 않은 새로운 방식 시도하기
- 표준 도구 대신 커스텀 도구 개발하기
- 표준을 임의로 변경하거나 무시하기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Following established standards
project_config {
    language: "JavaScript"
    style_guide: "Airbnb"
    linter: "ESLint with Airbnb config"
    api_design: "REST principles"
}

// Standard date format (ISO 8601)
function formatDate(date) {
    return date.toISOString()  // "2024-01-15T14:30:00Z"
}

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Custom conventions
team_rules {
    // Our special indentation: 3 spaces
    indent_size: 3
    // Our unique naming: snake_case for JS
    naming_convention: "snake_case"
}

// Non-standard date format
function format_date(date) {
    return date.month + "/" + date.day + "/" + date.year
}
