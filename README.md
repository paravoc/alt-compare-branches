# ALT Linux Branch Compare

C++ shared library and CLI tool for comparing package branches from ALT Linux repository.

## Build Dependencies

- gcc-c++ - Dependency package for GNU C++ compiler.
- cmake - Cross-platform, open-source make system.
- make - A GNU tool which simplifies the build process for users.
- libcurl-devel - Contains a developer library of functions for sending or
receiving files via various network protocols, including http and ftp.
- jsoncpp-devel - Contains the development headers and library for jsoncpp.

# CLI Usage

```bash
./package-comparator <branch1> <branch2> <output_file>
```
## Examples
```
./package-comparator p10 p9 comparison.json
./package-comparator sisyphus p11 result.json
./package-comparator p9 p10 output.json
```
# Instalation
## Install Dependencies
```
sudo apt-get install g++ cmake make libcurl-devel jsoncpp-devel
```
## Build from Source
```
git clone https://github.com/paravoc/alt-compare-branches.git
cd alt-compare-branches
mkdir build && cd build
cmake .. && make  
```
# Container Usage
## Build with Podman
```
sudo podman build -t branch-comparator .
sudo podman run --rm branch-comparator
```
## Custom Branches in Container
```
sudo podman run --rm branch-comparator ./build/package-comparator sisyphus p11 /app/custom_result.json
```

# Library Usage
The project provides a shared library `libpackagecompare.so` that can be used in other C++ projects.

# Output Format
```
{
  "x86_64": {
    "newer_in_first": [
      {
        "name": "package-name4",
        "first_version": "1.2.3-alt1",
        "second_version": "1.0.0-alt1"
      }
    ],
    "newer_in_second": [
      {
        "name": "package-name5",
        "first_version": "1.0.0-alt1",
        "second_version": "2.0.0-alt1"
      }
    ]
    "only_in_first": [
      "package-name1",
      "package-name2"
    ],
    "only_in_second": [
      "package-name3"
    ],
    
  }
}
```
# Project Structure
```
alt-compare-branches/
├── CMakeLists.txt
├── Containerfile
├── include/
│   ├── api.hpp
│   ├── comparator.hpp
│   └── packet.hpp
├── src/
│   ├── lib/
│   │   ├── api.cpp
│   │   ├── comparator.cpp
│   │   └── packet.cpp
│   └── cli/
│       └── main.cpp
└── README.md
```
