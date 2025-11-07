# UI Layer - Qt-based user interface components
# This layer depends on Core and Report layers but they don't depend on UI

# UI source files
set(UI_SOURCES
    MainWindow.cpp
    ChartWidget.cpp
    StrategyParameterDialog.cpp
)

set(UI_HEADERS
    MainWindow.h
    ChartWidget.h
    StrategyParameterDialog.h
)

set(UI_FORMS
    mainwindow.ui
)

# Note: These are included in the main executable, not a separate library
# See parent CMakeLists.txt for qt_add_executable()
