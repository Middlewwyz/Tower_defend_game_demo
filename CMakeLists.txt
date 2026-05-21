cmake_minimum_required(VERSION 3.16)
project(sdl_demo)

# 自动找到所有头文件
include_directories(/opt/homebrew/include)
link_directories(/opt/homebrew/lib)

add_executable(${PROJECT_NAME} main.cpp)

# 链接所有需要的库
target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL2
    SDL2_ttf
    SDL2_image
    SDL2_mixer
    SDL2_gfx
)

# macOS 运行必加
set_target_properties(${PROJECT_NAME} PROPERTIES
    BUILD_WITH_INSTALL_RPATH ON
    INSTALL_RPATH_USE_LINK_PATH ON
)