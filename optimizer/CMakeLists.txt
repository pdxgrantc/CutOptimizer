add_library(optimize STATIC
        optimize.cpp
        fileHandler.cpp
        optimize_setup.cpp
        methods/fewest_panels_used.cpp
        methods/lowest_cost.cpp
)

target_include_directories(optimize PUBLIC
        ${PROJECT_SOURCE_DIR}
)
