cmake_minimum_required(VERSION 3.7)
project(bv)

set(CMAKE_CXX_STANDARD 11)

set(SOURCE_FILES
        BV/src/executables/beginning/main.cpp
        BV/src/executables/histogram/main.cpp
        libraries/SimpleImage/SimpleFloatImage.cpp
        libraries/SimpleImage/SimpleFloatImage.h
        libraries/SimpleImage/SimpleGrayImage.cpp
        libraries/SimpleImage/SimpleGrayImage.h
        libraries/SimpleImage/SimpleImage.cpp
        libraries/SimpleImage/SimpleImage.h
        libraries/SimpleImage/SimpleRGBImage.cpp
        libraries/SimpleImage/SimpleRGBImage.h
        libraries/SimpleImage/stb_image.h
        libraries/SimpleImage/tiny_jpeg.h
        libraries/SimpleImage/WindowManager.cpp
        libraries/SimpleImage/WindowManager.h
        resources/balloonTexture.png
        resources/brick.bmp
        resources/checker.bmp
        resources/chuck-flau.pgm
        resources/circle.png
        resources/cube.png
        resources/cv_logo.bmp
        resources/fass.pgm
        resources/FC-Test2.pgm
        resources/grapes2.pgm
        resources/heightmap2.jpg
        resources/lena.pgm
        resources/morphtest.pgm
        resources/sample_sudoku.pgm
        resources/skybox.jpg
        resources/sudoku_zeus_normal_enh.pgm
        resources/uni01.pgm)

add_executable(bv ${SOURCE_FILES})