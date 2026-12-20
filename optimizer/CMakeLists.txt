add_library(optimize STATIC
        optimize.cpp
        fileHandler.cpp
        optimize_setup.cpp
)

target_include_directories(optimize PUBLIC
        ${PROJECT_SOURCE_DIR}
)
