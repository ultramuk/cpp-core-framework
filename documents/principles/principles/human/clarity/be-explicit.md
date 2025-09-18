# Principle: 명시적으로 표현하라

---

## 1. 핵심 정의

> 숨겨진 동작보다 명확하고 직접적인 표현을 사용하라.

## 2. 근거 (Why?)

암시적 동작은 개발자에게 추측을 강요하고 잠재적 오류를 유발합니다. 명시적 표현은 코드의 의도를 분명히 하여 안전하고 예측 가능한 시스템을 만듭니다.

- _추측과 가정으로 인한 오류를 방지합니다_
- _코드 동작의 예측 가능성을 향상시킵니다_
- _디버깅 시 명확한 추적을 가능하게 합니다_
- _새로운 팀원의 빠른 이해를 돕습니다_
- _의도하지 않은 부작용을 방지합니다_

## 3. 구현 (How?)

### 해야 할 것

- 함수 반환값과 매개변수 타입을 명시하라
- 조건문에서 비교 연산자를 명확히 사용하라
- 기본값을 명시적으로 설정하라
- 함수명으로 부작용을 표현하라

### 하지 말아야 할 것

- 암시적 타입 변환에 의존하지 마라
- 불명확한 반환값을 그대로 두지 마라
- 숨겨진 전역 상태 변경을 만들지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// 명시적 반환값 검사
boolean isValidTotal = calculateTotal() > 0
return isValidTotal

// 명시적 타입과 기본값
function processOrder(count: integer = 0, priority: string = "normal")

// 명시적 조건 검사
if (user !== null AND user.isActive == true AND user.hasPermission())

// 명시적 범위와 증감
for (index = 0; index < items.length; index = index + 1)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// 암시적 동작으로 인한 불명확성
return calculateTotal() // 반환값의 의미가 불명확

// 타입 추론에만 의존
result = getData() // 반환 타입을 알 수 없음

// 암시적 형변환 의존
if (user) // null, undefined, false 중 무엇인지 불명확

// 숨겨진 부작용
updateUser() // 무엇이 어떻게 변경되는지 알 수 없음
```
