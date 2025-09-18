# Direct Implementation Guide

## 🎯 구현 목표

이 가이드는 **실제 코딩**에 집중합니다. 세미나에서 배운 이론과 실무 문제 인식을 바탕으로
**Path, Logger, Configuration Reader** 3개 클래스를 직접 구현하는 구체적인 방법을 제공합니다.

> **실습 중심**: 이론 설명보다는 단계별 구현 방법과 코드 예시가 주된 내용입니다.

### 구현 순서

1. **Path** (기반 유틸리티)
2. **Logger** (의존성이 있는 복잡한 시스템)
3. **Configuration Reader** (YAML 파싱 포함)

---

## 📁 Path Utility 구현

### 파일 구조

```
library/
├── include/core/
│   └── filesystem/
│       └── path.h          # 이미 제공됨
└── source/
    └── filesystem/
        └── path.cpp        # 구현할 파일
```

### 1단계: 기본 구조 설정

**path.cpp 기본 틀**:

```cpp
#include "core/filesystem/path.h"
#include <filesystem>

namespace core {
namespace filesystem {

// pImpl 패턴 없이 직접 구현 (표준 라이브러리 사용)
class Path::Implementation {
public:
    std::filesystem::path path_;

    explicit Implementation(const std::string& path_string)
        : path_(path_string) {}
};

} // namespace filesystem
} // namespace core
```

### 2단계: 생성자 구현

```cpp
Path::Path(const std::string& path_string)
    : path_(std::filesystem::path(path_string)) {
    // std::filesystem::path 직접 사용
}

// 삭제된 기본 생성자는 헤더에서 이미 선언됨
```

### 3단계: 경로 결합 연산자 구현

```cpp
Path Path::operator/(const Path& other) const {
    // std::filesystem의 / 연산자 활용
    return Path((path_ / other.path_).string());
}
```

### 4단계: 파일명/확장자 추출

```cpp
Path Path::GetFilename() const {
    return Path(path_.filename().string());
}

std::string Path::GetExtension() const {
    return path_.extension().string();
}

std::string Path::GetString() const {
    return path_.string();
}
```

### 5단계: 빌드 확인

```bash
# 프로젝트 루트에서
mkdir -p build && cd build
cmake ..
make path_test
./test/unit/filesystem/path_test
```

---

## 📝 Logger 구현

### 파일 구조

```
library/
├── include/core/
│   └── logger.h            # 이미 제공됨
└── source/
    └── logger.cpp          # 구현할 파일
```

### 1단계: pImpl Implementation 클래스 설계

**logger.cpp 내부 Implementation 클래스**:

```cpp
#include "core/logger.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <memory>

namespace core {

class Logger::Implementation {
public:
    std::shared_ptr<spdlog::logger> logger_;

    Implementation(const std::string& name, Logger::Level level) {
        logger_ = spdlog::get(name);
        if (!logger_) {
            logger_ = spdlog::default_logger()->clone(name);
        }
        SetLevel(level);
    }

    ~Implementation() {
        if (logger_) {
            spdlog::drop(logger_->name());
        }
    }

private:
    void SetLevel(Logger::Level level) {
        auto spdlog_level = ConvertLevel(level);
        logger_->set_level(spdlog_level);
    }

    spdlog::level::level_enum ConvertLevel(Logger::Level level) {
        switch (level) {
            case Logger::Level::kTrace: return spdlog::level::trace;
            case Logger::Level::kDebug: return spdlog::level::debug;
            case Logger::Level::kInfo:  return spdlog::level::info;
            case Logger::Level::kWarn:  return spdlog::level::warn;
            case Logger::Level::kError: return spdlog::level::err;
            case Logger::Level::kFatal: return spdlog::level::critical;
        }
        return spdlog::level::info;
    }
};

} // namespace core
```

### 2단계: 공개 메소드 구현

```cpp
Logger::Logger(const std::string& name, Level level)
    : impl_(std::make_unique<Implementation>(name, level)) {
}

Logger::~Logger() = default;

// 이동 생성자와 할당 연산자
Logger::Logger(Logger&& other) noexcept = default;
Logger& Logger::operator=(Logger&& other) noexcept = default;
```

### 3단계: Sink 추가 기능

```cpp
void Logger::AddConsoleSink() {
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    impl_->logger_->sinks().push_back(console_sink);
}

void Logger::AddFileSink(const Path& file_path) {
    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
        file_path.GetString(), true);
    impl_->logger_->sinks().push_back(file_sink);
}
```

