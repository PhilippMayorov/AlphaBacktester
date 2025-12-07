# Report layer library
add_library(BTS_Report STATIC
    ReportGenerator.h
    ReportGenerator.cpp
    ParameterManager.h
    ParameterManager.cpp
)

target_include_directories(BTS_Report PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link to core layer
target_link_libraries(BTS_Report
    PRIVATE
        BTS_Core
)
