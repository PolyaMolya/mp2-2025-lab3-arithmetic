cmake_minimum_required(VERSION 3.10)
project(ArithmeticProject)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем директории с заголовочными файлами
include_directories(include)

# Создаем библиотеку из исходных файлов
add_library(postfix_lib STATIC
    src/arithmetic.cpp
    # Добавьте сюда другие .cpp файлы из src, если есть
)

# Добавляем поддиректории
add_subdirectory(samples)
add_subdirectory(test)

# Опционально: включаем тестирование
enable_testing()