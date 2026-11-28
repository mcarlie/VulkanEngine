# OBJViewer
file(GLOB EXAMPLES_SOURCES "OBJViewer/*.cpp" "OBJViewer/*.h")
add_executable(OBJViewer ${EXAMPLES_SOURCES})
target_include_directories(OBJViewer PRIVATE "${THIRDPARTY_DIR}/cxxopts-2.2.0" "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(OBJViewer VulkanEngine)

# Triangle
file(GLOB TRIANGLE_SOURCES "Triangle/*.cpp" "Triangle/*.h")
add_executable(Triangle ${TRIANGLE_SOURCES})
target_include_directories(Triangle PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(Triangle VulkanEngine)

# TexturedQuad
file(GLOB TEXTURED_QUAD_SOURCES "TexturedQuad/*.cpp" "TexturedQuad/*.h")
add_executable(TexturedQuad ${TEXTURED_QUAD_SOURCES})
target_include_directories(TexturedQuad PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(TexturedQuad VulkanEngine)
