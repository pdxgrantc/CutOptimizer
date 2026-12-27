add_library(optimizer STATIC
        optimizer.cpp
        data/data.cpp
)

target_include_directories(optimizer PUBLIC
        ${PROJECT_SOURCE_DIR}
)
