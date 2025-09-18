# Modern C++ Library - 프로젝트 구조 & 철학

---

## 1. 개요

이 프로젝트는 현대적인 C++ 개발 표준을 따르는 라이브러리 구조 예시입니다. 계층형
아키텍처와 모듈 기반 설계를 채택하여 코드의 가독성, 테스트 가능성, 유지보수성을
극대화했습니다. Google C++ Style Guide를 기반으로 하되, CMake 기반의 프로젝트별
종속성 관리와 git submodule을 활용한 현대적 빌드 시스템을 통합했습니다.

## 2. 디렉토리 구조

```bash
modern-cpp-library/
├── library/                     # 라이브러리 소스
│   ├── include/                 # 공개 헤더 파일
│   │   └── my_library/
│   │       ├── [module1]/       # namespace my_library::module1
│   │       ├── [module2]/       # namespace my_library::module2
│   │       └── [nested]/        # 계층형 네임스페이스 예시
│   │           └── [submodule]/ # namespace my_library::nested::submodule
│   └── source/                  # 구현 파일
│       ├── [module1]/           # namespace my_library::module1 구현
│       ├── [module2]/           # namespace my_library::module2 구현
│       └── [nested]/            # 계층형 구조
│           └── [submodule]/     # namespace my_library::nested::submodule 구현
├── test/                        # 테스트 코드
│   ├── unit/                    # 단위 테스트
│   └── integration/             # 통합 테스트
├── documents/                   # 문서
│   ├── principles/              # 개발 철학과 원칙
│   ├── standards/               # 전역 표준과 규칙
│   └── projects/                # 프로젝트별 설계
├── dependency/                  # 종속성 관리
│   ├── internals/               # 코드 수정 필요한 외부 라이브러리 (git submodule)
│   └── externals/               # 코드 수정 불필요한 외부 라이브러리 (cmake)
├── CMakeLists.txt               # 최상위 빌드 설정
└── README.md                    # 프로젝트 개요
```

## 3. 핵심 설계 원칙

### 3.1 계층형 문서 구조

- **principles** → **standards** → **projects** 순으로 구성된 3단계 계층
- **principles**: 개발 철학과 "왜" 그렇게 하는지에 대한 근본 가이드
- **standards**: 전역 규칙과 "무엇을" 따라야 하는지에 대한 구체적 표준
- **projects**: 특정 프로젝트별 "어떻게" 구현하는지에 대한 실제 적용 사례

### 3.2 네임스페이스-디렉토리 일치 원칙

```cpp
// 네임스페이스 구조
namespace my_library::module1 { }
namespace my_library::nested::submodule { }

// 대응하는 디렉토리 구조
include/my_library/module1/
include/my_library/nested/submodule/
```

### 3.3 완전 독립형 종속성 관리

- **전역 설치 금지**: 시스템 패키지 매니저 사용 배제
- **프로젝트별 격리**: 각 프로젝트마다 독립적인 종속성 환경
- **재현 가능한 빌드**: 동일한 코드는 어떤 환경에서도 동일하게 빌드

## 4. 폴더 및 파일 정책

### `include/my_library/`

- **`[module1]/`, `[module2]/`**
  - **정책**: 각 모듈별 네임스페이스에 대응하는 폴더 구조. my_library::module1,
    my_library::module2 등
  - **근거**: 모듈별 책임 분리와 네임스페이스 기반 코드 조직으로 확장성과
    유지보수성 확보.

- **`[nested]/[submodule]/`**
  - **정책**: 계층형 네임스페이스(my_library::nested::submodule)에 대응하는 중첩
    폴더 구조 사용.
  - **근거**: 복잡한 도메인 모델링과 논리적 그룹핑을 폴더 구조로 명확히 표현.

### `source/`

- **모든 모듈 폴더**
  - **정책**: include/ 구조와 완전히 일치하는 구현 파일 조직. 1:1 헤더-구현 매핑 유지.
  - **근거**: 헤더와 구현의 명확한 대응 관계로 코드 탐색성 향상. 네임스페이스 기반 논리적 일관성 확보.

