# CMake 코딩 스타일 규칙

---

## 0. 개요

- **목적**: 일관되고 유지보수하기 쉬운 CMake 스크립트 작성을 위한 표준화된 규칙 제공
- **범위**: CMake 3.16 이상을 기준으로 하는 모던 CMake 관례와 스타일 가이드
- **대상**: CMake를 사용하여 빌드 시스템을 구성하는 모든 개발자

---

## 1. 목차

1. [핵심 원칙](#2-핵심-원칙)
2. [스타일 규칙](#3-스타일-규칙)

---

## 2. 핵심 원칙

### 원칙 1: CMake를 코드처럼 취급

- **범위**: 모든 CMake 파일
- **근거**: CMake 스크립트는 프로젝트의 중요한 구성 요소이며, 유지보수성과 가독성이 필수적입니다

### 원칙 2: 모던 CMake 패턴 사용

- **범위**: CMake 3.16 이상 기능 활용
- **근거**: 타겟 기반 접근법으로 의존성 관리가 명확해지고 빌드 시스템이 견고해집니다

### 원칙 3: 일관성 우선

- **범위**: 한 파일 내 스타일 통일
- **근거**: 대소문자, 들여쓰기, 명명 패턴의 일관성으로 코드 예측 가능성을 높입니다

---

## 3. 스타일 규칙

### 3.1 구조 및 구성

설명: CMakeLists.txt 파일의 논리적 구성과 타겟 정의 패턴을 다룹니다.

#### 구조 규칙 1: CMakeLists.txt는 논리적 순서로 구성 • 범위: 모든 최상위 CMakeLists.txt • 근거: 예측 가능한 구조로 코드 탐색성 향상

```cmake
# 좋은 예 - 논리적 순서
# 1. CMake 버전 및 프로젝트 정의
cmake_minimum_required(VERSION 3.16)
project(MyProject
  VERSION 1.0.0
  DESCRIPTION "My awesome project"
  LANGUAGES CXX
)

# 2. 옵션 및 설정
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)
option(BUILD_TESTING "Build tests" ON)

# 3. 컴파일러 설정
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. 외부 의존성
find_package(Threads REQUIRED)
find_package(Boost REQUIRED COMPONENTS system filesystem)

# 5. 내부 라이브러리/실행파일
add_subdirectory(src)

# 6. 테스트 (조건적)
if(BUILD_TESTING)
  enable_testing()
  add_subdirectory(tests)
endif()

# 나쁜 예 - 무작위 순서
find_package(Boost REQUIRED)
project(MyProject)
add_subdirectory(src)
cmake_minimum_required(VERSION 3.16)
```

#### 구조 규칙 2: 타겟 정의 후 즉시 속성 설정 • 범위: 모든 add_library, add_executable • 근거: 타겟 관련 설정을 한 곳에 모아 의존 관계 명확화

```cmake
# 좋은 예 - 타겟과 속성 함께
# 1. 타겟 생성
add_library(my_library
  src/component1.cpp
  src/component2.cpp
  include/my_library/component1.h
  include/my_library/component2.h
)

# 2. 별칭 생성
add_library(MyProject::Library ALIAS my_library)

# 3. 컴파일 기능
target_compile_features(my_library PUBLIC cxx_std_20)

# 4. 인클루드 디렉토리
target_include_directories(my_library
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 나쁜 예 - 분산된 설정
add_library(my_library src/component1.cpp)
add_library(other_lib src/other.cpp)
target_include_directories(my_library PUBLIC include)
target_include_directories(other_lib PUBLIC include)
```

### 3.2 모던 CMake 패턴

설명: CMake 3.16 이상의 모던 기능을 활용한 타겟 기반 접근법 규칙들입니다.

#### 모던 규칙 1: 타겟 기반 명령어 사용 • 범위: 모든 include, link, compile 설정 • 근거: 디렉토리 수준 명령어보다 명확한 의존성 관계 표현

```cmake
# 좋은 예 - 모던 타겟 기반 접근
target_include_directories(my_library
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(my_library
  PUBLIC
    Threads::Threads
  PRIVATE
    Boost::system
)

# 나쁜 예 - 레거시 디렉토리 기반 접근
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
link_directories(${BOOST_ROOT}/lib)
add_compile_definitions(MY_DEFINE=1)
```

#### 모던 규칙 2: INTERFACE/PUBLIC/PRIVATE 명시적 지정 • 범위: 모든 target_* 명령어 • 근거: 의존성 전파 범위를 명확히 하여 빌드 시간 최적화

```cmake
# 좋은 예 - 명시적 가시성
target_link_libraries(my_library
  PUBLIC
    Threads::Threads        # 헤더에서 사용되는 의존성
  PRIVATE
    Boost::system          # 구현에서만 사용되는 의존성
)

target_compile_definitions(my_library
  PRIVATE
    MY_LIBRARY_VERSION="${PROJECT_VERSION}"
)

# 나쁜 예 - 가시성 명시 안함
target_link_libraries(my_library Threads::Threads Boost::system)
```

### 3.3 조건문과 제어 구조

설명: 조건문, 함수, 매크로 등 제어 구조의 명확한 작성 패턴입니다.

#### 조건문 규칙 1: 명확하고 읽기 쉬운 조건문 작성 • 범위: 모든 if/elseif/endif 블록 • 근거: 조건부 빌드 로직의 가독성과 유지보수성 향상

```cmake
# 좋은 예 - 명확한 조건문
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(my_library PRIVATE -Wall -Wextra)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  target_compile_options(my_library PRIVATE -Weverything)
elseif(MSVC)
  target_compile_options(my_library PRIVATE /W4)
endif()

# 좋은 예 - 복잡한 조건문
if(BUILD_SHARED_LIBS AND NOT WIN32)
  set_target_properties(my_library PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
  )
endif()

# 나쁜 예 - 중첩된 복잡한 조건
if(BUILD_SHARED_LIBS)
  if(NOT WIN32)
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
      # 너무 깊은 중첩
    endif()
  endif()
endif()
```

#### 조건문 규칙 2: 복잡한 로직은 함수로 분리 • 범위: 재사용되는 복잡한 설정 • 근거: 코드 중복 제거와 논리적 캡슐화로 유지보수성 향상

```cmake
# 좋은 예 - 재사용 가능한 함수
function(configure_compiler_warnings target_name)
  cmake_parse_arguments(ARGS
    "WERROR"           # 옵션
    ""                 # 단일 값
    "ADDITIONAL"       # 다중 값
    ${ARGN}
  )

  if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(${target_name} PRIVATE
      -Wall
      -Wextra
      -Wpedantic
      ${ARGS_ADDITIONAL}
    )

    if(ARGS_WERROR)
      target_compile_options(${target_name} PRIVATE -Werror)
    endif()
  elseif(MSVC)
    target_compile_options(${target_name} PRIVATE
      /W4
      ${ARGS_ADDITIONAL}
    )

    if(ARGS_WERROR)
      target_compile_options(${target_name} PRIVATE /WX)
    endif()
  endif()
endfunction()

# 사용 예
configure_compiler_warnings(my_library WERROR
  ADDITIONAL -Wshadow -Wconversion
)

# 나쁜 예 - 반복되는 인라인 로직
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(lib1 PRIVATE -Wall -Wextra -Werror)
endif()
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_compile_options(lib2 PRIVATE -Wall -Wextra -Werror)
endif()
```

### 3.4 변수와 문자열 관리

설명: 변수 사용과 문자열 처리에서의 일관성과 안전성 규칙입니다.

#### 변수 규칙 1: 문자열과 변수는 항상 인용 • 범위: 모든 문자열 리터럴과 변수 참조 • 근거: 공백이 포함된 경로에서 발생할 수 있는 오류 방지

```cmake
# 좋은 예 - 올바른 인용
set(my_path "${CMAKE_SOURCE_DIR}/include")
if("${CMAKE_BUILD_TYPE}" STREQUAL "Debug")
  # 디버그 설정
endif()

# 나쁜 예 - 인용 없음 (공백이 있는 경로에서 문제 발생 가능)
set(my_path ${CMAKE_SOURCE_DIR}/include)

# 예외: 불린 값은 인용하지 않음
option(ENABLE_FEATURE "Enable feature" ON)
```

#### 변수 규칙 2: 리스트는 알파벳 순으로 정렬하고 여러 줄로 구성 • 범위: 파일 목록, 라이브러리 목록 • 근거: 가독성 향상과 병합 충돌 최소화

```cmake
# 좋은 예 - 정렬된 리스트
target_sources(my_library
  PRIVATE
    src/algorithm.cpp
    src/component.cpp
    src/parser.cpp
    src/utils.cpp
)

# 좋은 예 - 헤더와 소스 분리
set(HEADER_FILES
  include/my_library/algorithm.h
  include/my_library/component.h
  include/my_library/parser.h
)

set(SOURCE_FILES
  src/algorithm.cpp
  src/component.cpp
  src/parser.cpp
)

# 나쁜 예 - 무작위 순서
target_sources(my_library PRIVATE
  src/utils.cpp
  src/algorithm.cpp
  src/component.cpp
)
```

### 3.5 설치 및 패키징

설명: 표준 설치 경로와 패키지 설정의 모범 사례입니다.

#### 설치 규칙 1: GNUInstallDirs를 사용하여 표준 설치 경로 따르기 • 범위: 모든 install() 명령어 • 근거: 플랫폼별 표준 디렉토리 구조 준수로 호환성 확보

```cmake
# 좋은 예 - 표준 설치 경로
include(GNUInstallDirs)

# 라이브러리 설치
install(TARGETS my_library
  EXPORT MyProjectTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# 헤더 설치
install(DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.h"
)

# 나쁜 예 - 하드코딩된 경로
install(TARGETS my_library DESTINATION lib)
install(FILES ${HEADERS} DESTINATION include)
```

### 3.6 피해야 할 패턴

설명: CMake에서 피해야 할 안티패턴과 레거시 방식들입니다.

#### 안티패턴 1: file(GLOB) 사용 금지 • 범위: 소스 파일 수집 • 근거: 새 파일 추가 시 자동 감지되지 않아 빌드 문제 발생

```cmake
# 나쁜 예 - file(GLOB) 사용
file(GLOB SOURCES "src/*.cpp")
add_library(my_library ${SOURCES})

# 좋은 예 - 명시적 파일 나열
add_library(my_library
  src/component1.cpp
  src/component2.cpp
)
```

#### 안티패턴 2: 디렉토리 수준 명령어 금지 • 범위: include_directories, add_definitions 등 • 근거: 전역 영향으로 의존성 관계가 불분명해짐

```cmake
# 나쁜 예 - 디렉토리 수준 명령어
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
add_compile_definitions(MY_DEFINE=1)

# 좋은 예 - 타겟 수준 명령어
target_include_directories(my_library PUBLIC include)
target_compile_definitions(my_library PRIVATE MY_DEFINE=1)
```

#### 안티패턴 3: 레거시 패턴 피하기 • 범위: link_directories 등 오래된 방식 • 근거: 모던 CMake의 명확한 의존성 관리 방식 활용

```cmake
# 나쁜 예 - 레거시 방식
link_directories(${EXTERNAL_LIB_DIR})
target_link_libraries(my_library external_lib)

# 좋은 예 - 모던 방식
find_package(ExternalLib REQUIRED)
target_link_libraries(my_library PRIVATE ExternalLib::ExternalLib)
```

---

이 가이드라인을 따르면 유지보수하기 쉽고 일관된 CMake 코드를 작성할 수 있습니다.
