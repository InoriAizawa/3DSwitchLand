s32 nn::dsp::ipcIsRecvDataReady(s32* session, u16 index, bool* isReady)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20040;
    field<u16>(tls(), 0x84) = index;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isReady = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
