cmake_minimum_required(VERSION 4.2)
project(VectorDinamicCPP_lab07)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(VectorDinamicCPP_lab07
        CustomVector.h
        main.cpp
        Pet.cpp
        Pet.h
        VectDinNewDelete.cpp
        VectDinNewDelete.h
        VectDinSmartPointer.cpp
        VectDinSmartPointer.h
        VectorDinamicTemplate.h)
