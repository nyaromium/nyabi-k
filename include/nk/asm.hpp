
#pragma once

#include "nk/types.hpp"

namespace nk
{

struct SBIReturn
{
    long error;
    long value;
};

SBIReturn sbi_call(long arg0, //
                   long arg1,
                   long arg2,
                   long arg3,
                   long arg4,
                   long arg5,
                   long fid,
                   long eid);

nk::register_type read_sstatus();
void              set_sstatus(nk::register_type x);   // set bits
void              unset_sstaus(nk::register_type x);  // clear bits
void              write_sstatus(nk::register_type x); // write whole register

nk::register_type read_sie();
void              write_sie(nk::register_type x);

nk::register_type read_stvec();
void              write_stvec(nk::register_type x);

} // namespace nk