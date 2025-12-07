#include "Print.h"

static std::streambuf* originalBuffer = nullptr;
static std::streambuf* redirectedBuffer = nullptr;

// override printf to output to cout stream
int my_printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = -1;

    result = vfprintf(stdout, format, args);
    if(redirectedBuffer) {
        char buf[1024];
        result = vsprintf(buf, format, args);
        std::cout << std::string(buf);
        std::cout.flush();
    }
    return result;
}

void StartRedirect(std::streambuf* buf)
{
    originalBuffer = std::cout.rdbuf();
    redirectedBuffer = buf;
    std::cout.rdbuf(redirectedBuffer);
}
void StopRedirect()
{
    std::cout.rdbuf(originalBuffer);
    redirectedBuffer = nullptr;
}

