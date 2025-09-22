
// string.cpp 또는 다른 cpp 파일에 추가

// C++ 이름 규칙 변환(Name Mangling)을 막기 위해 extern "C" 사용

// 메모리의 특정 영역을 주어진 값으로 채우는 함수
extern "C" void*
memset(void* ptr, int value, unsigned long num)

{
    unsigned char* p = static_cast<unsigned char*>(ptr);
    for (unsigned long i = 0; i < num; ++i)
    {
        p[i] = static_cast<unsigned char>(value);
    }
    return ptr;
}

// 메모리의 특정 영역을 다른 영역으로 복사하는 함수
extern "C" void*
memcpy(void* dest, const void* src, unsigned long num)
{
    unsigned char*       d = static_cast<unsigned char*>(dest);
    const unsigned char* s = static_cast<const unsigned char*>(src);
    for (unsigned long i = 0; i < num; ++i)
    {
        d[i] = s[i];
    }
    return dest;
}
