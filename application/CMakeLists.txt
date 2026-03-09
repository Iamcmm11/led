cmake_minimum_required(VERSION 3.22)
project(application LANGUAGES C CXX ASM)

file(GLOB_RECURSE APPLICATION_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

if(APPLICATION_SOURCES)
    add_library(${PROJECT_NAME} STATIC)
    target_sources(${PROJECT_NAME} PRIVATE ${APPLICATION_SOURCES})
    target_include_directories(${PROJECT_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
    )
    if(TARGET managers)
        target_link_libraries(${PROJECT_NAME} PUBLIC managers)
        target_include_directories(${PROJECT_NAME} PUBLIC
            $<TARGET_PROPERTY:managers,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
    if(TARGET module)
        target_link_libraries(${PROJECT_NAME} PUBLIC module)
        target_include_directories(${PROJECT_NAME} PUBLIC
            $<TARGET_PROPERTY:module,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
    if(TARGET xr)
        target_link_libraries(${PROJECT_NAME} PUBLIC xr)
        target_include_directories(${PROJECT_NAME} PUBLIC
            $<TARGET_PROPERTY:xr,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
else()
    add_library(${PROJECT_NAME} INTERFACE)
    target_include_directories(${PROJECT_NAME} INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/..
    )
    if(TARGET managers)
        target_link_libraries(${PROJECT_NAME} INTERFACE managers)
        target_include_directories(${PROJECT_NAME} INTERFACE
            $<TARGET_PROPERTY:managers,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
    if(TARGET module)
        target_link_libraries(${PROJECT_NAME} INTERFACE module)
        target_include_directories(${PROJECT_NAME} INTERFACE
            $<TARGET_PROPERTY:module,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
    if(TARGET xr)
        target_link_libraries(${PROJECT_NAME} INTERFACE xr)
        target_include_directories(${PROJECT_NAME} INTERFACE
            $<TARGET_PROPERTY:xr,INTERFACE_INCLUDE_DIRECTORIES>
        )
    endif()
endif()
