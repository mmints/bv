cmake_minimum_required(VERSION 3.7)
project(BV)

set(CMAKE_CXX_STANDARD 11)

set(SOURCE_FILES
        BUILD_CLI/executables/beginning/cmake_install.cmake
        BUILD_CLI/executables/beginning/Makefile
        BUILD_CLI/executables/histogram/cmake_install.cmake
        BUILD_CLI/executables/histogram/Makefile
        BUILD_CLI/libraries/CG1_Tools/cmake_install.cmake
        BUILD_CLI/libraries/CG1_Tools/Makefile
        BUILD_CLI/libraries/CVK_1_Minimal/cmake_install.cmake
        BUILD_CLI/libraries/CVK_1_Minimal/Makefile
        BUILD_CLI/libraries/SimpleImage/cmake_install.cmake
        BUILD_CLI/libraries/SimpleImage/Makefile
        BUILD_CLI/cmake_install.cmake
        BUILD_CLI/CMakeCache.txt
        BUILD_CLI/Makefile)

add_executable(BV ${SOURCE_FILES})