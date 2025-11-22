file(GLOB EXAMPLES LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/*")

foreach(EX_DIR ${EXAMPLES})
    if(IS_DIRECTORY "${EX_DIR}")
        get_filename_component(EX_NAME "${EX_DIR}" NAME)
        file(GLOB SRC "${EX_DIR}/*.cpp")

        add_executable(${EX_NAME} ${SRC})
        target_link_libraries(${EX_NAME} PRIVATE ct_fsm)
    endif()
endforeach()
