target_sources(coco
    PRIVATE
        hal_pwm_linux.cc
)

target_include_directories(coco
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