### 4단계: 로깅 메소드 구현

```cpp
void Logger::Trace(const std::string& message) {
    impl_->logger_->trace(message);
}

void Logger::Debug(const std::string& message) {
    impl_->logger_->debug(message);
}

void Logger::Info(const std::string& message) {
    impl_->logger_->info(message);
}

void Logger::Warn(const std::string& message) {
    impl_->logger_->warn(message);
}

void Logger::Error(const std::string& message) {
    impl_->logger_->error(message);
}

void Logger::Fatal(const std::string& message) {
    impl_->logger_->critical(message);
}
```

### 5단계: 빌드 및 테스트

```bash
# spdlog 의존성 확인 후
make logger_test
./test/unit/logger_test
```

---

## ⚙️ Configuration Reader 구현

### 파일 구조

```
library/
├── include/core/
│   └── configuration/
│       └── reader.h        # 이미 제공됨
└── source/
    └── configuration/
        └── reader.cpp      # 구현할 파일
```

### 1단계: pImpl Implementation 클래스 설계

**reader.cpp 내부 Implementation 클래스**:

```cpp
#include "core/configuration/reader.h"
#include <fkYAML/node.hpp>
#include <fstream>
#include <sstream>

namespace core {
namespace configuration {

class Reader::Implementation {
public:
    fkyaml::node root_node_;
    Reader::Error error_ = Reader::Error::kSuccess;

    static std::unique_ptr<Implementation> LoadFromFile(const Path& file_path) {
        auto impl = std::make_unique<Implementation>();

        std::ifstream file(file_path.GetString());
        if (!file.is_open()) {
            impl->error_ = Reader::Error::kFileNotFound;
            return impl;
        }

        try {
            impl->root_node_ = fkyaml::node::deserialize(file);
        } catch (const std::exception&) {
            impl->error_ = Reader::Error::kInvalidYamlFormat;
        }

        return impl;
    }

    fkyaml::node* FindNode(const std::string& key) {
        if (key.find('.') == std::string::npos) {
            // 단순 키
            if (root_node_.contains(key)) {
                return &root_node_[key];
            }
            return nullptr;
        }

        // 점 표기법 처리
        std::vector<std::string> keys = SplitKey(key);
        fkyaml::node* current = &root_node_;

        for (const auto& k : keys) {
            if (!current->contains(k)) {
                return nullptr;
            }
            current = &(*current)[k];
        }

        return current;
    }

private:
    std::vector<std::string> SplitKey(const std::string& key) {
        std::vector<std::string> result;
        std::stringstream ss(key);
        std::string item;

        while (std::getline(ss, item, '.')) {
            result.push_back(item);
        }

        return result;
    }
};

} // namespace configuration
} // namespace core
```

### 2단계: 정적 팩토리 메소드

```cpp
Reader Reader::LoadFromFile(const Path& file_path) {
    Reader reader;
    reader.impl_ = Implementation::LoadFromFile(file_path);
    return reader;
}
```

### 3단계: 타입별 Read 템플릿 특수화

```cpp
template<>
std::optional<std::string> Reader::Read<std::string>(const std::string& key) const {
    auto* node = impl_->FindNode(key);
    if (!node || !node->is_string()) {
        return std::nullopt;
    }
    return node->get_value<std::string>();
}

template<>
std::optional<int64_t> Reader::Read<int64_t>(const std::string& key) const {
    auto* node = impl_->FindNode(key);
    if (!node || !node->is_integer()) {
        return std::nullopt;
    }
    return node->get_value<int64_t>();
}

template<>
std::optional<double> Reader::Read<double>(const std::string& key) const {
    auto* node = impl_->FindNode(key);
    if (!node || !node->is_floating_point()) {
        return std::nullopt;
    }
    return node->get_value<double>();
}

template<>
std::optional<bool> Reader::Read<bool>(const std::string& key) const {
    auto* node = impl_->FindNode(key);
    if (!node || !node->is_boolean()) {
        return std::nullopt;
    }
    return node->get_value<bool>();
}
```

### 4단계: 서브노드 접근 기능

```cpp
Reader Reader::GetNode(const std::string& key) const {
    Reader sub_reader;
    sub_reader.impl_ = std::make_unique<Implementation>();

    auto* node = impl_->FindNode(key);
    if (node) {
        sub_reader.impl_->root_node_ = *node;
        sub_reader.impl_->error_ = Error::kSuccess;
    } else {
        sub_reader.impl_->error_ = Error::kKeyNotFound;
    }

    return sub_reader;
}
```

