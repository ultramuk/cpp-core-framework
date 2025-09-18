# Principle: 일관된 의존성 순서를 유지하라

---

## 1. 핵심 정의

> import, require 등의 의존성 선언을 일관된 순서와 그룹으로 정리한다.

## 2. 근거 (Why?)

일관된 의존성 순서는 코드를 스캔하고 이해하는 데 필수적입니다. 의존성이 무작위로 나열되어 있으면 중복을 찾기 어렵고, 새로운 의존성을 추가할 위치를 결정하기도 어렵습니다.

- _의존성 파악을 용이하게 합니다_
- _중복 import를 방지합니다_
- _코드 리뷰 효율성을 높입니다_
- _병합 충돌을 감소시킵니다_
- _가독성을 향상시킵니다_

## 3. 구현 (How?)

의존성을 카테고리별로 그룹화하고, 각 그룹 내에서는 알파벳 순으로 정렬하여 예측 가능하고 스캔하기 쉬운 구조를 만들어야 합니다.

### 해야 할 것

- 외부 라이브러리, 내부 모듈, 상대 import 순으로 그룹화하라
- 각 그룹 내에서 알파벳 순으로 정렬하라
- 빈 줄로 그룹을 시각적으로 구분하라
- 잘 정의된 import 규칙을 자동화하라

### 하지 말아야 할 것

- 의존성을 무작위 순서로 나열하지 마라
- 동일한 라이브러리를 여러 번 import하지 마라
- import와 다른 코드를 섮어 쓰지 마라
- 규칙 없이 의존성을 추가하지 마라

## 4. 코드 예시

### 좋은 예: 원칙을 준수하는 코드

```plaintext
// Consistent import order
// 1. External libraries
import express from 'express'
import lodash from 'lodash'
import moment from 'moment'

// 2. Internal modules (absolute paths)
import { Database } from '@/core/database'
import { Logger } from '@/utils/logger'
import { Config } from '@/config'

// 3. Relative imports
import { UserController } from './controllers/user'
import { AuthMiddleware } from './middleware/auth'
import { validateInput } from './utils'

// 4. Types/Interfaces (if applicable)
import type { Request, Response } from './types'

// Each group alphabetically sorted
```

### 나쁜 예: 원칙을 위반하는 코드

```plaintext
// Random import order - hard to scan
import { helper } from '../utils'
import React from 'react'
import './local.css'
import type { User } from '@types'
import axios from 'axios'
import { Button } from './Button'
import '../global.css'
import { api } from '@/api'

// Duplicates and mixed concerns
import React from 'react'
import { useState } from 'react'  // Could be combined
import './styles.css'
import React from 'react'  // Duplicate!
import lodash from 'lodash'
import { Component } from 'react'  // Another react import
```
