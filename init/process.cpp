
#include "nk/process.hpp"
#include "nk/constants.hpp"

namespace nk
{

namespace
{

Process
default_state()
{
    return {.pid     = -1, //
            .status  = EProcessStatus::DESTROYED,
            .context = {},
            .stack   = {}};
}

} // namespace

ProcessManager&
ProcessManager::get()
{
    static ProcessManager instance{};

    return instance;
}

bool
ProcessManager::initialize()
{
    auto count = 0u;
    for (auto& proc : m_processes)
    {
        proc.pid    = count;
        proc.status = EProcessStatus::UNUSED;
        count++;
    }

    return true;
}

bool
ProcessManager::finalize()
{
    for (auto& proc : m_processes)
    {
        // check exceptions

        // finalize status
        proc = default_state();
    }

    return true;
}

Process*
ProcessManager::allocate_process()
{
    for (auto& proc : m_processes)
    {
        if (EProcessStatus::UNUSED == proc.status)
        {
            proc.status = EProcessStatus::CREATED;
            return &proc;
        }
    }

    return nullptr;
}

bool
ProcessManager::free_process(Process* process)
{
    process->status  = EProcessStatus::UNUSED;
    process->context = {};

    return true;
}

} // namespace nk