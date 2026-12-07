cmake_minimum_required(VERSION 3.20)
project(database_tests)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)
find_package(PostgreSQL REQUIRED)

# Список сущностей (имена файлов без .hxx)
set(ENTITIES client trainer schedule dance_style booking trainerstyles)

# Путь к папке domain относительно test/
set(DOMAIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../domain")

# Список сгенерированных файлов
set(ODB_SOURCES "")
set(ODB_HEADERS "")

foreach(entity ${ENTITIES})
    set(HXX_FILE "${DOMAIN_DIR}/${entity}.hxx")
    set(CXX_FILE "${DOMAIN_DIR}/${entity}-odb.cxx")
    set(HXX_GEN "${DOMAIN_DIR}/${entity}-odb.hxx")
    
    # Добавляем в список
    list(APPEND ODB_SOURCES "${CXX_FILE}")
    list(APPEND ODB_HEADERS "${HXX_GEN}")

    # Кастомная команда: генерация ODB-файла
    add_custom_command(
        OUTPUT "${CXX_FILE}" "${HXX_GEN}"
        COMMAND odb -d pgsql --std c++17 --generate-query --generate-schema --output-dir "${DOMAIN_DIR}" "${HXX_FILE}"
        DEPENDS "${HXX_FILE}"
        COMMENT "Generating ODB code for ${entity}.hxx"
    )
endforeach()

# Создаём библиотеку из ваших репозиториев + сгенерированных файлов
file(GLOB REPO_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../service/*_repository.cpp")

add_library(database_repos
    ${REPO_SOURCES}
    ../repository/Database.cpp
    ${ODB_SOURCES}
)

# Указываем, где искать заголовки
target_include_directories(database_repos PUBLIC 
    ${DOMAIN_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../service
    ${CMAKE_CURRENT_SOURCE_DIR}/../repository
)

# Линкуем ODB и PostgreSQL
target_link_libraries(database_repos PUBLIC 
    odb 
    odb-pgsql
    ${PostgreSQL_LIBRARIES}
)

# Собираем тесты
add_executable(repository_tests 
    tests.cpp
)

target_link_libraries(repository_tests PRIVATE 
    database_repos
    GTest::gtest
    GTest::gtest_main
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(repository_tests)