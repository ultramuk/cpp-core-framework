# Principle: 생성자를 단순하게 유지하라

---

## 1. 핵심 정의

> 생성자는 객체 초기화만 담당하며, 복잡한 로직이나 부작용을 배제해야 한다.

## 2. 근거 (Why?)

생성자를 단순하게 유지함으로써 객체 생성을 예측 가능하고 안정적으로 만들 수 있습니다. 복잡한 로직이 생성자에 포함되면 객체 생성 시점에서 예상치 못한 실패가 발생할 수 있으며, 이는 디버깅과 테스트를 어렵게 만듭니다.

- _예측 가능한 객체 생성을 보장합니다._
- _테스트 작성과 실행을 용이하게 만듭니다._
- _디버깅 과정을 단순화합니다._
- _의존성 주입 패턴을 가능하게 합니다._
- _실패 처리를 명확하게 분리할 수 있습니다._

## 3. 구현 (How?)

생성자에서는 기본적인 멤버 변수 초기화와 의존성 저장만 수행하고, 복잡한 로직은 별도의 초기화 메서드로 분리해야 합니다.

### 해야 할 것

- 멤버 변수에 매개변수 값을 직접 할당하기
- 의존성 객체들을 저장하기
- 기본값이나 기본 상태로 초기화하기
- 복잡한 설정은 별도의 초기화 메서드로 분리하기

### 하지 말아야 할 것

- 파일 I/O나 네트워크 작업 수행하지 않기
- 복잡한 계산이나 변환 로직 포함하지 않기
- 백그라운드 프로세스나 스레드 시작하지 않기
- 전역 상태를 변경하거나 부작용 발생시키지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Simple initialization only
class User {
    constructor(name, email) {
        this.name = name           // Simple assignment
        this.email = email         // Simple assignment
        this.createdAt = new Date() // Basic initialization
    }
}

// Dependency injection pattern
class OrderService {
    constructor(database, emailer) {
        this.database = database   // Store dependencies
        this.emailer = emailer     // No complex logic
    }

    // Complex setup in separate method
    async initialize() {
        await this.database.connect()
    }
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Constructor doing too much
class DataManager {
    constructor(config) {
        this.config = parseConfig(config)      // Parsing
        this.db = connectDatabase()            // I/O operation
        this.cache = initializeCache()         // Complex setup
        this.startSync()                       // Background process
        this.loadPlugins()                     // File operations
        // Constructor should not do all this!
    }
}

// Side effects in constructor
class FileLogger {
    constructor(filename) {
        this.file = openFile(filename)         // File I/O
        this.writeHeader()                     // Side effect
        globalLoggers.push(this)               // Global mutation
        // Unpredictable constructor behavior
    }
}
```
