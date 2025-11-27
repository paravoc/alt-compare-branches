# ALT Linux Branch Compare

C++ shared library and CLI tool for comparing package branches from ALT Linux repository.

## Build Dependencies

- gcc-c++ - Dependency package for GNU C++ compiler.
- cmake - Cross-platform, open-source make system.
- make - A GNU tool which simplifies the build process for users.
- libcurl-devel - Contains a developer library of functions for sending or
receiving files via various network protocols, including http and ftp.
- jsoncpp-devel - Contains the development headers and library for jsoncpp.

## CLI Usage

```bash
mkdir build && cd build
cmake ..
make
./altlinux-compare-branches sisyphus p11
```
