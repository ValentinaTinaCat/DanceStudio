cmake_minimum_required(VERSION 3.20)

project(database_tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Подключаем GoogleTest
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# ==============================================================================
# СБОРКА БИБЛИОТЕКИ РЕПОЗИТОРИЕВ (СЕРВИСНЫЙ СЛОЙ)
# ==============================================================================

# Добавляем исходники репозиториев и сгенерированные файлы ODB.
# ВАЖНО: Если у вас файлы ODB называются иначе (например, .ixx или .cpp), 
# замените расширения ниже на ваши.
add_library(database_repos
        service/client_repository.cpp
        service/dance_style_repository.cpp
        service/booking_repository.cpp
        
        # Сгенерированные ODB файлы (раскомментируйте и поправьте пути, если они есть)
        # service/client-odb.cxx
        # service/dance_style-odb.cxx
        # service/booking-odb.cxx
)

# Указываем CMake, где искать заголовочные файлы
target_include_directories(database_repos PUBLIC 
        "${CMAKE_CURRENT_SOURCE_DIR}/service"
        # Если ODB и Boost не в системных путях, добавьте их сюда:
        # "C:/путь/к/odb/include"
        # "C:/путь/к/boost"
)

# Линкуем библиотеки ODB и PostgreSQL.
# Если CMake их не находит, вам нужно будет прописать target_link_directories
# с путями к вашим .lib файлам (например, "C:/ODB/lib64").
target_link_libraries(database_repos PUBLIC 
        odb 
        odb-pgsql
)

# ==============================================================================
# СБОРКА ТЕСТОВ
# ==============================================================================

# Обратите внимание: файл лежит в папке test, а внутри него уже есть #include "../service/..."
add_executable(repository_tests 
        test/tests.cpp
)

# Привязываем тесты к библиотеке и GoogleTest
target_link_libraries(repository_tests PRIVATE 
        database_repos
        GTest::gtest
        GTest::gtest_main
)

# Настройка для MinGW (чтобы DLL-ки находились при запуске тестов)
include(GoogleTest)
if (MINGW)
    get_filename_component(MINGW_RUNTIME_DIRECTORY "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set_property(TARGET repository_tests PROPERTY TEST_LAUNCHER
            "${CMAKE_COMMAND};-E;env;PATH=${MINGW_RUNTIME_DIRECTORY}")
endif ()

gtest_discover_tests(repository_tests)