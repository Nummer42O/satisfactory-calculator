cmake_minimum_required(VERSION 3.16)
project(satisfactory-calculator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(_recipe_resources "${CMAKE_SOURCE_DIR}/resources/recipes.json")


FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(json)

add_executable(main-gui)
target_compile_options(main-gui
  PUBLIC
    -Wall -Wextra -Wpedantic -Werror
)
target_link_libraries(main-gui
  PUBLIC
    nlohmann_json::nlohmann_json
)
target_compile_definitions(main-gui
  PUBLIC
    RESOURCE_PATH="${_recipe_resources}"
)
add_executable(main-cli)
target_compile_options(main-cli
  PUBLIC
    -Wall -Wextra -Wpedantic -Werror
)
target_link_libraries(main-cli
  PUBLIC
    nlohmann_json::nlohmann_json
)
target_compile_definitions(main-cli
  PUBLIC
    RESOURCE_PATH="${_recipe_resources}"
)
add_subdirectory(src)
