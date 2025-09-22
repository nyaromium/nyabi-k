
// QEMU 'virt' 머신의 UART 장치가 매핑된 메모리 주소
#define UART_BASE 0x10000000L

#include "nk/interrupt.hpp"
#include "nk/asm.hpp"

#include "nk/utils.hpp"

long
get_time()
{
    long time;
    // 인라인 어셈블리로 time 레지스터 값을 읽어옴
    asm volatile("rdtime %0" : "=r"(time));
    return time;
}

// SBI를 통해 다음 타이머 이벤트를 설정하는 함수
void
set_timer(long time)
{
    // ecall (Environment Call) 명령어를 통해 OpenSBI에 요청
    // a7: SBI 함수 ID (0x54494D45는 Set Timer를 의미)
    // a0: 다음 알람 시간
    asm volatile("li a7, 0x54494D45\n"
                 "li a6, 0\n"
                 "mv a0, %0\n"
                 "ecall\n"
                 :
                 : "r"(time)
                 : "a0", "a6", "a7");
}

extern "C" void
trap_handler(nk::InterruptFrame* frame)
{
    // 지금은 비워두거나, 간단한 메시지만 출력
    nk::putchar('T'); // Trap!
    set_timer(get_time() + 1000000);
}

extern "C" void
kinit()
{
    const char* message = "Hello, RISC-V Kernel!";
    nk::printf("%s", message);

    // 1. Supervisor Timer Interrupt Enable (STIE) 비트 활성화
    // sie 레지스터의 5번 비트를 켠다.
    nk::register_type stie_mask = 1 << 5;
    nk::write_sie(stie_mask);

    // 2. Supervisor Interrupt Enable (SIE) 비트 활성화 (메인 스위치!)
    // sstatus 레지스터의 1번 비트를 켠다.
    nk::register_type sie_mask = 1 << 1;
    nk::set_sstatus(sie_mask);

    // 3. 인터럽트 핸들러 주소 등록
    nk::write_stvec(reinterpret_cast<nk::register_type>(__trap));

    // 2. 약 1초 뒤로 다음 알람을 설정한다 (타이머는 10MHz로 동작한다고 가정)
    long current_time = get_time();
    set_timer(current_time + static_cast<long>(1e6));

    // 4. 인터럽트를 기다리는 무한 루프
    while (true)
    {
        // CPU는 여기서 멈춰 있다가 인터럽트가 발생하면 __trap으로 점프합니다.
        asm volatile("wfi");
    }
}