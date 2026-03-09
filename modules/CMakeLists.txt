cmake_minimum_required(VERSION 3.22)
project(module LANGUAGES C CXX ASM)

file(GLOB MODULE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*/*.cpp"
)

# Keep parity with upstream layout where demo sources may coexist.
list(FILTER MODULE_SOURCES EXCLUDE REGEX ".*example_usage\\.cpp$")

if(MODULE_SOURCES)
    add_library(${PROJECT_NAME} STATIC)
    target_sources(${PROJECT_NAME} PRIVATE ${MODULE_SOURCES})

    if(TARGET xr)
        target_link_libraries(${PROJECT_NAME} PUBLIC xr)
        target_include_directories(${PROJECT_NAME} PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}
            $<TARGET_PROPERTY:xr,INTERFACE_INCLUDE_DIRECTORIES>
        )
    else()
        target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
    endif()
else()
    # Stage A: no module cpp yet. Use INTERFACE to keep configure/build healthy.
    add_library(${PROJECT_NAME} INTERFACE)
    target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
    if(TARGET xr)
        target_link_libraries(${PROJECT_NAME} INTERFACE xr)
        target_include_directories(${PROJECT_NAME} INTERFACE
            $<TARGET_PROPERTY:xr,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
endif()
