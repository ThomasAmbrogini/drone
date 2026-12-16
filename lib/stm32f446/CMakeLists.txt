cmake_minimum_required(VERSION 4.0)

set(EXAMPLE_NAME example_stm32f446)

project(${EXAMPLE_NAME}
    LANGUAGES C CXX ASM
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${COCO_C_FLAGS}")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${COCO_C_FLAGS} ${COCO_CXX_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${COCO_LINKER_FLAGS}")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../" "${CMAKE_CURRENT_BINARY_DIR}/coco_lib")

add_executable(${EXAMPLE_NAME}.elf)
target_sources(${EXAMPLE_NAME}.elf
    PRIVATE
        main.cc

        board_${COCO_PLATFORM}.cc
        syscalls.cc
)

target_link_libraries(${EXAMPLE_NAME}.elf
    #TODO: options and warnings
    PRIVATE
        coco
)

target_link_options(${EXAMPLE_NAME}.elf
    PRIVATE
        LINKER:-Map=${EXAMPLE_NAME}.map
)

if (COCO_LINKER_FILE_PATH)
    target_link_options(${EXAMPLE_NAME}.elf
        PRIVATE
            -T${COCO_LINKER_FILE_PATH}
    )
endif()
