set(SPIRV_REFLECT_EXECUTABLE OFF CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_STATIC_LIB ON CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SPIRV_REFLECT_INSTALL OFF CACHE BOOL "" FORCE)

set(SPIRV_REFLECT_TAG "vulkan-sdk-${Vulkan_VERSION}.0")
message(STATUS "SPIRV-Reflect tag: ${SPIRV_REFLECT_TAG}")

FetchContent_Declare(
    spriv-reflect
    GIT_REPOSITORY https://github.com/KhronosGroup/SPIRV-Reflect.git
    GIT_TAG ${SPIRV_REFLECT_TAG}
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(spriv-reflect)

add_library(Spriv-refrect::Spriv-refrect ALIAS spirv-reflect-static)