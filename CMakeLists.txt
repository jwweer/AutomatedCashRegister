cmake_minimum_required(VERSION 3.16)
project(AutomatedCashRegister LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with code coverage flags" OFF)

add_library(cashier_core
    src/Product.cpp
    src/Cart.cpp
    src/PaymentMethod.cpp
    src/CheckoutService.cpp
    src/DataStorage.cpp
)
target_include_directories(cashier_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(automated_cash_register src/main.cpp)
target_link_libraries(automated_cash_register PRIVATE cashier_core)

enable_testing()
add_executable(cashier_tests tests/tests.cpp)
target_link_libraries(cashier_tests PRIVATE cashier_core)
add_test(NAME cashier_tests COMMAND cashier_tests)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target cashier_core automated_cash_register cashier_tests)
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endforeach()
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

find_package(Qt6 COMPONENTS Widgets QUIET)

if(Qt6_FOUND)
    message(STATUS "Qt6 найден, собираем GUI")
    qt_standard_project_setup()

    qt_add_executable(cashier_gui
        gui/main_gui.cpp
        gui/MainWindow.cpp
    )

    target_link_libraries(cashier_gui PRIVATE cashier_core Qt6::Widgets)
    target_include_directories(cashier_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/gui)

    set_target_properties(cashier_gui PROPERTIES
        MACOSX_BUNDLE ON
    )

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(cashier_gui PRIVATE -Wall -Wextra -Wpedantic)
    endif()
else()
    message(STATUS "Qt6 не найден, GUI не будет собран")
endif()

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    find_program(GCOVR NAMES gcovr HINTS /opt/homebrew/bin /usr/local/bin)
    if(GCOVR)
        add_custom_target(coverage
            COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/coverage
            COMMAND ${GCOVR} --root ${CMAKE_CURRENT_SOURCE_DIR}
                             --filter ${CMAKE_CURRENT_SOURCE_DIR}/src/
                             --txt
                             --html --html-details
                             -o ${CMAKE_CURRENT_BINARY_DIR}/coverage/index.html
            DEPENDS cashier_tests
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            COMMENT "Генерация отчёта покрытия через gcovr"
        )
    else()
        message(STATUS "gcovr не найден — цель coverage не создана. Установите: brew install gcovr")
    endif()
endif()