cmake_minimum_required(VERSION 3.19)
project(BacktestTradingSimulator VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6 components
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Charts)

# Enable Qt's automatic MOC, UIC, and RCC processing
qt_standard_project_setup()

# Add subdirectories for each layer
add_subdirectory(core)
add_subdirectory(report)

# Add tests subdirectory (optional, only if testing enabled)
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()

# UI layer executable
qt_add_executable(BacktestTradingSimulator
    MACOSX_BUNDLE
    main.cpp
    ui/MainWindow.h
    ui/MainWindow.cpp
    ui/mainwindow.ui
    ui/StrategyParameterDialog.h
    ui/StrategyParameterDialog.cpp
    ui/ChartWidget.h
    ui/ChartWidget.cpp
)

target_include_directories(BacktestTradingSimulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

# Link Qt libraries and other layers
target_link_libraries(BacktestTradingSimulator
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Charts
        BTS_Core
        BTS_Report
)

# Installation configuration
include(GNUInstallDirs)

install(TARGETS BacktestTradingSimulator
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET BacktestTradingSimulator
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})
