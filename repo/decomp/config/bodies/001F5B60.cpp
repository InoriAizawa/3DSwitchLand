s32 nn::mic::ipcIsSampling(bool* isSampling)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x60000;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) {
        *(u8*)isSampling = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}
