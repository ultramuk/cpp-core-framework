# Principle: 외부 의존성을 명확히 하라

---

## 1. 핵심 정의

> 외부 라이브러리, API, 서비스에 대한 의존성을 명확히 문서화하고 격리한다.

## 2. 근거 (Why?)

외부 의존성은 시스템의 제어 밖에 있어 예측하기 어려운 변화의 원인이 될 수 있습니다. 외부 의존성을 명확히 관리하고 격리함으로써 시스템의 안정성과 유지보수성을 향상시킬 수 있습니다.

- _의존성 추적을 용이하게 합니다_
- _업그레이드 영향을 파악할 수 있습니다_
- _테스트 모킹을 가능하게 합니다_
- _대체 구현을 용이하게 합니다_
- _보안 취약점을 관리할 수 있습니다_

## 3. 구현 (How?)

외부 의존성을 인터페이스나 래퍼 클래스로 감싸서 비즈니스 로직에서 분리하고, 의존성의 사용을 한 곳에 집중시켜야 합니다.

### 해야 할 것

- 외부 라이브러리를 인터페이스로 감싸라
- 외부 API 호출을 한 곳에 집중시켜라
- 외부 의존성에 대한 문서를 작성하라
- 의존성 업데이트 전략을 수립하라

### 하지 말아야 할 것

- 외부 라이브러리를 직접 사용하지 마라
- 전역 객체에 의존하지 마라
- 외부 의존성을 여러 곳에 흘어놓지 마라
- 의존성 변경에 대한 계획 없이 사용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Wrap external dependency in abstraction
interface HttpClient:
    function get(url: String) -> Response
    function post(url: String, data: Object) -> Response

class ApiClient implements HttpClient:
    // External library isolated here
    private client: ExternalHttpLibrary

    function get(url: String) -> Response:
        // Wrap external library behavior
        response = client.request("GET", url)
        return normalizeResponse(response)

    function post(url: String, data: Object) -> Response:
        response = client.request("POST", url, data)
        return normalizeResponse(response)

// Business logic depends on interface, not library
class UserService:
    httpClient: HttpClient  // Interface, not concrete library

    function getUser(id: String):
        return httpClient.get("/users/" + id)
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Direct usage of external library everywhere
class OrderController:
    function createOrder(data):
        // Direct external library call
        axios.post("https://api.external.com/orders", data)

class UserController:
    function getUser(id):
        // Same external library scattered
        axios.get("https://api.external.com/users/" + id)

// Hidden global dependency
function saveData(data):
    // Implicit dependency on global object
    window.localStorage.setItem("data", data)

function loadData():
    // Another hidden dependency
    return window.localStorage.getItem("data")
```
