// A failure that nobody handles. The error screen gets the address that this returns to.
void nn::err::handleFailedResult(s32 result)
{
    enum { cLevel_Info = 1, cLevel_Status = -7, cLevel_Fatal = -1 };
    s32 level = result >> 27;
    if (((*(const u8*)0x1FF80014 | data_003E23A4) & 1) == 0) {                  // neither a console that was sold nor taken for one
        if (level == cLevel_Fatal) nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
        nn::dbg::callResultPanicHandler(result, "", 0, "");
    } else if (level != cLevel_Status && level != cLevel_Info) {
        nn::err::throwFatalError(result, 0, (u32)__builtin_return_address(0));
    }
}
