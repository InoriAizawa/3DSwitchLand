// The error screen gets the address that this returns to.
void nn::err::throwFatalResult(s32 result)
{
    nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
}
