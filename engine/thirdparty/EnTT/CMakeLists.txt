set(ENTT_REFLECT_TAG "v3.16.0")
message(STATUS "EnTT tag: ${ENTT_REFLECT_TAG}")

FetchContent_Declare(
    EnTT
    GIT_REPOSITORY https://github.com/skypjack/entt.git
    GIT_TAG ${ENTT_REFLECT_TAG}
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(EnTT)