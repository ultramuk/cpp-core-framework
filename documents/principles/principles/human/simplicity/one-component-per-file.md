# Principle: 파일당 하나의 컴포넌트만 작성하라

---

## 1. 핵심 정의

> 각 파일은 하나의 클래스, 컴포넌트, 또는 주요 기능만 포함해야 한다.

## 2. 근거 (Why?)

파일을 단일 책임으로 구성함으로써 코드베이스의 구조를 명확하게 하고 유지보수를 용이하게 만들 수 있습니다. 이는 또한 개발자가 특정 기능을 찾을 때 직관적으로 해당 파일을 찾을 수 있게 도와줍니다.

- _파일 찾기를 쉽게 만듭니다._
- _버전 관리 충돌을 감소시킵니다._
- _테스트 파일 매핑을 명확하게 합니다._
- _코드 네비게이션을 향상시킵니다._
- _의존성 관리를 단순화합니다._

## 3. 구현 (How?)

각 클래스나 주요 컴포넌트를 별도의 파일로 분리하고, 파일명은 포함된 컴포넌트의 이름과 일치시켜야 합니다.

### 해야 할 것

- 클래스마다 별도 파일 생성하기
- 파일명과 클래스명 일치시키기
- 관련 헬퍼 함수만 같은 파일에 두기
- 논리적으로 응집된 기능 단위로 분리하기

### 하지 말아야 할 것

- 여러 주요 클래스를 한 파일에 넣지 않기
- 무관한 유틸리티 함수 함께 두지 않기
- 거대한 파일에 모든 것 몰아넣지 않기
- 파일명과 내용의 불일치 만들지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// File: UserProfile.file
class UserProfile:
    name: string
    email: string

    function display():
        // Only UserProfile logic

// File: WindowManager.file
class WindowManager:
    windows: list

    function create():
        // Only WindowManager logic

// Clean file structure
project/
  components/
    UserProfile.file
    UserList.file
    UserDetail.file
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// File: graphics.file - Multiple components in one file
class Renderer:
    // Rendering logic

class Shader:
    // Shader logic

class Texture:
    // Texture logic

class Material:
    // Material logic

// File: utils.file - Mixed responsibilities
class DatabaseManager:
    // Database operations

class EmailSender:
    // Email logic

function formatDate():
    // Date formatting

function validateInput():
    // Validation logic
```
