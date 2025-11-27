cmake_minimum_required(VERSION 3.10)
project(PackageComparator)

set(CMAKE_CXX_STANDARD 11)

# Find libraries
find_package(PkgConfig REQUIRED)
pkg_search_module(LIBCURL REQUIRED libcurl)
pkg_search_module(JSONCPP REQUIRED jsoncpp)

# Add executable
add_executable(package-comparator
    src/main.cpp
    src/api.cpp  
    src/packet.cpp
    src/comparator.cpp
)

# Include directories  
target_include_directories(package-comparator PRIVATE
    ${LIBCURL_INCLUDE_DIRS}
    ${JSONCPP_INCLUDE_DIRS}
    include
)

# Link libraries
target_link_libraries(package-comparator
    ${LIBCURL_LIBRARIES}
    ${JSONCPP_LIBRARIES}
)

# Install
install(TARGETS package-comparator DESTINATION bin)

