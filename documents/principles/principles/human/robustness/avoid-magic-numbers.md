# Principle: 매직넘버를 사용하지 마라

---

## 1. 핵심 정의

> 코드에 직접 작성된 숫자나 문자열 대신 의미 있는 이름의 상수를 사용하라.

## 2. 근거 (Why?)

매직넘버는 코드의 가독성을 해치고 유지보수를 어렵게 만드는 주요 원인 중 하나입니다. 숫자나 문자열에 명확한 이름을 부여함으로써 코드의 의도를 명확히 하고 변경사항을 일관성 있게 적용할 수 있습니다.

- _코드의 의미와 의도 파악 용이_
- _값 변경 시 일괄 수정으로 일관성 유지_
- _오타나 잘못된 값 사용으로 인한 오류 감소_
- _코드 리뷰 시 비즈니스 로직 이해 향상_
- _장기적인 유지보수성 및 확장성 확보_

## 3. 구현 (How?)

매직넘버를 제거하기 위해서는 모든 의미 있는 숫자와 문자열을 명명된 상수로 추출해야 합니다.

### 해야 할 것

- 비즈니스 의미가 있는 모든 숫자를 명명된 상수로 추출
- 반복되는 문자열 리터럴을 상수로 정의
- 상수 이름에 단위와 의미를 명확히 표현
- 관련 상수들을 그룹화하여 관리
- 설정값들을 별도 설정 객체나 파일로 분리

### 하지 말아야 할 것

- 의미 없는 숫자를 그대로 코드에 하드코딩
- 같은 값을 여러 곳에서 중복으로 정의
- 모호하거나 축약된 상수명 사용
- 계산 결과 숫자를 매직넘버로 사용
- 반복되는 문자열을 그대로 사용

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
명명된 상수:
const MAX_RETRY_COUNT = 3
const DEFAULT_TIMEOUT_MS = 5000
const TAX_RATE = 0.1
const HTTP_OK = 200

if (retries < MAX_RETRY_COUNT) {
    retry()
}

const totalPrice = price * (1 + TAX_RATE)

설정 객체:
const CONFIG = {
    maxUploadSize: 10 * 1024 * 1024, // 10MB
    sessionTimeout: 30 * 60 * 1000,   // 30분
    pageSize: 20
}
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Mysterious numbers
if (attempts < 3) {     // What does 3 mean?
    tryAgain()
}

if (response === 404) { // Why 404?
    showError()
}

setTimeout(save, 5000)  // 5000 what?

if (fileSize > 1048576) { // What's this number?
    reject('File too large')
}

// Hard-coded strings
if (userRole === 'admin') {  // Repeated everywhere
    allowAccess()
}

if (status === 'active') {   // String literals
    processUser()
}
```
