# 한국어

[中文](README.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

## 용도

이미 계산된 연·월·일 간지(중국어 문자열, 예: `庚申`)와 시각(0–23시)을 입력받아 사주팔자(팔자)를 구하고, 시지와 시간(시 천간)을 채워 넣습니다. 예: 연 `庚申`, 월 `戊寅`, 일 `癸丑`, 시각 `3`을 입력하면 "庚申 戊寅 癸丑 甲寅"이 출력됩니다.

## 빌드 및 환경 요구 사항

### 라이브러리 요구 사항

* libiconv - 문자 집합 변환에 필요하며 필수입니다.

*아래 두 라이브러리는 테스트 타깃을 빌드할 때만 필요합니다*

* sqlite3 - sqlite3 데이터베이스에서 음력 날짜를 조회합니다. 테스트 케이스가 대조 데이터를 얻기 위해 calendar.db를 읽으므로 테스트 타깃에서만 필요합니다.
* googletest - 테스트 타깃을 빌드할 때 필요한 테스트 프레임워크입니다.

### 빌드 단계

패키지 관리자로 vcpkg가 프로젝트 서브모듈로 추가되어 있으며, 의존 라이브러리는 저장소 루트의 [vcpkg.json](vcpkg.json)에 명시되어 있습니다. 가장 간단한 방법은 `CMAKE_TOOLCHAIN_FILE`을 서브모듈의 vcpkg.cmake로 지정하여 의존 라이브러리를 자동으로 다운로드, 설치, 빌드하는 것입니다.

1. 프로젝트를 로컬에 클론하고 서브모듈을 초기화합니다.

```bash
git clone https://github.com/mattxlee/eightwords && cd eightwords && git submodule update --init
```

2. vcpkg를 패키지 관리자로 사용하여 CMake가 현재 플랫폼용 빌드 파일을 구성하도록 합니다.

  * 아래 명령은 프로젝트 루트에 `build` 디렉터리를 생성하며 모든 빌드 출력은 그곳에 저장됩니다.
  * 테스트 타깃을 빌드하지 않으려면 `-DBUILD_TEST=1`을 제거하세요.

```bash
cmake . -B build -DCMAKE_TOOLCHAIN_FILE=`pwd`/vcpkg/scripts/buildsystems/vcpkg.cmake -DBUILD_TEST=1
```

3. 아래 명령으로 빌드합니다. `-j7`은 CPU 과열을 막기 위해 조절하세요🙈

```bash
cmake --build build -j7
```

참고: 최적화 없이 디버그 정보가 포함된 버전을 빌드하려면 구성 시 `-DCMAKE_BUILD_TYPE=Debug`를 추가하세요.

## 사용 방법

1. 라이브러리 관련 모든 심볼은 `l4w` 네임스페이스에 있습니다.
2. 사주팔자 변환 객체는 [include/eightwords.h](include/eightwords.h)를 참고하세요. 메서드는 `Table8x2::analyze` 하나뿐이며, 인자는 연·월·일 간지 문자열(각각 중국어 두 글자)과 시각(0–23)입니다.
3. 이 라이브러리는 음력 변환 기능을 제공하지 않지만, 약 10년 분량의 양력·음력 대조표를 담은 sqlite3 형식 데이터베이스 [data/calendar.db](data/calendar.db)를 제공합니다.
4. 자세한 내용은 [test/test.cpp](test/test.cpp)를 참고하세요.

## 참고

* 23시(야자시)와 0시는 모두 당일 일주의 일간을 기준으로 시간을 계산하며, "야자시에 일주를 바꾸는" 처리는 하지 않습니다. 유파에 따라 필요하다면 호출 측에서 먼저 일주를 조정하세요.

덧붙임: 원래는 중국 음력 변환 기능도 넣으려 했지만 사주 계산과 크게 관련이 없다고 판단하여 제거했고, 명식 계산 프로그램의 결과 검증용으로 오래된 데이터베이스만 남겨 두었습니다👏.
