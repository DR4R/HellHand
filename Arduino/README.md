
## 📁 Heand Gear  아두이노 소스 코드 위치 (Source Code)

이 프로젝트의 핵심 소스 코드는 아래 디렉토리에서 확인하실 수 있습니다.

* **메인 소스 양재동 메이커  Ver :**  https://github.com/WeAreHellMaker/HellHand/tree/main/Arduino/FingerHellNano - 전체 로직 및 컴포넌트 포함

### ⚙️ 하드웨어 타입 설정 (Hardware Configuration)

소스 코드 내에서 `HAND_NEWTYPE` 정의를 통해 하드웨어 버전에 맞는 로직을 선택할 수 있습니다.

```cpp
/* Hardware Type Definitions */
#define HAND_NEWTYPE    1    // Aliexpress Base (알리익스프레스 기본형)
#define HAND_NEWTYPE    2    // Wire Open Source (와이어 방식 오픈소스)
#define HAND_NEWTYPE    3    // Wire Upgrade (와이어 개선 버전)
#define HAND_NEWTYPE    4    // Gear karlkwon (기어 방식 karlkwon 버전)

 
* **메인 소스 karlkwon Ver :**  https://github.com/karlkwon/geared_hand - 전체 로직 및 컴포넌트 포함
 

