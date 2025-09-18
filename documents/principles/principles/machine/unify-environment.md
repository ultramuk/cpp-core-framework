# Principle: 환경을 통일하라

---

## 1. 핵심 정의

> 팀 전체가 동일한 개발 환경을 사용한다.

## 2. 근거 (Why?)

환경의 일관성은 예측 가능한 소프트웨어 개발의 기초이며, 팀 생산성 향상의 핵심 요소이다.

- *환경 차이로 인한 예측 불가능한 오류 방지*
- *"내 컴퓨터에서는 되는데" 문제 해결*
- *디버깅과 문제 해결 시간 단축*
- *팀원 간 일관된 개발 경험 보장*

## 3. 구현 (How?)

### 해야 할 것

- 정확한 버전 명시 (Node.js, Python, 데이터베이스 등)
- Docker나 가상환경으로 환경 컨테이너화하기
- 의존성 버전을 lock 파일로 고정하기
- 개발-스테이징-프로덕션 환경 일치시키기
- 환경 설정 문서화하고 자동화하기

### 하지 말아야 할 것

- 개발자별로 다른 환경 버전 사용하기
- 환경 설정을 구두로만 전달하기
- 프로덕션과 다른 개발 환경 사용하기
- 의존성 버전을 latest로 설정하기
- 환경 차이를 "나중에 해결할 문제"로 미루기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

// Good: Unified environment
environment_config {
    node_version: "18.16.0"
    npm_version: "9.5.1"
    database: "PostgreSQL 15.2"
    os: "Ubuntu 22.04 LTS"
}

// Docker configuration
FROM node:18.16.0-alpine
WORKDIR /app
COPY package-lock.json .
RUN npm ci --only=production

### 나쁜 예: 원칙을 위반하는 코드

// Bad: Inconsistent environments
// Developer A: Node 16.x on Windows
// Developer B: Node 18.x on Mac
// Production: Node 14.x on Linux

// No version specification
npm install some-package  // Gets different versions

// "It works on my machine"
