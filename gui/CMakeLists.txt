add_library(gui STATIC
        gui.cpp
        gui.h
        OptimizationWorker.cpp
        ResultsWidget.cpp
)

target_link_libraries(gui PUBLIC
        Qt6::Widgets
        optimizer
)

target_include_directories(gui PUBLIC
        ${PROJECT_SOURCE_DIR}
)