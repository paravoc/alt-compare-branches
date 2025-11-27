cmake_minimum_required(VERSION 3.10)
project(PackageComparator)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBCURL REQUIRED libcurl)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)

add_executable(package-comparator
    src/lib/main.cpp
    src/lib/api.cpp
    src/lib/packet.cpp  
    src/lib/comparator.cpp
)

target_include_directories(package-comparator PRIVATE
    ${LIBCURL_INCLUDE_DIRS}
    ${JSONCPP_INCLUDE_DIRS}
    include
)

target_link_libraries(package-comparator
    ${LIBCURL_LIBRARIES}
    ${JSONCPP_LIBRARIES}
)

install(TARGETS package-comparator DESTINATION bin)