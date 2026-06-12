# ConsoleMVC PoC

## 구현 순서

| 순번 | POC | 상태 |
|------|-----|------|
| **1** | **ConsoleMVC** ← 현재 | 🔨 |
| 2 | DataPersistence | 대기 |
| 3 | DataMonitor | 대기 |
| 4 | DummyDataGenerator | 대기 |

- 이후 POC들이 본 구현을 참고하므로 MVC 구조와 빌드 규칙을 기준으로 잡는다.

---

## 프로젝트 개요

S-Semi 시료 생산주문관리 시스템의 PoC 1단계.  
MVC 패턴의 구조와 역할 분리를 검증하는 스켈레톤 코드 구현.

- **Repository**: `ConsoleMVC-badgoofy`
- **목적**: Model / Controller / View 패키지 구조 및 역할 분리 검증

---

## 기술 스택

| 항목 | 내용 |
|------|------|
| 언어 | C++20 |
| IDE | Visual Studio 2022 (툴셋 v145) |
| 솔루션 | `ConsoleMVC.slnx` |
| 프로젝트 | `ConsoleMVC.vcxproj` |
| 플랫폼 | x64 / Win32, Debug / Release |
| 테스트 | gmock 1.11.0 (NuGet, `packages\gmock.1.11.0`) |

---

## 아키텍처

```
ConsoleMVC/
├── model/           # 데이터 구조 및 비즈니스 로직
├── view/            # 콘솔 출력 및 사용자 입력 처리
├── controller/      # Model과 View 연결 및 흐름 제어
├── test/            # gmock 기반 단위 테스트
└── main.cpp         # 진입점
```

### 의존 방향 (단방향 엄수)

```
View → Controller → Model
```

- View는 Controller만 호출, Model에 직접 접근 금지
- Controller는 Model을 호출하고 View에 데이터를 전달
- Model은 View·Controller에 의존하지 않음

---

## 역할 정의

| 레이어 | 책임 |
|--------|------|
| **Model** | 데이터 구조 정의, 비즈니스 로직, 상태 관리 |
| **View** | 콘솔 메뉴 출력, 사용자 입력 수신, 결과 표시 |
| **Controller** | 사용자 액션 처리, Model 조작, View 렌더링 지시 |

---

## 구현 범위 (PoC)

- [ ] 메인 메뉴 출력 (View)
- [ ] 메뉴 입력 수신 및 분기 (Controller)
- [ ] 샘플 데이터 모델 정의 (Model)
- [ ] 간단한 CRUD 흐름 시연 (등록 / 목록 조회)
- [ ] gmock 기반 Controller 단위 테스트

---

## 빌드 규칙

- **Debug 빌드 시 단위 테스트 자동 실행**: `main.cpp`의 Debug 조건부 컴파일로 `RUN_ALL_TESTS()` 호출
- **소스 파일 인코딩**: 모든 `.cpp` / `.h` 파일은 **UTF-8 with BOM** (서명 있는 UTF-8) 저장 — 한글 출력 깨짐 방지

```cpp
// main.cpp 구조 예시
int main(int argc, char** argv) {
#ifdef _DEBUG
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
#else
    // 실제 앱 실행
#endif
}
```

---

## 테스트 가이드

- 테스트 파일은 `test/` 디렉토리에 작성
- gmock 헤더: `#include <gmock/gmock.h>`
- gmock은 NuGet으로 설치되어 있으므로 별도 경로 설정 불필요
- Model 인터페이스를 Mock으로 대체하여 Controller 로직을 격리 테스트

---

## 코드 작성 원칙

- MVC 패키지 경계 엄격히 유지
- 각 레이어는 자신의 책임 범위만 처리
- 콘솔 I/O는 View 레이어에만 집중
- 비즈니스 로직은 Model에, 흐름 제어는 Controller에
