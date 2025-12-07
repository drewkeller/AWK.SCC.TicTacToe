#pragma once

// based on article https://learn.microsoft.com/en-us/archive/msdn-magazine/2015/march/windows-with-c-using-printf-with-modern-c

#include <string>
#include <iostream>
#include <sstream>
#include <cstdio>
#include <cstdarg>

// override standard printf
#define printf my_printf

// override printf to output to cout stream
extern "C"
int my_printf(const char* format, ...);

void StartRedirect(std::streambuf* buf);
void StopRedirect();

template <typename T>
T Argument(T value)
{
    return value;
}

// Provide support for generic argument handling
template <typename ... Args>
void Print(char const* const format, Args const& ... args)
{
    printf(format, Argument(args) ...);
}

// Supports using std::string as arguments "natively"
template <typename T>
T const* Argument(std::basic_string<T> const& value)
{
    return value.c_str();
}

// Handle C strings directly
inline void Print(char const* const value)
{
    Print("%s", value);
}

// Support using std::string as formatter
template <typename T>
void Print(std::basic_string<T> const& value)
{
    Print(value.c_str());
}

// Basic support for printing into a buffer
template <typename ... Args>
int StringPrint(char* const buffer,
                size_t const bufferCount,
                char const* const format,
                Args const& ... args)
{
  int const result = snprintf(buffer, bufferCount, format, Argument(args) ...);
  //ASSERT(-1 != result);
  return result;
}

// Provide format support
template <typename T, typename ... Args>
void Format(std::basic_string<T> & buffer,
            T const* const format,
            Args const& ... args)
{
    size_t const size = StringPrint(&buffer[0], buffer.size() + 1, format, args ...);
    if (size > buffer.size()) {
        buffer.resize(size);
        StringPrint(&buffer[0], buffer.size() + 1, format, args ...);
    } else if (size < buffer.size()) {
        buffer.resize(size);
    }
}

// Helper for printing double
inline std::string ToString(double const value, unsigned const precision = 6)
{
    std::string result;
    Format(result, "%.*f", precision, value);
    return result;
}
