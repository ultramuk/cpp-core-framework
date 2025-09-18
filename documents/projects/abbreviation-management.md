# Autonomous Robot 축약어 관리

---

## 1. 축약어 사전

> 자율 로봇 프로젝트에서 사용하는 모든 축약어를 체계적으로 관리합니다. 새로운 팀원도 쉽게 이해할 수 있도록 명확하게 정의하세요.

### 표준 축약어

> 업계에서 널리 사용되는 공통 축약어들

| 축약어 | 전체명 | 설명 | 예시 |
|--------|--------|------|------|
| **API** | Application Programming Interface | 소프트웨어 인터페이스 | api_client |
| **HTTP** | HyperText Transfer Protocol | 웹 통신 프로토콜 | http_server |
| **JSON** | JavaScript Object Notation | 데이터 교환 형식 | json_parser |
| **XML** | eXtensible Markup Language | 마크업 언어 | xml_config |
| **UUID** | Universally Unique Identifier | 고유 식별자 | uuid_generator |

### 도메인 축약어

> 로봇 분야에서 사용되는 전문 축약어들

| 축약어 | 전체명 | 도메인 | 예시 |
|--------|--------|--------|------|
| **IMU** | Inertial Measurement Unit | 센서 | imu_data, ImuSensor |
| **LIDAR** | Light Detection and Ranging | 센서 | lidar_scan, LidarProcessor |
| **SLAM** | Simultaneous Localization and Mapping | 알고리즘 | slam_node, SlamManager |
| **EKF** | Extended Kalman Filter | 필터 | ekf_localization |
| **UKF** | Unscented Kalman Filter | 필터 | ukf_estimator |
| **PID** | Proportional-Integral-Derivative | 제어 | pid_controller |
| **DDS** | Data Distribution Service | 미들웨어 | dds_transport |
| **TF** | Transform | 좌표변환 | tf_broadcaster |
| **URDF** | Unified Robot Description Format | 로봇모델 | urdf_parser |
| **RVIZ** | Robot Visualization | 시각화 | rviz_config |

### 프로젝트 축약어

> 이 자율 로봇 프로젝트에서만 사용하는 고유 축약어들

| 축약어 | 전체명 | 설명 | 예시 |
|--------|--------|------|------|
| **nav** | navigation | 네비게이션 모듈 | nav_controller |
| **cmd** | command | 명령 메시지 | cmd_vel |
| **vel** | velocity | 속도 | linear_vel |
| **pos** | position | 위치 | goal_pos |
| **odom** | odometry | 주행거리 | odom_publisher |
| **cfg** | configuration | 설정 | robot_cfg |
| **msg** | message | 메시지 타입 | custom_msg |
| **srv** | service | 서비스 타입 | robot_srv |

### 금지 축약어

> 모호하거나 혼란을 줄 수 있어 사용을 금지하는 축약어들

| 금지어 | 이유 | 대안 |
|--------|------|------|
| **tmp** | 임시의 정확한 의미 불명확 | temp_buffer, temp_file |
| **mgr** | Manager 축약이 불분명 | manager, handler |
| **ptr** | 포인터 타입 혼동 | pointer |
| **val** | value 축약 모호 | value, measurement |
| **num** | number 축약 모호 | count, index |
| **obj** | object 축약 모호 | object, entity |

## 2. 생성 규칙

> 새로운 축약어를 만들 때 따라야 하는 규칙들

- **최소 길이**: 3글자 이상 (너무 짧으면 의미 불분명)
- **발음 가능**: 읽기 쉬운 형태 (팀 회의에서 말할 수 있어야 함)
- **중복 방지**: 기존 축약어와 충돌하지 않도록 확인
- **의미 명확**: 축약어만 봐도 대략적인 의미 파악 가능
- **일관성**: 비슷한 단어는 비슷한 방식으로 축약 (sensor → sens, controller → ctrl)
