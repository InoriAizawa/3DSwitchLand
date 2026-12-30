extern const char data_003A98EC[];

s32 nn::mic::Initialize()
{
    return nn::mic::InitializeImpl((nn::Handle*)&sMicSession, data_003A98EC);
}
