# Principle: 기계가 할 수 있는 일은 기계에게 맡겨라

---

## 1. 핵심 정의

> 반복적이고 자동화 가능한 작업은 기계가 처리한다.

## 2. 근거 (Why?)

인간의 창의적 역량을 최대한 활용하기 위해 기계적 작업은 도구에게 위임해야 한다.

- *사람은 창의적 문제 해결에 집중해야 함*
- *기계적 작업에 인간의 시간과 에너지 낭비는 비효율적*
- *기계는 실수하지 않음*
- *기계는 지치지 않음*
- *기계는 일관성을 유지함*

## 3. 구현 (How?)

### 해야 할 것

- 반복 작업을 자동화 도구로 처리하기
- 빌드, 테스트, 배포 파이프라인 구축하기
- 코드 생성 도구 활용하기
- 의존성 관리 자동화하기
- 보일러플레이트 코드 템플릿화하기

### 하지 말아야 할 것

- 자동화 가능한 작업을 수동으로 하기
- 반복적인 코드를 복사-붙여넣기로 작성하기
- 수동 배포나 환경 설정하기
- 기계가 잘하는 일에 인간 시간 투입하기
- 자동화 도구 도입을 미루기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Machine handles repetitive tasks
automation_config {
    format_on_save: true
    run_tests_on_commit: true
    auto_deploy_on_merge: true
    dependency_updates: automated
}

// Human focuses on creative work
function calculateOptimalRoute(destinations) {
    // Business logic and algorithm design
    // Creative problem solving
}

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Human doing mechanical work
function createUser() {
    // Manually copying boilerplate code
    user.id = generateId()
    user.createdAt = new Date()
    user.updatedAt = new Date()
    user.version = 1
    // ... repetitive pattern for every entity
}

// Manual deployment: ssh server && git pull && restart