### `documents/`

- **`documents/principles/`**
  - **정책**: 개발 철학, 설계 원칙, 의사결정 기준 등 "왜" 그렇게 하는지에 대한 근본적 가이드.
  - **근거**: 팀의 가치관과 기술적 철학을 명문화하여 일관된 의사결정 기준 제공.

- **`documents/standards/`**
  - **정책**: 코딩 표준, 네이밍 규칙, 아키텍처 패턴 등 "무엇을" 따라야 하는지에 대한 구체적 규칙.
  - **근거**: 전역적으로 적용되는 표준을 통해 코드 일관성과 품질 보장.

- **`documents/projects/`**
  - **정책**: 특정 프로젝트의 설계 문서, 구현 가이드, 사용법 등 "어떻게" 구현하는지에 대한 실제 적용 사례.
  - **근거**: 프로젝트별 특수성을 반영한 구체적 구현 방법과 패턴 제공.

### `dependency/`

- **`dependency/externals/`**
  - **정책**: 코드 수정이 불필요한 외부 라이브러리를 CMake FetchContent로 관리. 소스에서 빌드하여 사용.
  - **근거**: 프로젝트별 독립 환경 구축으로 전역 설치 의존성 제거. 버전 충돌 방지 및 재현 가능한 빌드 환경 제공.

- **`dependency/internals/`**
  - **정책**: 라이브러리 코드 수정이 필요한 외부 라이브러리를 git submodule로 관리. 소스 코드 레벨에서 통합.
  - **근거**: 필요시 라이브러리 코드 직접 수정 가능하며, 수정된 코드와 메인 프로젝트 코드의 동시 개발 및 테스트 지원.

### `test/`

- **`test/unit/`**
  - **정책**: 각 클래스/함수별 단위 테스트. 파일명은 [대상].cpp 형식. source/ 구조와 동일한 계층 구조 유지.
  - **근거**: 개별 구성 요소의 정확성 보장과 리팩토링 시 안전성 제공. 테스트 파일 탐색 용이성 확보.

- **`test/integration/`**
  - **정책**: 여러 모듈이 함께 작동하는 시나리오 테스트. 실제 사용 사례를 모방하는 종단간 테스트.
  - **근거**: 모듈 간 상호작용 문제를 조기 발견하고 전체 시스템의 안정성 보장.

### 빌드 및 품질 관리

- **`CMakeLists.txt`**
  - **정책**: 최상위 빌드 설정 파일. 종속성 관리, 컴파일 옵션, 테스트 설정 통합.
  - **근거**: 단일 파일로 전체 프로젝트 빌드 환경을 제어하여 일관성 확보.

- **`.clang-format` & `.clang-tidy`**
  - **정책**: Google C++ Style 기반 자동 포맷팅 및 정적 분석 규칙.
  - **근거**: 코드 품질 자동 검증과 일관된 스타일로 리뷰 효율성 향상.

## 5. 구조 관리 원칙

### 5.1 폴더 생성 규칙

- **동기화 원칙**: include/와 source/에 항상 동일한 구조 유지
- **최소 단위**: 관련 파일 3개 이상 + 공통 주제를 가질 때만 새 폴더 생성
- **네임스페이스 일치**: 디렉토리 구조 = 네임스페이스 구조

### 5.2 파일 명명 규칙

- **1파일 1클래스**: 하나의 파일은 하나의 클래스만 담당
- **snake_case**: 클래스명을 snake_case로 변환하여 파일명 사용
- **테스트 파일**: [대상].cpp 형식

### 5.3 리팩토링 가이드

- **공통 코드 분리**: 2개 이상 모듈에서 사용되면 공통 네임스페이스로 이동
- **분할 기준**: 모듈 내 파일 10개 초과 시 하위 네임스페이스 분할 검토
- **순환 참조 금지**: 헤더 포함 관계에서 순환 발생 시 즉시 구조 재설계
