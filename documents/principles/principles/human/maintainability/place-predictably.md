# Principle: 예상 가능한 곳에 배치하라

---

## 1. 핵심 정의

> 코드와 파일을 직관적이고 예측 가능한 위치에 배치하여 쉽게 찾을 수 있게 한다.

## 2. 근거 (Why?)

예측 가능한 코드 배치는 개발 생산성에 직접적인 영향을 미칩니다. 개발자가 특정 기능을 찾기 위해 전체 프로젝트를 뉍거나 추측할 필요 없이, 일반적인 관례에 따라 바로 찾을 수 있어야 합니다.

- _빠른 코드 탐색을 가능하게 합니다_
- _학습 곡선을 감소시킵니다_
- _팀 협업 효율성을 높입니다_
- _구조 일관성을 유지합니다_
- _인지 부하를 감소시킵니다_

## 3. 구현 (How?)

업계 표준 관례를 따르고, 관련된 파일을 그룹화하며, 직관적인 명명 규칙을 사용하여 예측 가능한 구조를 만들어야 합니다.

### 해야 할 것

- 업계 표준 디렉토리 구조를 따라라
- 기능별로 파일을 그룹화하라
- 직관적이고 일관된 명명 규칙을 사용하라
- 관련된 파일을 가까이 배치하라

### 하지 말아야 할 것

- 모호한 디렉토리명을 사용하지 마라
- 업계 관례에 어긋나는 구조를 만들지 마라
- 관련된 파일을 여러 곳에 흘어놓지 마라
- 임시 디렉토리를 영구적으로 사용하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Standard project structure
project/
  src/
    controllers/     // HTTP request handlers
    services/        // Business logic
    models/          // Data structures
    utils/           // Helper functions
    middleware/      // Request processing
    config/          // Configuration

// Predictable file naming
user.controller.ts   // Handles user routes
user.service.ts      // User business logic
user.model.ts        // User data model
user.test.ts         // User tests

// Colocated related files
components/
  Button/
    Button.tsx       // Component
    Button.test.tsx  // Tests
    Button.css       // Styles
    index.ts         // Export
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Confusing structure
src/
  misc/           // What goes here?
  stuff/          // Unclear purpose
  new/            // Temporary?
  old/            // Why keep this?
  todo/           // Mixed concerns

// Unpredictable locations
utils/
  UserComponent.js    // UI in utils?
models/
  formatDate.js       // Utility in models?
components/
  userService.js      // Service in components?

// Scattered related files
src/components/Button.js
test/e2e/button.spec.js
assets/styles/btn.css
documentation/ui/button.md
config/button-config.json
```
