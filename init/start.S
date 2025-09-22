.section .text.entry
.globl _start

.align 4 # 4K 페이지 정렬
_start:
    # 스택 포인터 설정 (예: 16KB 스택)

    la sp, stack_top

    # C++ 커널 함수 호출
    call kinit

halt:
    j halt

.section .bss

stack_bottom:
    .space 4096   # 16 KB 스택

stack_top: