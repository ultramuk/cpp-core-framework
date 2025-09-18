# Principle: 일관된 용어를 사용하라

---

## 1. 핵심 정의

> 동일한 개념은 프로젝트 전체에서 동일한 용어로 표현하라.

## 2. 근거 (Why?)

일관되지 않은 용어 사용은 개발자들 사이에 혼란을 야기하고 코드 이해도를 떨어뜨립니다. 동일한 개념에 대해 통일된 용어를 사용하면 커뮤니케이션 효율성이 향상되고 코드의 예측 가능성이 증가합니다.

- _개념 혼동으로 인한 오류를 방지합니다_
- _코드 검색 효율성을 향상시킵니다_
- _팀 커뮤니케이션 오류를 감소시킵니다_
- _새로운 팀원의 학습 곡선을 완화합니다_
- _코드 이해를 위한 인지 부하를 감소시킵니다_

## 3. 구현 (How?)

### 해야 할 것

- 프로젝트 전체에서 동일한 동작 동사를 사용하라
- 도메인 용어 사전을 만들어 팀과 공유하라
- 같은 개념에는 항상 동일한 단어를 사용하라
- 약어보다는 전체 단어를 일관되게 사용하라

### 하지 말아야 할 것

- 같은 개념을 여러 용어로 표현하지 마라
- 같은 이름을 다른 개념에 사용하지 마라
- 일관성 없는 축약어를 혼용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Consistent terminology for same concept
function getUserById(id) { return findUser(id) }
function updateUser(user) { return saveUser(user) }
function deleteUser(id) { return removeUser(id) }

// Unified action verbs throughout codebase
getData()        // always use 'get' for retrieval
deleteRecord()   // always use 'delete' for removal
createOrder()    // always use 'create' for new items

// Consistent domain vocabulary
customer = findCustomerById(123)    // always 'customer' for buyers
order = createOrder(customer)       // always 'order' for purchases
payment = processPayment(order)     // always 'payment' for transactions

// Consistent naming patterns
isUserActive()   // boolean checker
hasPermission()  // boolean possession
canExecute()     // boolean capability
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Same concept, different names confuse readers
function getUser(id) { return user }
function fetchCustomer(id) { return customer }  // same thing as user?
function retrieveClient(id) { return client }   // same thing as user?

// Same name, different concepts create ambiguity
function load(filename) { return fileContents }      // file loading
function load(userId) { return userData }            // data loading
function load(configName) { return configuration }   // config loading

// Inconsistent abbreviations require mental translation
usr = getCurrentUsr()           // abbreviated
user = validateUser()          // full word
u = getU()                     // single letter - what is this?

// Mixed terminology for same action
getData()     // retrieve
fetchInfo()   // retrieve
pullRecord()  // retrieve - all mean the same thing!
```
