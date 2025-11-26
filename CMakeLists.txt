cmake_minimum_required(VERSION 3.20)
project(StarVK LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(VULKAN_ROOT "C:/Libs/Vulkan")
set(GLFW_ROOT "C:/Libs/glfw-3.4.bin.WIN64")

include_directories(
    "${VULKAN_ROOT}/Include"
    "${GLFW_ROOT}/include"
)

add_executable(${PROJECT_NAME}
    StarVK/Core/Context.cpp
    StarVK/Tools.cpp
    main.cpp
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE 
    $<$<CONFIG:Debug>:STARVK_DEBUG=1>
)

if(WIN32)
    target_link_libraries(${PROJECT_NAME}
        "${VULKAN_ROOT}/Lib/vulkan-1.lib"
    )
    
    target_link_libraries(${PROJECT_NAME}
        "${GLFW_ROOT}/lib-vc2022/glfw3.lib"
    )
    
    target_link_libraries(${PROJECT_NAME}
        kernel32
        user32
        gdi32
        shell32
        ole32
        oleaut32
        uuid
        dwmapi
        advapi32
    )
    
endif()

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

target_link_directories(${PROJECT_NAME} PRIVATE
    "${VULKAN_ROOT}/Lib"
    "${GLFW_ROOT}/lib-vc2022"
)