
set (NK_KERNEL_COMPILE_OPTIONS
    -mcmodel=medany
    ${NK_COMMON_COMPILE_OPTIONS}
)

set (NK_KERNEL_LINK_OPTIONS 
    ${NK_COMMON_LINK_OPTIONS} -T ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
    -mcmodel=medany
)

add_executable(kernel 
    start.S 
    trap.S
    context.S
    init.cpp
    asm.cpp
    process.cpp
    interrupt.cpp
    utils.cpp
    kmain.cpp
    string.cpp
)

target_compile_options(kernel 
PUBLIC
    ${NK_KERNEL_COMPILE_OPTIONS}
)

target_link_options(kernel 
PRIVATE 
    ${NK_KERNEL_LINK_OPTIONS}
)

target_include_directories(kernel 
PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(kernel PROPERTIES OUTPUT_NAME "kernel.elf")