s32 nn::applet::ipcCancelParameter(bool checksSender, s32 senderId, bool checksReceiver, s32 receiverId, bool* isCanceled)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xF0100;
    field<u8>(tls(), 0x84) = checksSender;
    field<s32>(tls(), 0x88) = senderId;
    field<u8>(tls(), 0x8C) = checksReceiver;
    field<s32>(tls(), 0x90) = receiverId;
    s32 result = ::svc<0x32, 0x1>(v2, sAptSession);
    if ((result & (s32)0x80000000) >= 0) {
        *(u8*)isCanceled = field<u8>(tls(), 0x88);
        result = field<s32>(tls(), 0x84);
    }
    return result;
}
