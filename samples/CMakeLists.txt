# Исполняемый файл для примера
add_executable(postfix
    main_arithmetic.cpp
)

# Линкуем с библиотекой
target_link_libraries(postfix
    postfix_lib
)

# Указываем директории с заголовками
target_include_directories(postfix PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)