NoteObj::NoteObj(const char* name)
    : al::MapObjActor(name), mStartQuat(sead::Quatf::unit), mIsGot(false), mIsFloat(true), unk74(-1),
      mStartTrans(sead::Vector3f::zero), mGenerator(NULL)
{
    field<s32>(this, 0x4) = (s32)data_003D3838;
    field<s32>(this, 0x8) = (s32)data_003D3844;
    field<s32>(this, 0xC) = (s32)data_003D3858;
    rp::createCoinRotater();
}
