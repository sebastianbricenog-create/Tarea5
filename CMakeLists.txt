cmake_minimum_required(VERSION 3.10)
project(Tarea5_Patrones)

set(CMAKE_CXX_STANDARD 17)
find_package(Threads REQUIRED)

# Ejercicio 1: Singleton
add_executable(ejercicio1 Ej1.cpp)
target_link_libraries(ejercicio1 PRIVATE Threads::Threads)

# Ejercicio 2: Observer
add_executable(ejercicio2 Ej2.cpp)

# Ejercicio 3: Composite
add_executable(ejercicio3 Ej3.cpp)

# Ejercicio 4: Iterator
add_executable(ejercicio4 Ej4.cpp)