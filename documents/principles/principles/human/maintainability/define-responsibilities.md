# Principle: 모든 것에 책임과 역할을 정의하라

---

## 1. 핵심 정의

> 모든 모듈, 클래스, 함수는 명확하고 단일한 책임을 가지며, 그 경계를 명확히 한다.

## 2. 근거 (Why?)

단일 책임 원칙은 소프트웨어 설계의 핵심으로, 각 구성요소가 하나의 명확한 목적을 가질 때 시스템의 복잡성이 줄어들고 유지보수가 용이해집니다. 책임이 분산되면 변경 시 영향 범위를 예측하기 어려워지고, 테스트와 디버깅이 복잡해집니다.

- _변경 영향 범위를 제한합니다_
- _코드 위치를 예측 가능하게 만듭니다_
- _테스트 단위를 명확화합니다_
- _재사용성을 향상시킵니다_
- _유지보수 용이성을 제공합니다_

## 3. 구현 (How?)

각 구성요소를 설계할 때 "이것이 왜 변경되어야 하는가?"라는 질문을 통해 책임을 명확히 정의하고, 여러 이유로 변경될 수 있다면 분리를 고려해야 합니다.

### 해야 할 것

- 각 클래스와 함수에 단일 책임을 부여하라
- 변경 이유가 하나만 있도록 설계하라
- 책임 경계를 명확하게 정의하라
- 응집도는 높이고 결합도는 낮추라

### 하지 말아야 할 것

- 하나의 클래스에 여러 책임을 섞지 마라
- 편의를 위해 관련 없는 기능을 추가하지 마라
- 책임 없이 데이터만 담는 클래스를 만들지 마라
- 모든 기능을 하나의 거대한 클래스에 몰아넣지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Single responsibility - each class has one clear purpose
class FileReader:
    // Only responsible for reading files
    function read(path: String) -> String:
        file = openFile(path)
        content = file.readAll()
        file.close()
        return content

class DataValidator:
    // Only responsible for validation
    function validate(data: Object) -> Boolean:
        if data.name is empty:
            return false
        if data.age < 0:
            return false
        return true

class EmailSender:
    // Only responsible for sending emails
    function send(to: String, subject: String, body: String):
        message = createMessage(to, subject, body)
        smtpClient.send(message)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Mixed responsibilities - violates single responsibility
class UserManager:
    // Too many unrelated responsibilities
    function loadUserFromDatabase(id):
        // Database access

    function validateUserInput(data):
        // Validation logic

    function sendWelcomeEmail(user):
        // Email functionality

    function generateReport(users):
        // Report generation

    function updateUserInterface():
        // UI updates

    function calculateUserScore(user):
        // Business logic

    function cacheUserData(user):
        // Caching logic
```
