cmake_minimum_required(VERSION 3.10)
project(PackageComparator)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBCURL REQUIRED libcurl)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)

add_library(packagecompare SHARED
    src/lib/api.cpp
    src/lib/comparator.cpp  
    src/lib/packet.cpp
)

target_include_directories(packagecompare PUBLIC
    include
    PRIVATE
    ${LIBCURL_INCLUDE_DIRS}
    ${JSONCPP_INCLUDE_DIRS}
)

target_link_libraries(packagecompare
    ${LIBCURL_LIBRARIES}
    ${JSONCPP_LIBRARIES}
)

add_executable(package-comparator
    src/cli/main.cpp
)

target_link_libraries(package-comparator packagecompare)

install(TARGETS packagecompare DESTINATION lib)
install(TARGETS package-comparator DESTINATION bin)