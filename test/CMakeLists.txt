# Where the executables end up. Multi-config generators (Visual Studio, Ninja
# Multi-Config) append a per-config subdirectory to RUNTIME_OUTPUT_DIRECTORY.
# Staged data goes next to the executables, so the runtime can resolve ./assets
# relative to the executable.
set(XE_BIN_DIR "${CMAKE_BINARY_DIR}")
if(CMAKE_CONFIGURATION_TYPES)
    set(XE_BIN_DIR "${CMAKE_BINARY_DIR}/$<CONFIG>")
endif()

# Content owned by this project (downloaded demos, not versioned). It is staged
# next to the executable as assets/ and mounted by xe_assets as its own root
# once the virtual filesystem exists.
set(XE_XET_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/assets")

add_executable(xet)

set_target_properties(xet PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

target_sources(xet PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/xe_spine.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/xe_spine.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/xe_nuklear.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/xe_nuklear.h
)

target_include_directories(xet PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/extern/include
    ${CMAKE_SOURCE_DIR}/extern/llulu/include
    ${CMAKE_SOURCE_DIR}/extern/spine/spine-c/include
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(xet PRIVATE
    xe
    xe_extern
    glfw
    spine-c
)

install(TARGETS xet RUNTIME DESTINATION . COMPONENT Runtime)
install(DIRECTORY "${CMAKE_SOURCE_DIR}/datafiles/" DESTINATION "assets/builtin" COMPONENT Runtime)

install(DIRECTORY "${XE_XET_ASSETS}/" DESTINATION "assets" COMPONENT Demo OPTIONAL)

add_executable(hello)

set_target_properties(hello PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

target_sources(hello PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hello.c
)

target_include_directories(hello PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/extern/include
    ${CMAKE_SOURCE_DIR}/extern/llulu/include
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(hello PRIVATE
    xe
    xe_extern
    glfw
)

# Stage source data next to the executables, mirroring the runtime layout:
#   datafiles/  -> <exe dir>/assets/builtin
#   test/assets -> <exe dir>/assets/
#   test/data   -> <exe dir>/testdata/   (only if it exists)
# An ALL custom target instead of POST_BUILD so that editing a shader or adding
# an asset is picked up on the next build, even when nothing needs relinking.
set(XE_STAGE_PAIRS
    "${CMAKE_SOURCE_DIR}/datafiles|assets/builtin"
    "${XE_XET_ASSETS}|assets"
    "${CMAKE_CURRENT_SOURCE_DIR}/data|testdata"
)

set(xe_stage_commands)
foreach(pair IN LISTS XE_STAGE_PAIRS)
    string(REPLACE "|" ";" pair "${pair}")
    list(GET pair 0 src)
    list(GET pair 1 dst)
    if(EXISTS "${src}")
        list(APPEND xe_stage_commands
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${src}"
                "${XE_BIN_DIR}/${dst}"
        )
    endif()
endforeach()

add_custom_target(xe_stage_assets ALL ${xe_stage_commands}
    COMMENT "Staging assets next to the executables"
    VERBATIM
)

add_dependencies(xet xe_stage_assets)
add_dependencies(hello xe_stage_assets)
