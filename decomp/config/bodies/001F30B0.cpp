s32 nn::dsp::ipcGetHeadphoneStatus(s32* session, bool* isConnected)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x1F0000;
    s32 result = ::svc<0x32, 0x1>(v2, *session);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isConnected = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
