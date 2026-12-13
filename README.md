# AHC Library

AtCoder Heuristic Contest에서 필요한 C++23 코드를 헤더 단위로 가져와 쓰는 예제입니다. C++ 표준 라이브러리에만 의존합니다. 제출 파일을 합칠 때는 Python 3.10 이상을 사용합니다.

## 구성

| 헤더 | 용도 |
|---|---|
| [rect.hpp](include/ahc/rect.hpp) | 정수 직사각형의 넓이, 점 포함, 겹침. 오른쪽과 아래 경계는 제외합니다. |
| [timer.hpp](include/ahc/timer.hpp) | 단조 시계로 경과 밀리초, 시간 예산 대비 진행률 측정 |
| [random.hpp](include/ahc/random.hpp) | 시드를 명시하는 난수 생성기. 같은 실행 환경에서 탐색 과정을 재현할 수 있습니다. |
| [annealing.hpp](include/ahc/annealing.hpp) | 담금질 탐색의 기하 냉각과 후보 수락 판단. 개선량이 양수일수록 좋습니다. |

[작은 최적화 예제](examples/demo.cpp)에서 상태, 비용 함수, 이웃 생성, 최선 해 보관을 확인할 수 있습니다. 실제 문제의 점수식과 탐색 전략은 문제별 풀이에 둡니다.

## 로컬 개발

`AHC_LIB`, `AHC_TEST`, `AHC001`을 같은 상위 폴더에 두고, 아래 명령은 `AHC_LIB`에서 실행합니다. Windows에서 기존 테스트 환경의 컴파일러를 쓰려면 현재 PowerShell 세션에만 다음 경로를 추가합니다.

```powershell
$env:Path = (Resolve-Path ..\AHC_TEST\.ahc\mingw64\bin).Path + ";" + $env:Path
g++ -std=gnu++23 -O2 -Wall -Wextra tests/check.cpp -o check.exe
.\check.exe
g++ -std=gnu++23 -O2 examples/demo.cpp -o demo.exe
.\demo.exe
```

테스트가 모두 통과하면 `check.exe`는 출력 없이 종료합니다.

각 문제의 `main.cpp`에서 사용할 헤더만 포함하세요. 기존에 같은 이름의 타입을 선언했다면 중복 선언을 정리하세요.

```cpp
#include "../AHC_LIB/include/ahc/rect.hpp"
#include "../AHC_LIB/include/ahc/annealing.hpp"

using ahc::Rect;
```

예를 들어 AHC001의 기존 `struct Rect` 선언을 위의 `using`으로 대체할 수 있습니다. `area()`는 부호 없는 64비트 정수를 반환합니다. 부호 있는 자료형과 뺄셈을 할 때는 차이가 음수가 될 수 있는지 확인하고 먼저 적절한 자료형으로 변환하세요.

## 제출 파일 생성

과거 문제 연습에서는 Git 없이 실행할 수 있습니다. 첫 줄은 합치기 도구 자체를 점검할 때 사용합니다. 나머지는 풀이에 헤더를 적용한 뒤 실행합니다.

```powershell
.\bundle.cmd examples\demo.cpp -o submit.cpp --practice
.\bundle.cmd ..\AHC001\main.cpp -o ..\AHC001\submit.cpp --practice
..\AHC_TEST\ahc.cmd run 1 -s ..\AHC001\submit.cpp -c 0-4
```

GitHub 공개 후에는 `OWNER`와 저장소 이름을 실제 값으로 바꿔 실행합니다. Git이 필요합니다.

```powershell
.\bundle.cmd ..\AHC001\main.cpp -o ..\AHC001\submit.cpp --repo OWNER/ahc-library
```

- 현재 커밋과 각 헤더의 내용을 비교하고 해당 헤더 바로 위에 GitHub 커밋 고정 링크를 기록합니다. GitHub에 접속하거나 업로드하지 않습니다. 저장소 이름, 커밋 공개 여부와 시점은 직접 확인하세요.
- 다른 운영체제에서는 `python3 tools/bundle.py` 뒤에 같은 인수를 붙입니다. 기존 풀이 파일은 덮어쓰지 않습니다. 출력은 별도 경로로 지정합니다.
- 한 줄에 하나씩 작성한 조건 없는 상대 경로 `#include "…"`만 지원합니다. 표준 헤더는 그대로 두고 `include/ahc/` 안의 `.hpp` 파일만 한 번씩 삽입합니다. 매크로, 주석 블록, 조건부 컴파일 안에 로컬 include를 넣지 마세요. 생성한 파일도 다시 컴파일하고 테스트하세요.

## 공개와 대회 규정

이 예제는 생성형 AI로 작성되었습니다. 대회에 사용할 버전은 시작 전 공개하고 공개 시점을 확인할 수 있는 기록을 남기세요. 단기 AHC 및 2개 부문으로 운영되는 장기 AHC의 Human Only 부문에서 대회 전에 AI로 만든 코드를 사용할 때는 사전 공개와 제출 코드 해당 부분의 출처 URL이 필요합니다. 대회마다 참가 부문과 최신 규정을 확인하세요. 진행 중인 풀이와 실험 결과는 이 저장소에 올리지 마세요.

[공통 규정](https://info.atcoder.jp/overview/contest/rules) · [단기 AHC 규정](https://info.atcoder.jp/entry/short-ahc-llm-rules-en) · [장기 AHC 규정](https://info.atcoder.jp/entry/long-ahc-llm-rules-en) · [GitHub 고정 링크](https://docs.github.com/en/repositories/working-with-files/using-files/getting-permanent-links-to-files)
