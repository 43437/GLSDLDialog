cmake_minimum_required(VERSION 3.10)

set(PROJ_NAME GLSDLDialog)
project(${PROJ_NAME})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SDL3_ROOT ${CMAKE_CURRENT_LIST_DIR}/SDL3-3.2.10)
set(SDL3_ttf_ROOT ${CMAKE_CURRENT_LIST_DIR}/SDL3_ttf-3.1.0)
set(GLAD_ROOT ${CMAKE_CURRENT_LIST_DIR}/glad)
set(FREETYPE_ROOT ${CMAKE_CURRENT_LIST_DIR}/freetype)
set(SDL3_image_ROOT ${CMAKE_CURRENT_LIST_DIR}/SDL3_image-3.2.4)

list(APPEND EXT_LIB_INC ${SDL3_ROOT}/include)
list(APPEND EXT_LIB_INC ${SDL3_ttf_ROOT}/include)
list(APPEND EXT_LIB_INC ${GLAD_ROOT}/include)
list(APPEND EXT_LIB_INC ${CMAKE_CURRENT_LIST_DIR})
list(APPEND EXT_LIB_INC ${FREETYPE_ROOT}/include)
list(APPEND EXT_LIB_INC ${SDL3_image_ROOT}/include)

list(APPEND EXT_LIB_DIR ${SDL3_ROOT}/lib/x86)
list(APPEND EXT_LIB_DIR ${SDL3_ttf_ROOT}/lib/x86)
list(APPEND EXT_LIB_DIR "${FREETYPE_ROOT}/release dll/win32")
list(APPEND EXT_LIB_DIR ${SDL3_image_ROOT}/lib/x86)

list(APPEND EXT_LIB SDL3)
list(APPEND EXT_LIB SDL3_ttf)
list(APPEND EXT_LIB SDL3_image)
list(APPEND EXT_LIB freetype)

file(GLOB_RECURSE SRC_FILES 
		${CMAKE_CURRENT_LIST_DIR}/src/*.cpp
		)

list(APPEND SRC_FILES ${CMAKE_CURRENT_LIST_DIR}/glad/src/gl.c)

link_directories(
	${EXT_LIB_DIR}
)

# 添加源文件
add_executable(${PROJ_NAME}
    ${SRC_FILES}
)

# 包含目录
target_include_directories(${PROJ_NAME} PRIVATE 
    ${EXT_LIB_INC}
)

# 链接库
target_link_libraries(${PROJ_NAME} PRIVATE
    ${EXT_LIB}
    opengl32
)

install(FILES ${SDL3_ROOT}/lib/x86/SDL3.dll DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/Debug)
install(FILES ${SDL3_ttf_ROOT}/lib/x86/SDL3_ttf.dll DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/Debug)
install(FILES ${SDL3_image_ROOT}/lib/x86/SDL3_image.dll DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/Debug)
install(FILES "${FREETYPE_ROOT}/release dll/win32/freetype.dll" DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/Debug)
install(DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/fonts/ DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/fonts)
install(DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/shaders/ DESTINATION ${CMAKE_CURRENT_LIST_DIR}/build/shaders)