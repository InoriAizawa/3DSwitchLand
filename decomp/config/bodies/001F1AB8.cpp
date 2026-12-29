static const char sCecServiceNames[][7] = { "cecd:u", "cecd:s" };

s32 nn::cec::connect()
{
    s32 result = nn::srv::initialize();
    if (result < 0) return result;
    return nn::srv::GetServiceHandle((nn::Handle*)&sCecSession, sCecServiceNames[0], strlen(sCecServiceNames[0]), 0);
}
