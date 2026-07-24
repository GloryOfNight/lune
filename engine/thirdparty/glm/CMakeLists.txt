set(GLM_TAG "1.0.3")

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG ${GLM_TAG}
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glm)

add_library(GLM::GLM ALIAS glm)