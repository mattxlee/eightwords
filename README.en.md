# English

[中文](README.md) | [English](README.en.md) | [日本語](README.ja.md) | [한국어](README.ko.md)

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
