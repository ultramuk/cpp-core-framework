# Principle: 가능한 정적 할당을 하라

---

## 1. 핵심 정의

> 동적 메모리 할당보다 정적 할당을 선호하여 예측 가능성과 안정성을 확보하라.

## 2. 근거 (Why?)

정적 할당은 메모리 관리의 복잡성을 줄이고 시스템의 예측 가능성을 높입니다. 특히 임베디드 시스템이나 실시간 시스템에서는 정적 할당이 안정성과 성능 보장의 핵심입니다.

- _메모리 누수 위험성 원천 차단_
- _런타임 할당 실패 위험 제거_
- _일정하고 예측 가능한 성능 확보_
- _메모리 단편화 문제 방지_
- _실시간 시스템에서의 안정성 보장_

## 3. 구현 (How?)

정적 할당을 선호하기 위해서는 시스템 설계 단계부터 메모리 사용량을 예측하고 미리 할당해야 합니다.

### 해야 할 것

- 시스템 초기화 시 필요한 메모리 미리 할당
- 고정 크기 배열 및 버퍼 사용
- 객체 풀 패턴을 통한 재사용 구조 구축
- 스택 기반 지역 변수 적극 활용
- 컴파일 타임 상수를 이용한 크기 결정

### 하지 말아야 할 것

- 런타임 중 동적 메모리 할당 남발
- 크기를 예측할 수 없는 동적 자료구조 사용
- 반복문 내에서의 메모리 할당/해제
- 에러 처리 경로에서 메모리 누수 발생
- 가비지 컬렉션에 과도하게 의존

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Static allocation - predictable
const MAX_CONNECTIONS = 100
const BUFFER_SIZE = 4096

class Server:
    // Fixed-size arrays allocated once
    connections: Array[MAX_CONNECTIONS]
    buffers: Array[BUFFER_SIZE]

    function initialize():
        // Allocate everything upfront
        for i in 0 to MAX_CONNECTIONS:
            connections[i] = createConnection()

        // No allocation failures during operation
        return true

    function handleRequest(data):
        // Use pre-allocated resources
        buffer = getNextBuffer()
        connection = getAvailableConnection()

        // Process without allocation
        result = process(data, buffer)
        send(connection, result)

        // Return resources to pool
        releaseBuffer(buffer)
        releaseConnection(connection)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Dynamic allocation - unpredictable
function processMessage(size):
    // Runtime allocation - can fail
    buffer = allocate(size)
    if buffer is null:
        return error("Out of memory")

    // Process data
    if hasError():
        return  // Memory leak!

    free(buffer)  // May not reach here

// Allocation in tight loop
function gameLoop():
    while running:
        // Allocating every frame
        particles = new Array()

        for i in 0 to particleCount:
            // Creating new objects constantly
            particles.add(new Particle())

        updateParticles(particles)
        // Garbage collection pressure
```
