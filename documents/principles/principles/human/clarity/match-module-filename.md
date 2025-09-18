# Principle: 모듈명과 파일명을 일치시켜라

---

## 1. 핵심 정의

> 파일명과 파일 내 주요 모듈, 클래스, 함수명을 일치시켜라.

## 2. 근거 (Why?)

파일명과 내용이 일치하지 않으면 개발자가 원하는 모듈을 찾기 위해 여러 파일을 열어봐야 하며, 이는 개발 효율성을 크게 저하시킵니다. 일치하는 명명은 프로젝트 구조를 직관적으로 만들어줍니다.

- _파일 검색 시간을 단축시킵니다_
- _모듈 위치 예측을 가능하게 합니다_
- _프로젝트 구조 파악을 용이하게 합니다_
- _임포트 경로를 직관적으로 만듭니다_
- _중복 코드 작성을 방지합니다_

## 3. 구현 (How?)

### 해야 할 것

- 파일명을 주요 클래스나 함수명과 일치시켜라
- 디렉토리 구조를 비즈니스 도메인에 맞춰 구성하라
- 한 파일에는 하나의 주요 컴포넌트만 포함하라
- 명확하고 설명적인 파일명을 사용하라

### 하지 말아야 할 것

- 모호한 이름(utils, helpers, misc)을 파일명으로 사용하지 마라
- 한 파일에 여러 개의 주요 컴포넌트를 포함하지 마라
- 임시 파일명을 그대로 유지하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// File structure matches content
UserService.js → class UserService
user-validator.js → function validateUser()
config.json → configuration settings

// Clear directory structure
models/
  User.js → User model
  Product.js → Product model

services/
  EmailService.js → EmailService class
  PaymentService.js → PaymentService class

// Specific functionality per file
EmailValidator.js → EmailValidator class
PasswordChecker.js → PasswordChecker class
DatabaseConnection.js → DatabaseConnection class
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// File names don't match contents
utils.js → class DatabaseManager
helpers.js → authentication functions
index.js → configuration constants
misc.js → UserService + ProductService + utilities

// Vague and unhelpful file names
functions.js
utilities.py
stuff.go
temp.java
new-file.cpp

// Multiple unrelated components in one file
common.js → DatabaseManager + EmailValidator + Logger + Utils
```
