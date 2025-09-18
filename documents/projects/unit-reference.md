# Autonomous Robot 단위 레퍼런스

---

## 1. 단위 카테고리

> 자율 로봇 프로젝트에서 사용하는 주요 단위 유형들을 정의합니다. 각 카테고리는 여러 구체적인 인스턴스를 포함합니다.

| 단위 카테고리 | 설명 | 기본값 |
|---------------|------|--------|
| **물리 단위** | 거리, 각도, 시간 등 측정값 | 미터, 라디안, 초 |
| **좌표계** | 공간 기준 프레임 | base_link |
| **시간 표현** | 타임스탬프 형식 | nanosec |
| **메시지 형식** | 데이터 구조 | geometry_msgs |

## 2. 단위 인스턴스 및 변환

> 각 카테고리의 구체적인 단위들과 변환 규칙을 함께 정의합니다.

### 물리 단위

**인스턴스 정의:**

| 인스턴스명 | 기호 | 정밀도 | 범위 | 비고 |
|------------|------|--------|------|------|
| **거리** | m | 0.001m | 0~∞ | SI 기본 단위 |
| **각도** | rad | 0.001rad | -π~π | 각속도 계산용 |
| **시간** | s | 1ns | 0~∞ | nanosec 정밀도 |
| **속도** | m/s | 0.001m/s | -∞~∞ | 선형 속도 |
| **각속도** | rad/s | 0.001rad/s | -∞~∞ | 회전 속도 |
| **가속도** | m/s² | 0.001m/s² | -∞~∞ | IMU 센서값 |

**변환 규칙:**

- 도(°) → 라디안(rad): deg × π/180
- 밀리미터 → 미터: mm × 0.001
- 밀리초 → 초: ms × 0.001
- 라디안 → 도: rad × 180/π

### 좌표계

**인스턴스 정의:**

| 인스턴스명 | 기호 | 정밀도 | 범위 | 비고 |
|------------|------|--------|------|------|
| **map** | ENU | 0.001m | 글로벌 | X-동, Y-북, Z-상 |
| **odom** | FLU | 0.001m | 로컬 | X-전, Y-좌, Z-상 |
| **base_link** | FLU | 0.001m | 로봇 | 로봇 중심 기준 |
| **camera_optical** | - | 0.001m | 센서 | X-우, Y-하, Z-전 |
| **lidar** | FLU | 0.001m | 센서 | 회전 중심 기준 |

**변환 규칙:**

- map → odom: tf2 변환 행렬 (동적)
- odom → base_link: tf2 변환 행렬 (동적)
- base_link → sensor: 고정 변환 행렬 (정적)
- ENU → FLU: 90도 Z축 회전

### 시간 표현

**인스턴스 정의:**

| 인스턴스명 | 기호 | 정밀도 | 범위 | 비고 |
|------------|------|--------|------|------|
| **stamp** | uint64 | 1ns | 0~2⁶⁴ | 시스템 시간 |
| **duration** | int64 | 1ns | -2⁶³~2⁶³ | 시간 간격 |

**변환 규칙:**

- seconds → nanoseconds: sec × 10⁹
- milliseconds → nanoseconds: ms × 10⁶
- duration = end_time - start_time

### 메시지 형식

**인스턴스 정의:**

| 인스턴스명 | 기호 | 정밀도 | 범위 | 비고 |
|------------|------|--------|------|------|
| **PointCloud** | - | 0.001m | 3D공간 | x,y,z,intensity |
| **Transform** | - | 0.001m/rad | 3D변환 | translation+rotation |
| **Twist** | - | 0.001m/s | 속도 | linear+angular |
| **IMU** | - | 0.001 | 관성 | accel+gyro+mag |

**변환 규칙:**

- Transform: quaternion ↔ rotation matrix
- Twist: cmd_vel → wheel velocities
- PointCloud: sensor frame → map frame
- IMU: raw data → filtered orientation
