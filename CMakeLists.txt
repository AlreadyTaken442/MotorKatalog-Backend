cmake_minimum_required(VERSION 3.10.0)
project(MotorKatalog-Backend VERSION 0.1.0 LANGUAGES C CXX)

add_executable(MotorKatalog-Backend src/main.cpp
    src/database/Database.cpp
    src/database/Database.h
    src/controllers/EngineController.cpp
    src/controllers/EngineController.h
    src/database/EngineRepository.cpp
    src/database/EngineRepository.h
    src/models/Engine.h
    src/services/EngineService.cpp
    src/services/EngineService.h)