### 5단계: 에러 처리와 검증

```cpp
bool Reader::operator bool() const {
    return impl_->error_ == Error::kSuccess;
}

Reader::Error Reader::GetError() const {
    return impl_->error_;
}
```

### 6단계: 생성자와 이동 시맨틱

```cpp
Reader::Reader() : impl_(std::make_unique<Implementation>()) {}

Reader::~Reader() = default;

Reader::Reader(Reader&& other) noexcept = default;
Reader& Reader::operator=(Reader&& other) noexcept = default;
```

---

## 🔨 통합 빌드 가이드

### CMake 설정 확인

프로젝트의 `CMakeLists.txt`에서 다음이 포함되어 있는지 확인:

```cmake
# 외부 라이브러리
find_package(spdlog REQUIRED)
find_package(fkYAML REQUIRED)

# 라이브러리 링크
target_link_libraries(core_library
    PRIVATE
    spdlog::spdlog
    fkYAML::fkYAML
)
```

### 전체 빌드 명령어

```bash
# 프로젝트 루트에서
mkdir -p build && cd build

# 의존성과 함께 구성
cmake .. -DCMAKE_BUILD_TYPE=Debug

# 전체 빌드
make -j$(nproc)

# 개별 테스트 실행
./test/unit/filesystem/path_test
./test/unit/logger_test
./test/unit/configuration/reader_test

# 데모 실행
./application/demo/logger_demo
./application/demo/configuration_demo
```

---

## 🧪 테스트 및 검증

### 단위 테스트 통과 확인

```bash
# 모든 단위 테스트 실행
ctest --output-on-failure

# 특정 컴포넌트만 테스트
make path_test && ./test/unit/filesystem/path_test
make logger_test && ./test/unit/logger_test
make configuration_reader_test && ./test/unit/configuration/reader_test
```

### 통합 테스트

각 컴포넌트가 독립적으로 동작하는지 확인:

```cpp
// 통합 사용 예시
int main() {
    // Configuration Reader로 설정 로드
    auto config = core::configuration::Reader::LoadFromFile(
        core::filesystem::Path("config.yaml"));

    if (config) {
        auto log_level = config.Read<std::string>("logging.level");
        auto log_file = config.Read<std::string>("logging.file");

        // Logger 설정
        core::Logger logger("main", core::Logger::Level::kInfo);
        logger.AddConsoleSink();
        if (log_file) {
            logger.AddFileSink(core::filesystem::Path(*log_file));
        }

        logger.Info("애플리케이션 시작");
    }

    return 0;
}
```

---

## ✅ 구현 완료 체크리스트

### Path Utility

- [ ] 문자열 생성자 구현
- [ ] 경로 결합 연산자 (/) 구현
- [ ] GetFilename() 메소드 구현
- [ ] GetExtension() 메소드 구현
- [ ] GetString() 메소드 구현
- [ ] 단위 테스트 통과

### Logger System

- [ ] pImpl 패턴으로 spdlog 래핑
- [ ] 6단계 로그 레벨 구현
- [ ] AddConsoleSink() 구현
- [ ] AddFileSink() 구현
- [ ] 모든 로깅 메소드 (Trace~Fatal) 구현
- [ ] RAII 자원 관리 확인
- [ ] 단위 테스트 통과

### Configuration Reader

- [ ] pImpl 패턴으로 fkYAML 래핑
- [ ] LoadFromFile() 정적 메소드 구현
- [ ] 점 표기법 키 파싱 구현
- [ ] 타입별 Read<T> 템플릿 특수화
- [ ] GetNode() 서브노드 접근 구현
- [ ] 포괄적 에러 처리 구현
- [ ] 이동 시맨틱 지원
- [ ] 단위 테스트 통과

### 통합 검증

- [ ] 모든 컴포넌트 단위 테스트 통과
- [ ] 데모 애플리케이션 정상 동작
- [ ] 외부 의존성 완전 격리
- [ ] 메모리 누수 없음

---

## 📚 다음 단계

이 가이드를 완료한 후:

1. **테스트 실행**: 각 컴포넌트의 단위 테스트가 모두 통과하는지 확인
2. **데모 실행**: 실제 동작하는 데모 애플리케이션으로 결과 확인
3. **통합 적용**: 본인의 프로젝트에 학습한 패턴 적용

이 가이드를 따라 단계별로 구현하면 세미나에서 배운 **pImpl 패턴**, **RAII**, **타입 안전성** 등의 개념을 직접 적용해볼 수 있습니다!

---
