

set(NK_COMMON_COMPILE_OPTIONS
    -O2 
    -g3 
    -Wall 
    -Wextra 
    --target=riscv64 
    -fno-stack-protector 
    -ffreestanding 
    -fno-exceptions
    -nostdlib)

set(NK_COMMON_LINK_OPTIONS 
    -O2 -g3 -Wall -Wextra --target=riscv64 -fno-stack-protector -ffreestanding -nostdlib)
