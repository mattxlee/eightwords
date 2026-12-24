# 八字排盘

[中文](#八字排盘) | [English](#english) | [日本語](#日本語) | [한국어](#한국어)

## 用途

将已经排好的年、月、日干支（中文字符串，如 `庚申`）和小时（0–23）进行八字排盘，补齐时辰与时干。例如：输入年 `庚申`、月 `戊寅`、日 `癸丑` 和 `3` 时，将输出：“庚申 戊寅 癸丑 甲寅”

## 编译及环境需求

### 库需求

* libiconv - 字符集转换，此库必须要有

*下方两个库只在要求编译测试目标的时候才需要*

* sqlite3 - 从sqlite3数据库中查询农历日期，测试目标才需要，因为测试用例会读取 calendar.db 来获取对照数据

* googletest - 如果你要编译测试目标的话，那么测试框架库肯定不能少

### 编译步骤

因为已经添加了 vcpkg 作为项目的子模块作为包管理器，并且在项目的根目录下的 [vcpkg.json](vcpkg.json) 文件中已经说明了依赖库，所以最简单的办法就是直接添加 CMAKE_TOOLCHAIN_FILE 指向子模块中的 vcpkg.cmake 来下载、安装和编译。

1. 先将项目克隆到本地，同时也初始化子模块

```bash
git clone https://github.com/mattxlee/eightwords && cd eightwords && git submodule update --init
```

2. 使用 vcpkg 来作为包管理器，让 cmake 脚本开始配置并准备当前平台的编译文件

  * 下方命令会在当前的项目根目录下建立名为 build 的目录，所有编译输出的文件都将存在这个目录下

  * 若不想编译测试目标，可以把 `-DBUILD_TEST=1` 删除

```bash
cmake . -B build -DCMAKE_TOOLCHAIN_FILE=`pwd`/vcpkg/scripts/buildsystems/vcpkg.cmake -DBUILD_TEST=1
```

3. 执行下方的命令开始编译，注意调整 `-j7` 防止 CPU 过热🙈

```bash
cmake --build build -j7
```

注：若要编译非优化且带调试信息的版本，请在配置时添加 `-DCMAKE_BUILD_TYPE=Debug`

## 使用说明

1. 所有的与库相关的符号说明都在命名空间 `l4w` 里

2. 八字排盘的转换对象请查看 [include/eightwords.h](include/eightwords.h)，其实只有一个方法：`Table8x2::analyze`，其参数为年、月、日干支字符串（各两个汉字）以及小时（0–23）

3. 本库并不提供农历转换工具，但是提供了一个数据库，这个数据库中有一段时间（将近十年）的阳历和农历的对照表，保存在 [data/calendar.db](data/calendar.db)，是 sqlite3 格式

4. 具体的细节请参考 [test/test.cpp](test/test.cpp)

## 注

* 23 点（晚子时）与 0 点统一按当日日柱起时干，不做“晚子时换日柱”处理；如有流派需要，请由调用方先行调整日柱。

再注：其实本来想把中文日历转换加上的，但是后来想想这个功能和八字排盘其实没太大关系，所以删除掉了，但是留了一个古老的数据库来作为排盘程序的结果验证👏。

---

# English

## Purpose

Calculate BaZi (Four Pillars of Destiny) from pre-computed year, month, and day sexagenary (Heavenly Stem and Earthly Branch) strings in Chinese (e.g. `庚申`) and an hour (0–23), filling in the hour branch and hour stem. For example, given year `庚申`, month `戊寅`, day `癸丑`, and hour `3`, the output is: "庚申 戊寅 癸丑 甲寅".

## Build and environment requirements

### Library requirements

* libiconv - character set conversion; required.

*The following two libraries are only required when building the test target:*

* sqlite3 - queries lunar calendar dates from a sqlite3 database; only needed by the test target because the test case reads calendar.db for reference data.
* googletest - the test framework required to build the test target.

### Build steps

vcpkg has been added as a project submodule to serve as the package manager, and the dependencies are declared in [vcpkg.json](vcpkg.json) in the repository root. The simplest approach is to point `CMAKE_TOOLCHAIN_FILE` at the vcpkg.cmake in the submodule so that dependencies are downloaded, installed, and built automatically.

1. Clone the project and initialize the submodules:

```bash
git clone https://github.com/mattxlee/eightwords && cd eightwords && git submodule update --init
```

2. Configure CMake with vcpkg as the package manager to generate build files for your platform:

  * The command below creates a `build` directory in the project root; all build outputs go there.
  * Remove `-DBUILD_TEST=1` if you do not want to build the test target.

```bash
cmake . -B build -DCMAKE_TOOLCHAIN_FILE=`pwd`/vcpkg/scripts/buildsystems/vcpkg.cmake -DBUILD_TEST=1
```

3. Build with the following command; adjust `-j7` to avoid overheating your CPU 🙈

```bash
cmake --build build -j7
```

Note: to build an unoptimized version with debug information, add `-DCMAKE_BUILD_TYPE=Debug` when configuring.

## Usage

1. All library-related symbols live in the `l4w` namespace.
2. See [include/eightwords.h](include/eightwords.h) for the BaZi conversion API; there is only one method, `Table8x2::analyze`, whose parameters are the year, month, and day sexagenary strings (two Chinese characters each) and the hour (0–23).
3. This library does not provide lunar calendar conversion, but it includes a sqlite3 database at [data/calendar.db](data/calendar.db) containing roughly ten years of solar/lunar calendar mapping data.
4. See [test/test.cpp](test/test.cpp) for details.

## Notes

* 23:00 (late Zi hour) and 0:00 are both treated as the Zi hour using the same day pillar; no "day pillar rollover at late Zi hour" rule is applied. If your school requires it, adjust the day pillar beforehand on the caller side.

One more note: I originally planned to include Chinese calendar conversion, but later decided it was not very relevant to BaZi calculation, so it was removed; the old database was kept for verifying the charting program's results 👏.

---

# 日本語

## 用途

あらかじめ算出された年・月・日の干支（中国語文字列、例：`庚申`）と時刻（0–23時）から四柱推命（八字）の命式を求め、時支と時干を補完します。例：年 `庚申`、月 `戊寅`、日 `癸丑`、時刻 `3` を入力すると、「庚申 戊寅 癸丑 甲寅」が出力されます。

## ビルドと環境要件

### ライブラリ要件

* libiconv - 文字コード変換。必須です。

*以下の2つのライブラリはテストターゲットをビルドする場合にのみ必要です*

* sqlite3 - sqlite3 データベースから旧暦日付を照会します。テストケースが照合データを取得するために calendar.db を読み込むため、テストターゲットでのみ必要です。
* googletest - テストターゲットをビルドする場合に必要なテストフレームワークです。

### ビルド手順

パッケージマネージャーとして vcpkg をプロジェクトのサブモジュールに追加しており、依存ライブラリはリポジトリ直下の [vcpkg.json](vcpkg.json) に記載しています。サブモジュール内の vcpkg.cmake を `CMAKE_TOOLCHAIN_FILE` に指定するのが最も簡単です。依存ライブラリのダウンロード、インストール、ビルドが自動で行われます。

1. プロジェクトをローカルにクローンし、サブモジュールも初期化します。

```bash
git clone https://github.com/mattxlee/eightwords && cd eightwords && git submodule update --init
```

2. vcpkg をパッケージマネージャーとして CMake を設定し、現在のプラットフォーム用のビルドファイルを生成します。

  * 下記のコマンドはプロジェクトルートに `build` ディレクトリを作成し、すべてのビルド出力はそこに置かれます。
  * テストターゲットをビルドしない場合は `-DBUILD_TEST=1` を削除してください。

```bash
cmake . -B build -DCMAKE_TOOLCHAIN_FILE=`pwd`/vcpkg/scripts/buildsystems/vcpkg.cmake -DBUILD_TEST=1
```

3. 下記のコマンドでビルドします。`-j7` は CPU が過熱しないよう調整してください🙈

```bash
cmake --build build -j7
```

注：最適化なしでデバッグ情報付きの版をビルドする場合は、設定時に `-DCMAKE_BUILD_TYPE=Debug` を追加してください。

## 使い方

1. ライブラリ関連のシンボルはすべて名前空間 `l4w` にあります。
2. 四柱推命の変換オブジェクトは [include/eightwords.h](include/eightwords.h) を参照してください。メソッドは `Table8x2::analyze` の1つだけで、引数は年・月・日の干支文字列（それぞれ中国語2文字）と時刻（0–23）です。
3. このライブラリは旧暦変換機能を提供しませんが、約10年分の新暦・旧暦対照表を収録した sqlite3 形式のデータベース [data/calendar.db](data/calendar.db) を同梱しています。
4. 詳細は [test/test.cpp](test/test.cpp) を参照してください。

## 注

* 23時（晚子時）と0時は、いずれも当日の日柱を用いて時干を求める扱いで、「晚子時に日柱を切り替える」処理は行いません。流派の都合上必要であれば、呼び出し側で事前に日柱を調整してください。

追記：元々は中国暦変換も含める予定でしたが、四柱推命の計算とはあまり関係がないと判断して削除しました。ただし、命式計算プログラムの結果検証用に古いデータベースを残しています👏。

---

# 한국어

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
