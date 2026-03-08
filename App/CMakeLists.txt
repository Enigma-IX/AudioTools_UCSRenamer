#
# App
#

file(GLOB_RECURSE SOURCES
    "Source/*.cpp"
    "Source/*.h"
    "Source/*.hpp"
    "Source/*.inl"
)

add_executable(App)

target_sources(App PRIVATE ${SOURCES})

# Match VS filters to directory structure on disk
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${SOURCES})

add_compile_definitions(
    GLFW_INCLUDE_NONE
)

target_link_libraries(App Core imgui Classifier)

target_include_directories(App PRIVATE Source ${CMAKE_SOURCE_DIR}/Classifier/Include)

# Set working directory for VS debugger
set_target_properties(App PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/App"
)