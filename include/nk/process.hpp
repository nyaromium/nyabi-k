
#pragma once

#include "nk/types.hpp"
#include "nk/context.hpp"
#include "nk/constants.hpp"

namespace nk
{

enum class EProcessStatus
{
    UNUSED,
    CREATED,
    SLEEPING,
    RUNNING,
    DESTROYING,
    DESTROYED,
};

struct Process
{
    nk::int64_t    pid;
    EProcessStatus status;
    Context        context;

    nk::byte stack[4096];
};

class ProcessManager
{
public:
    static ProcessManager& get();

    // 프로세스 테이블 초기화
    bool initialize();
    bool finalize();

    // 비어있는 프로세스를 찾아 기본 설정을 마친 뒤 반환
    Process* allocate_process();
    bool     free_process(Process* process); // destroy process that is

public:
    ProcessManager(const ProcessManager&)            = delete;
    ProcessManager& operator=(const ProcessManager&) = delete;
    ProcessManager(ProcessManager&&)                 = delete;
    ProcessManager& operator=(ProcessManager&&)      = delete;

private:
    ProcessManager() = default;
    Process m_processes[nk::PROCESS_COUNT];
};

static_assert(__is_standard_layout(Process));

void process_init();

} // namespace nk