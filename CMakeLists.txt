cmake_minimum_required(VERSION 3.31)
project(Ecology)

set(CMAKE_CXX_STANDARD 17)

add_executable(Ecology main.cpp Species.cpp Species.h PopulationModel.cpp PopulationModel.h RecordStore.h RecordStore.cpp)

            