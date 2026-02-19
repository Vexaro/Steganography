cmake_minimum_required(VERSION 3.10)
project(SteganographyApp)

set(OpenGL_GL_PREFERENCE GLVND)

set(CMAKE_CXX_STANDARD 17)
# Знаходимо системні бібліотеки
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)


set(PROJECT_SOURCES
    src/main.cpp
    src/ui.cpp
    src/ui.h
)

# Список файлів ImGui
set(IMGUI_FILES
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_demo.cpp
    imgui/imgui_impl_glfw.cpp
    imgui/imgui_impl_opengl3.cpp
)

# Встановлюємо шлях для виконуваного файлу
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

add_executable(SteganographyApp ${PROJECT_SOURCES} ${IMGUI_FILES})

# Підключаємо шляхи до заголовків
target_include_directories(SteganographyApp PRIVATE imgui)

# Лінкуємо бібліотеки
target_link_libraries(SteganographyApp PRIVATE OpenGL::GL glfw)
