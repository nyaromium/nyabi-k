// nk/interrupt.cpp

#include "nk/interrupt.hpp"
#include "nk/asm.hpp"
#include "nk/constants.hpp"

namespace nk
{

InterruptGuard::InterruptGuard() //
    : m_previous(nk::read_sstatus())
{
    nk::unset_sstaus(nk::SIE_BIT);
}

InterruptGuard::~InterruptGuard()
{
    nk::set_sstatus(nk::SIE_BIT);
}

} // namespace nk