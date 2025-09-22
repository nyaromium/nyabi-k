# 시스템 이름 설정. Bare-metal 환경이므로 Generic 사용
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv64)

# 크로스 컴파일러 지정
# 환경 변수나 PATH에 잡혀있다면 파일명만 적어도 됩니다.
set(CMAKE_C_COMPILER clang)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_ASM_COMPILER clang) # 어셈블리도 gcc를 통해 처리
#set(CMAKE_OBJCOPY riscv64-elf-objcopy)
#set(CMAKE_OBJDUMP riscv64-elf-objdump)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)