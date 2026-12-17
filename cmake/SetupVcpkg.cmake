find_package(Git REQUIRED)

set(VCPKG_DIR "${CMAKE_SOURCE_DIR}/vcpkg")

# Initialize the vcpkg submodule if it has not been downloaded
if(NOT EXISTS "${VCPKG_DIR}/scripts/buildsystems/vcpkg.cmake")
    message(STATUS "Initializing vcpkg submodule")

    execute_process(
        COMMAND "${GIT_EXECUTABLE}" submodule update --init --recursive -- vcpkg
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# Select the appropriate bootstrap script
if(CMAKE_HOST_WIN32)
    set(VCPKG_EXECUTABLE "${VCPKG_DIR}/vcpkg.exe")
    set(VCPKG_BOOTSTRAP "${VCPKG_DIR}/bootstrap-vcpkg.bat")
else()
    set(VCPKG_EXECUTABLE "${VCPKG_DIR}/vcpkg")
    set(VCPKG_BOOTSTRAP "${VCPKG_DIR}/bootstrap-vcpkg.sh")
endif()

# Bootstrap vcpkg if the executable does not exist
if(NOT EXISTS "${VCPKG_EXECUTABLE}")
    message(STATUS "Bootstrapping vcpkg")

    execute_process(
        COMMAND "${VCPKG_BOOTSTRAP}" -disableMetrics
        WORKING_DIRECTORY "${VCPKG_DIR}"
        COMMAND_ERROR_IS_FATAL ANY
    )
endif()

# Configure the vcpkg toolchain
set(
    CMAKE_TOOLCHAIN_FILE
    "${VCPKG_DIR}/scripts/buildsystems/vcpkg.cmake"
    CACHE FILEPATH "vcpkg toolchain file"
)