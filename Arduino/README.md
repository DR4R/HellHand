
## 📁 Heand Gear  아두이노 소스 코드 위치 (Source Code)

이 프로젝트의 핵심 소스 코드는 아래 디렉토리에서 확인하실 수 있습니다.

### 📍 메인 소스 (양재동 메이커 Ver)
* **Repository:** [GitHub 바로가기](https://github.com/WeAreHellMaker/HellHand/tree/main/Arduino/FingerHellNano)
* **설명:** 프로젝트의 전체 로직, 라이브러리 및 컴포넌트 소스가 포함된 통합 버전입니다.

---

### ⚙️ 하드웨어 타입 설정 (Hardware Configuration)

본 프로젝트는 다양한 하드웨어 구조를 지원합니다. `FingerHellNano.ino` 파일 상단에서 본인의 하드웨어 방식에 맞춰 `HAND_NEWTYPE` 번호를 수정하여 사용하세요.

```cpp
/* 해당되는 하드웨어 타입의 주석을 해제하거나 숫자를 변경하세요 */

#define HAND_NEWTYPE    1    // Aliexpress Base (알리익스프레스 기본형)
#define HAND_NEWTYPE    2    // Wire Open Source (와이어 방식 오픈소스)
#define HAND_NEWTYPE    3    // Wire Upgrade (와이어 개선 버전)
#define HAND_NEWTYPE    4    // Gear karlkwon (기어 방식 karlkwon 버전)

```

### 📍 메인 소스 (karlkwon  Ver)
* **Repository:** [GitHub 바로가기](https://github.com/karlkwon/geared_hand)
* **설명:** 프로젝트의 전체 로직, 라이브러리 및 컴포넌트 소스가 포함된 통합 버전입니다. 

