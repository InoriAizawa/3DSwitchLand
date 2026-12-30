PhotoArchiveSdmc::~PhotoArchiveSdmc()
{
    field<s32>(this, 0x0) = (s32)data_003DAEA8; // the table of its parent, which has no other trace in the game
}
