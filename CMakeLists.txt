cmake_minimum_required(VERSION 3.25)
project(uin_campus CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(uin_campus_core
    src/version.cpp
  src/tp12_compat.cpp
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
    src/etudiant.cpp
    src/matricule.cpp
    src/promotion.cpp
    src/carte_campus.cpp
    src/ue.cpp
    src/note.cpp
)

target_include_directories(uin_campus_core PUBLIC include)

add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uin_campus_core)
