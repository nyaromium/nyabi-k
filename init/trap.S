.section .text.entry 
.globl __trap

.align 4 # 4K 페이지 정렬
__trap:
    addi sp, sp, -288

    sd x1, 40(sp)
    sd x2, 48(sp)
    sd x3, 56(sp)
    sd x4, 64(sp)
    sd x5, 72(sp)
    sd x6, 80(sp)
    sd x7, 88(sp)
    sd x8, 96(sp)
    sd x9, 104(sp)
    sd x10, 112(sp)
    sd x11, 120(sp)
    sd x12, 128(sp)
    sd x13, 136(sp)
    sd x14, 144(sp)
    sd x15, 152(sp)
    sd x16, 160(sp)
    sd x17, 168(sp)
    sd x18, 176(sp)
    sd x19, 184(sp)
    sd x20, 192(sp)
    sd x21, 200(sp)
    sd x22, 208(sp)
    sd x23, 216(sp)
    sd x24, 224(sp)
    sd x25, 232(sp)
    sd x26, 240(sp)
    sd x27, 248(sp)
    sd x28, 256(sp)
    sd x29, 264(sp)
    sd x30, 272(sp)
    sd x31, 280(sp)

    csrr t0, sepc    
    csrr t1, scause  
    csrr t2, stval   
    csrr t3, sstatus

    sd t0, 0 (sp) 
    sd t1, 8 (sp) 
    sd t2, 16(sp) 
    sd t3, 24(sp) 

    mv a0, sp

    call trap_handler

    ld x1, 40(sp)
    ld x2, 48(sp)
    ld x3, 56(sp)
    ld x4, 64(sp)
    ld x5, 72(sp)
    ld x6, 80(sp)
    ld x7, 88(sp)
    ld x8, 96(sp)
    ld x9, 104(sp)
    ld x10, 112(sp)
    ld x11, 120(sp)
    ld x12, 128(sp)
    ld x13, 136(sp)
    ld x14, 144(sp)
    ld x15, 152(sp)
    ld x16, 160(sp)
    ld x17, 168(sp)
    ld x18, 176(sp)
    ld x19, 184(sp)
    ld x20, 192(sp)
    ld x21, 200(sp)
    ld x22, 208(sp)
    ld x23, 216(sp)
    ld x24, 224(sp)
    ld x25, 232(sp)
    ld x26, 240(sp)
    ld x27, 248(sp)
    ld x28, 256(sp)
    ld x29, 264(sp)
    ld x30, 272(sp)
    ld x31, 280(sp)

    # CSR 복원
    ld t0, 0(sp)
    ld t1, 8(sp)
    ld t2, 16(sp)
    ld t3, 24(sp)
    csrw sepc, t0
    csrw scause, t1
    csrw stval, t2
    csrw sstatus, t3

    addi sp, sp, 288

    sret


