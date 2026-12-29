#include "Library/Nn/Os/ThreadArgument.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::os::copyFunctionArgument(nn::os::FunctionArgument* source, nn::os::FunctionArgument* destination)
{
    if (destination) field<s32>(destination, 0x0) = field<s32>(source, 0x0);
}

void nn::os::copyFunctionPointer(void** source, void** destination)
{
    if (destination) *destination = *source;
}

void nn::os::invokeFunctionArgument(void* function, void** argument)
{
    ((void (*)(s32, s32))function)((s32)*argument, (s32)argument);
}

void nn::os::invokeFunctionPointer(void* function, void** argument)
{
    ((void (*)(s32, s32))function)((s32)*argument, (s32)argument);
}

void nn::os::destroyFunctionArgument()
{

}

void nn::os::destroyFunctionPointer()
{

}

void nn::os::spin(s32 count)
{
    do {
        count -= 2;
    } while (count + 2 > 2);
}

s32 nn::svc::CreateThread(nn::Handle* out, s32 function, u32 arg, u32 stackTop, s32 priority, s32 processorId)
{
    s32 v2;
    s32 v = ::svc<0x8, 0x1f>(v2, priority, function, arg, stackTop, processorId);
    out->mValue = v2;
    return v;
}
