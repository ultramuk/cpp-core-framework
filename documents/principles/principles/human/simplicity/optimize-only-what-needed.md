# Principle: 필요한 것만 최적화하라

---

## 1. 핵심 정의

> 실제 성능 문제가 확인된 부분만 최적화하고, 추측 기반 조기 최적화를 금지해야 한다.

## 2. 근거 (Why?)

조기 최적화는 종종 코드의 가독성과 유지보수성을 해치면서도 실제로는 성능 향상에 기여하지 못하는 경우가 많습니다. 프로파일링을 통해 실제 병목 지점을 찾아 집중적으로 최적화하는 것이 더 효과적입니다.

- _가독성을 유지합니다._
- _개발 시간 효율성을 보장합니다._
- _유지보수성을 보존합니다._
- _실제 병목을 해결합니다._
- _복잡도를 최소화합니다._

## 3. 구현 (How?)

먼저 깔끔하고 읽기 쉬운 코드를 작성한 후, 프로파일링을 통해 실제 성능 문제를 식별하고, 그 부분만 선택적으로 최적화해야 합니다.

### 해야 할 것

- 먼저 명확하고 읽기 쉬운 코드 작성하기
- 프로파일링을 통해 실제 병목 지점 찾기
- 측정 가능한 성능 문제만 최적화하기
- 최적화 후 가독성 최대한 유지하기

### 하지 말아야 할 것

- 성능 측정 없이 추측으로 최적화하지 않기
- 가독성을 심각하게 해치는 최적화 하지 않기
- 마이크로 최적화에 시간 낭비하지 않기
- 전체 시스템의 1%도 안 되는 부분 최적화하지 않기

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Initial: Clear, readable code
function processData(items):
    result = []
    for each item in items:
        if item.isValid():
            result.add(transform(item))
    return result

// After profiling shows this is a bottleneck
// Optimize only this critical path
function processDataOptimized(items):
    // Pre-allocate for performance
    result = allocateArray(items.length)
    index = 0

    // Process in batches for cache efficiency
    for each batch in getBatches(items, 100):
        for each item in batch:
            if item.isValid():
                result[index] = transform(item)
                index++

    return result.slice(0, index)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Premature optimization without measurement
class Point:
    // Manually inlining everything "for speed"
    x: number
    y: number

    // Unrolled loop "for performance"
    function distance(other):
        dx0 = this.x - other.x
        dy0 = this.y - other.y
        return sqrt(dx0*dx0 + dy0*dy0)

// Over-optimized simple logic
function findItem(list, target):
    // Complex binary search for 10 items
    // Hash map for tiny dataset
    // Caching for rarely called function

    // Instead of simple:
    // for item in list:
    //     if item.id == target:
    //         return item

// Sacrificing readability
// One-liner that's impossible to understand
result = [x for x in (y[2] if len(y)>2 and y[1] else z) if x and (lambda a:a>0)(x)]
```
