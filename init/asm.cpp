
#include "nk/asm.hpp"
namespace nk
{

nk::register_type
read_sstatus()
{
    nk::register_type x{};
    asm volatile("csrr %0, sstatus" : "=r"(x));
    return x;
}

void
set_sstatus(nk::register_type x)
{
    asm volatile("csrs sstatus, %0" : : "r"(x));
}

void
unset_sstaus(nk::register_type x)
{
    asm volatile("csrc sstatus, %0" : : "r"(x));
}

void
write_sstatus(nk::register_type x)
{
    asm volatile("csrw sstatus, %0" : : "r"(x));
}

nk::register_type
read_sie()
{
    nk::register_type x{};
    asm volatile("csrr %0, sie" : "=r"(x));
    return x;
}

void
write_sie(nk::register_type x)
{
    asm volatile("csrw sie, %0" : : "r"(x));
}

nk::register_type
read_stvec()
{
    nk::register_type x{};
    asm volatile("csrr %0, stvec" : "=r"(x));
    return x;
}
void
write_stvec(nk::register_type x)
{
    asm volatile("csrw stvec, %0" : : "r"(x));
}

SBIReturn
sbi_call(long arg0, long arg1, long arg2, long arg3, long arg4, long arg5, long fid, long eid)
{
    register long a0 asm("a0") = arg0;
    register long a1 asm("a1") = arg1;
    register long a2 asm("a2") = arg2;
    register long a3 asm("a3") = arg3;
    register long a4 asm("a4") = arg4;
    register long a5 asm("a5") = arg5;
    register long a6 asm("a6") = fid;
    register long a7 asm("a7") = eid;

    asm volatile("ecall"
                 : "=r"(a0), "=r"(a1)
                 : "r"(a0), "r"(a1), "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a6), "r"(a7)
                 : "memory");

    return {.error = a0, .value = a1};
}
} // namespace nk