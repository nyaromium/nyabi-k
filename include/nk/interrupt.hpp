// nk/interrupt.hpp

#pragma once

#include "nk/types.hpp"

namespace nk
{

struct InterruptFrame
{
    nk::register_type sepc;    // 예외가 발생한 명령어의 주소
    nk::register_type scause;  // 예외 원인
    nk::register_type stval;   // 예외 관련 추가 정보
    nk::register_type sstatus; // 예외 발생 시점의 CPU 상태

    nk::register_type regs[31]; // 31 general registers
};

class InterruptGuard final
{
public:
    InterruptGuard();
    ~InterruptGuard();

public:
    InterruptGuard(InterruptGuard const&)            = delete;
    InterruptGuard& operator=(InterruptGuard const&) = delete;

    InterruptGuard(InterruptGuard&&)                  = delete;
    InterruptGuard& operator=(InterruptGuard const&&) = delete;

private:
    nk::register_type m_previous;
};

} // namespace nk

extern "C" void __trap();