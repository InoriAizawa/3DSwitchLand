// The error screen gets the address that this returns to.
void nn::applet::handleFailedResult(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7 };
    s32 level = result >> 27;
    if (level == cLevel_Info || level == cLevel_Status) return;
    nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
}
