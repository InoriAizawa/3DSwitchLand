#include "Library/Nn/SndDspInterfaceMasterParam.hpp"

#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/DspConfig.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nn::snd::DspInterface::setMasterParam(u32 flags, nn::snd::DspMasterParam* param)
{
    s32 newBits;
    s32 dirtyFlags;
    bool isAvailable = nn::dsp::isComponentLoaded();
    if (isAvailable) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        if ((s32)(flags & 1) != 0) configs->mMasterVolume = param->mMasterVolume;
        if ((s32)(flags & 0x100) != 0) configs->mAuxReturnVolumes[0] = param->mAuxReturnVolumes[0];
        if ((s32)(flags & 0x200) != 0) configs->mAuxReturnVolumes[1] = param->mAuxReturnVolumes[1];
        if ((s32)(flags & 4) != 0) field<u16>(configs, 0x14) = param->mOutputBufferNum;
        if ((s32)(flags & 2) != 0) {
            newBits = field<u16>(param, 0xE);
            dirtyFlags = flags & ~0x78;
        } else {
            s32 clearedBits = (s32)(flags & 8) != 0 ? 1 : 0;
            if ((s32)(flags & 16) != 0) clearedBits |= 2;
            u16 oldBits = field<u16>(configs, 0x12);
            if ((s32)(flags & 32) != 0) clearedBits |= 4;
            u16 setBits = field<u16>(param, 0xE);
            if ((s32)(flags & 64) != 0) clearedBits |= 8;
            dirtyFlags = flags & ~0x78 | 2;
            newBits = oldBits & ~clearedBits | setBits;
        }
        field<u16>(configs, 0x12) = newBits;
        configs->mDirtyFlags |= ror(dirtyFlags, 16);
        isAvailable = true;
    }
    return isAvailable;
}
