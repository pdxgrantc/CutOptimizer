add_library(data STATIC
        data.cpp
        data.h
)

target_include_directories(data PUBLIC
        ${PROJECT_SOURCE_DIR}
)