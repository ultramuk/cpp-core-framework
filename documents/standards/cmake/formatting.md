# CMake 명명 및 포매팅 규칙

---

> **템플릿 가이드** 이 문서는 `cmake-format`과 같은 도구로 자동 강제할 수 있는 포매팅 규칙을 정의합니다. 프로젝트의 린터/포매터 설정 파일과 일치해야 합니다. 포매터의 결과는 항상 인간의 판단보다 우선해야 합니다.

---

## 1. 목차

1. [명명 규칙](#2-명명-규칙)
2. [포매팅 규칙](#3-포매팅-규칙)

---

## 2. 명명 규칙

### 2.1 요약 표

| 코드 요소      | 명명 스타일        | 예시                    |
| -------------- | ------------------ | ----------------------- |
| 전역/캐시 변수 | `SCREAMING_CASE`   | `BUILD_SHARED_LIBS`     |
| 지역 변수      | `snake_case`       | `source_files`          |
| 타겟명         | `snake_case`       | `my_project_core`        |
| 함수/매크로명  | `snake_case`       | `add_my_project_library` |
| 모듈 파일      | `PascalCase`       | `FindMyLibrary.cmake`   |
| 설정 파일      | `snake_case`       | `compiler_flags.cmake`  |

### 2.2 명명 규칙

#### 명명 규칙 1: 전역/캐시 변수는 대문자와 언더스코어 사용

- **범위**: option(), set(CACHE), 프로젝트별 전역 변수
- **근거**: 전역 스코프임을 시각적으로 명확히 하여 변수 충돌 방지

```cmake
# 좋은 예
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
set(CMAKE_CXX_STANDARD 20 CACHE STRING "C++ standard")
set(MY_PROJECT_VERSION_MAJOR 1)

# 나쁜 예
option(build_shared_libs "Build shared libraries" OFF)
set(cmake_cxx_standard 20 CACHE STRING "C++ standard")
```

#### 명명 규칙 2: 지역 변수는 소문자와 언더스코어 사용

- **범위**: 함수/매크로 내부, 임시 변수
- **근거**: 전역 변수와 구분하여 스코프를 명확히 표현

```cmake
# 좋은 예
set(source_files
  src/main.cpp
  src/utils.cpp
)

# 나쁜 예
set(SOURCE_FILES
  src/main.cpp
  src/utils.cpp
)
```

#### 명명 규칙 3: 타겟명은 소문자와 언더스코어, 네임스페이스 접두사 권장

- **범위**: add_library(), add_executable() 타겟
- **근거**: 네임스페이스 충돌 방지와 타겟 소유권 명확화

```cmake
# 좋은 예
add_library(my_project_core src/core.cpp)
add_library(MyProject::Core ALIAS my_project_core)

# 나쁜 예
add_library(Core src/core.cpp)
add_library(MyProjectCore src/core.cpp)
```

#### 명명 규칙 4: 파일명은 용도에 따라 구분

- **범위**: *.cmake 파일
- **근거**: 파일 용도를 이름으로 즉시 식별 가능

```bash
# 좋은 예 - 모듈 파일
FindMyLibrary.cmake      # Find 모듈
MyProjectConfig.cmake    # Config 모듈

# 좋은 예 - 설정 파일
compiler_flags.cmake     # 컴파일러 설정
package_config.cmake     # 패키지 설정

# 나쁜 예
find_my_library.cmake    # 모듈은 PascalCase
CompilerFlags.cmake      # 설정은 snake_case
```

---

## 3. 포매팅 규칙

> **설명**: 들여쓰기, 줄 길이, 간격과 같이 **린터/포매터가 100% 강제할 수 있는** 규칙들을 포함합니다. 이는 실제 린터/포매터 설정 파일과 일치해야 합니다.

### 포맷 규칙 1: 2개 스페이스 들여쓰기 사용

- **범위**: 모든 CMake 파일의 블록 구조
- **근거**: 일관된 가독성과 수평 공간 효율성

```cmake
# 좋은 예
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()

# 나쁜 예 - 탭 사용
if(BUILD_TESTING)
 add_subdirectory(tests)
endif()

# 나쁜 예 - 4개 스페이스
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
```

### 포맷 규칙 2: 한 줄은 100자 제한

- **범위**: 모든 CMake 명령어와 주석
- **근거**: 코드 리뷰와 화면 표시 최적화

```cmake
# 좋은 예 - 긴 명령어는 여러 줄로 분리
target_sources(my_library
  PRIVATE
    src/component1.cpp
    src/component2.cpp
    src/very_long_filename_that_would_exceed_limit.cpp
)

# 나쁜 예 - 너무 긴 한 줄
target_sources(my_library PRIVATE src/component1.cpp src/component2.cpp src/very_long_filename_that_would_exceed_limit.cpp)
```

### 포맷 규칙 3: CMake 명령어는 소문자 사용

- **범위**: 모든 CMake 내장 명령어
- **근거**: 모던 CMake 스타일 가이드 준수

```cmake
# 좋은 예
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE my_library)

# 나쁜 예
ADD_EXECUTABLE(my_app main.cpp)
TARGET_LINK_LIBRARIES(my_app PRIVATE my_library)
```

### 포맷 규칙 4: 괄호와 공백 규칙

- **범위**: 모든 명령어 괄호 사용
- **근거**: 일관된 구문 스타일 유지

```cmake
# 좋은 예 - 올바른 괄호 사용
if(CONDITION)
  # 내용
else()
  # 내용
endif()

# 나쁜 예 - 괄호 앞 공백
if (CONDITION)
  # 내용
endif ()

# 나쁜 예 - 닫는 명령어에 조건 반복
if(CONDITION)
  # 내용
endif(CONDITION)
```

### 포맷 규칙 5: 빈 줄로 논리적 블록 구분

- **범위**: CMakeLists.txt 구조 조직
- **근거**: 코드 블록의 논리적 관계 시각화

```cmake
# 좋은 예 - 논리적 구분
# 프로젝트 설정
cmake_minimum_required(VERSION 3.16)
project(MyProject VERSION 1.0.0)

# 컴파일러 설정
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 라이브러리 정의
add_library(my_library
  src/component.cpp
  src/utils.cpp
)

# 나쁜 예 - 구분 없음
cmake_minimum_required(VERSION 3.16)
project(MyProject VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 20)
add_library(my_library src/component.cpp)
```

### 포맷 규칙 6: 리스트는 정렬하고 여러 줄로 구성

- **범위**: target_sources, target_link_libraries 등의 파일/라이브러리 목록
- **근거**: 가독성과 병합 충돌 최소화

```cmake
# 좋은 예 - 정렬된 리스트
target_sources(my_library
  PRIVATE
    src/algorithm.cpp
    src/component.cpp
    src/parser.cpp
    src/utils.cpp
)

# 나쁜 예 - 한 줄로 나열
target_sources(my_library PRIVATE src/utils.cpp src/algorithm.cpp src/component.cpp src/parser.cpp)
```

---
