# Ищем GoogleTest в системе
find_package(GTest REQUIRED)

# Создаем тестовый исполняемый файл
add_executable(postfix_test
    test_main.cpp
    test_arithmetic.cpp
    test_stack.cpp
)

# Линкуем с библиотекой и GoogleTest
target_link_libraries(postfix_test
    postfix_lib
    GTest::gtest
    GTest::gtest_main
)

# Указываем директории с заголовками
target_include_directories(postfix_test PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# Добавляем тест в CTest
add_test(NAME postfix_test COMMAND postfix_test)