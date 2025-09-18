# C++ Core Framework Learning Guide

## 📚 문서 읽는 순서

이 프로젝트의 문서들을 효과적으로 학습하기 위한 순차적 읽기 가이드입니다.

### Step 1: Theoretical Foundation

**📖 [01_SEMINAR_SUMMARY.md](./01_SEMINAR_SUMMARY.md)**

- **목적**: 핵심 개념과 설계 원칙 이해
- **내용**: 읽기 좋은 코드, pImpl 패턴, RAII 등 기본 이론
- **소요시간**: 20분

### Step 2: Practical Problem Recognition

**🤖 [02_PRACTICAL_PROBLEMS_GUIDE.md](./02_PRACTICAL_PROBLEMS_GUIDE.md)**

- **목적**: 로봇/임베디드 시스템에서 실제 겪는 문제점 이해
- **내용**: 하드코딩된 설정, printf 디버깅의 한계와 해결책
- **소요시간**: 30분

### Step 3: Technical Analysis

**🔍 [03_COMPONENT_ANALYSIS.md](./03_COMPONENT_ANALYSIS.md)**

- **목적**: 구현된 코드의 기술적 구조 분석
- **내용**: Path, Logger, Configuration Reader의 설계와 테스트
- **소요시간**: 25분

### Step 4: Direct Implementation

**⚡ [04_IMPLEMENTATION_GUIDE.md](./04_IMPLEMENTATION_GUIDE.md)**

- **목적**: 3개 클래스를 직접 구현하기 위한 구체적 방법
- **내용**: 단계별 구현 가이드, 코드 예시, 빌드 방법
- **소요시간**: 2-3시간 (구현 포함)

---

## 🎯 학습 목표별 추천 경로

### 빠른 구현이 목표인 경우

Step 1 (기본 개념) → Step 4 (구현 가이드)

### 깊은 이해가 목표인 경우

Step 1 → Step 2 → Step 3 → Step 4 (전체 순서)

### 실무 적용이 목표인 경우

Step 2 (실무 문제) → Step 4 (구현 가이드) → Step 3 (기술 분석)

---

## 📋 각 문서별 핵심 내용

| 문서                     | 핵심 키워드      | 주요 학습 포인트                          |
| ------------------------ | ---------------- | ----------------------------------------- |
| **Seminar Summary**      | 이론, 원칙, 패턴 | 읽기 좋은 코드, pImpl, RAII               |
| **Practical Guide**      | 실무, 문제해결   | 현장 문제점과 Configuration/Logger 필요성 |
| **Component Analysis**   | 구조, 테스트     | 기술적 설계 분석, 테스트 전략             |
| **Implementation Guide** | 실습, 코딩       | 직접 구현 방법, 단계별 가이드             |

---

## ⚠️ 주의사항

- **문서 간 중복 제거됨**: 각 문서는 고유한 관점에서 작성되어 중복 없음
- **순차적 의존성**: 이전 단계를 이해해야 다음 단계가 명확해짐
- **실습 권장**: Step 4에서는 반드시 직접 코딩해보기

---

## 🔄 학습 완료 후

모든 문서를 순차적으로 학습한 후:

1. **테스트 실행**: `./test/unit/path_test`, `./test/unit/logger_test` 등
2. **데모 확인**: `./application/demo/logger_demo` 실행
3. **본인 프로젝트 적용**: 학습한 패턴을 실제 프로젝트에 적용

이 순서로 학습하면 이론적 이해부터 실무 적용까지 체계적으로 습득할 수 있습니다.
