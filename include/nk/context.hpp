
#pragma once

#include "nk/types.hpp"

namespace nk
{

struct Context
{
    nk::register_type ra;
    nk::register_type sp;

    // Callee-saved registers
    nk::register_type s0; // fp
    nk::register_type s1;
    nk::register_type s2;
    nk::register_type s3;
    nk::register_type s4;
    nk::register_type s5;
    nk::register_type s6;
    nk::register_type s7;
    nk::register_type s8;
    nk::register_type s9;
    nk::register_type s10;
    nk::register_type s11;
};

extern "C" void __switch_context(Context* old_context, Context* new_context);

} // namespace nk