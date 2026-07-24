set(IMGUI_REFLECT_TAG "v1.91.6")
message(STATUS "ImGUI tag: ${IMGUI_REFLECT_TAG}")

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG ${IMGUI_REFLECT_TAG}
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(imgui)

add_library(imgui-static STATIC 
            ${imgui_SOURCE_DIR}/imgui.cpp 
            ${imgui_SOURCE_DIR}/imgui_demo.cpp 
            ${imgui_SOURCE_DIR}/imgui_draw.cpp 
            ${imgui_SOURCE_DIR}/imgui_tables.cpp 
            ${imgui_SOURCE_DIR}/imgui_widgets.cpp 
            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp 
            ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
            ${imgui_SOURCE_DIR}/backends/imgui_impl_vulkan.cpp
)

set_target_properties(imgui-static PROPERTIES   C_STANDARD 17
                                                CXX_STANDARD 20
                                                CXX_STANDARD_REQUIRED ON
                                                EXPORT_COMPILE_COMMANDS ON
                                                BUILD_TYPE RelWithDebInfo
                                                POSITION_INDEPENDENT_CODE ON)

target_include_directories(imgui-static PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui-static PRIVATE SDL3::SDL3-static Vulkan::Vulkan)

add_library(ImGui::ImGui ALIAS imgui-static)