#include "Library/Nw/GfxCommandUniform.hpp"

#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/Sound/AudioSystemUtil.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Raw.hpp"
#include "Sound/AudioModule.hpp"
#include "Sound/SoundSystem.hpp"
#include "Types.hpp"

void nw::gfx::writeUniform3x4WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values6 = values[2];
    f32 values7 = values[3];
    f32 values8 = values[4];
    f32 values9 = values[5];
    f32 values10 = values[6];
    f32 values11 = values[7];
    f32 values12 = values[8];
    f32 values13 = values[9];
    f32 values4 = values[10];
    f32 values5 = values[11];
    command[1] = flt(header);
    command[4] = values2;
    command[3] = values3;
    command[2] = values6;
    *command = values7;
    command[8] = values8;
    command[7] = values9;
    command[6] = values10;
    command[5] = values11;
    command[12] = values12;
    command[11] = values13;
    command[10] = values4;
    command[9] = values5;
}

void nw::gfx::writeUniform4x4(f32* command, f32* values)
{
    f32 values2 = values[1];
    f32 values9 = values[2];
    f32 values10 = values[3];
    f32 values11 = values[4];
    f32 values12 = values[5];
    f32 values13 = values[6];
    f32 values14 = values[7];
    f32 values15 = values[8];
    f32 values16 = values[9];
    f32 values3 = values[10];
    f32 values4 = values[11];
    f32 values5 = values[12];
    f32 values6 = values[13];
    f32 values7 = values[14];
    f32 values8 = values[15];
    command[3] = *values;
    command[2] = values2;
    command[1] = values9;
    *command = values10;
    command[7] = values11;
    command[6] = values12;
    command[5] = values13;
    command[4] = values14;
    command[11] = values15;
    command[10] = values16;
    command[9] = values3;
    command[8] = values4;
    command[15] = values5;
    command[14] = values6;
    command[13] = values7;
    command[12] = values8;
}

void nw::gfx::writeUniform4x4WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values10 = values[2];
    f32 values11 = values[3];
    f32 values12 = values[4];
    f32 values13 = values[5];
    f32 values14 = values[6];
    f32 values15 = values[7];
    f32 values16 = values[8];
    f32 values17 = values[9];
    f32 values4 = values[10];
    f32 values5 = values[11];
    f32 values6 = values[12];
    f32 values7 = values[13];
    f32 values8 = values[14];
    f32 values9 = values[15];
    command[1] = flt(header);
    command[4] = values2;
    command[3] = values3;
    command[2] = values10;
    *command = values11;
    command[8] = values12;
    command[7] = values13;
    command[6] = values14;
    command[5] = values15;
    command[12] = values16;
    command[11] = values17;
    command[10] = values4;
    command[9] = values5;
    command[16] = values6;
    command[15] = values7;
    command[14] = values8;
    command[13] = values9;
}

void nw::gfx::writeUniform1x3(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    *command = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[1] = values4;
}

void nw::gfx::writeUniform1x3WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    command[1] = flt(header);
    *command = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[2] = values4;
}

void nw::gfx::writeUniform2x3(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    *command = 0.0f;
    command[4] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[1] = values4;
    command[7] = values5;
    command[6] = values6;
    command[5] = values7;
}

void nw::gfx::writeUniform2x3WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    command[1] = flt(header);
    *command = 0.0f;
    command[5] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[2] = values4;
    command[8] = values5;
    command[7] = values6;
    command[6] = values7;
}

void nw::gfx::writeUniform3x3(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    f32 values8 = values[6];
    f32 values9 = values[7];
    f32 values10 = values[8];
    *command = 0.0f;
    command[4] = 0.0f;
    command[8] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[1] = values4;
    command[7] = values5;
    command[6] = values6;
    command[5] = values7;
    command[11] = values8;
    command[10] = values9;
    command[9] = values10;
}

void nw::gfx::writeUniform3x3WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    f32 values8 = values[6];
    f32 values9 = values[7];
    f32 values10 = values[8];
    command[1] = flt(header);
    *command = 0.0f;
    command[5] = 0.0f;
    command[9] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[2] = values4;
    command[8] = values5;
    command[7] = values6;
    command[6] = values7;
    command[12] = values8;
    command[11] = values9;
    command[10] = values10;
}

void nw::gfx::writeUniform4x3(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values6 = values[2];
    f32 values7 = values[3];
    f32 values8 = values[4];
    f32 values9 = values[5];
    f32 values10 = values[6];
    f32 values11 = values[7];
    f32 values12 = values[8];
    f32 values13 = values[9];
    f32 values4 = values[10];
    f32 values5 = values[11];
    *command = 0.0f;
    command[4] = 0.0f;
    command[8] = 0.0f;
    command[12] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[1] = values6;
    command[7] = values7;
    command[6] = values8;
    command[5] = values9;
    command[11] = values10;
    command[10] = values11;
    command[9] = values12;
    command[15] = values13;
    command[14] = values4;
    command[13] = values5;
}

void nw::gfx::writeUniform4x3WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values6 = values[2];
    f32 values7 = values[3];
    f32 values8 = values[4];
    f32 values9 = values[5];
    f32 values10 = values[6];
    f32 values11 = values[7];
    f32 values12 = values[8];
    f32 values13 = values[9];
    f32 values4 = values[10];
    f32 values5 = values[11];
    command[1] = flt(header);
    *command = 0.0f;
    command[5] = 0.0f;
    command[9] = 0.0f;
    command[13] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[2] = values6;
    command[8] = values7;
    command[7] = values8;
    command[6] = values9;
    command[12] = values10;
    command[11] = values11;
    command[10] = values12;
    command[16] = values13;
    command[15] = values4;
    command[14] = values5;
}

void nw::gfx::writeUniform1x2(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    *command = 0.0f;
    command[1] = 0.0f;
    command[3] = values2;
    command[2] = values3;
}

void nw::gfx::writeUniform1x2WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[4] = values2;
    command[3] = values3;
}

void nw::gfx::writeUniform2x2(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    *command = 0.0f;
    command[1] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[7] = values4;
    command[6] = values5;
}

void nw::gfx::writeUniform2x2WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[8] = values4;
    command[7] = values5;
}

void nw::gfx::writeUniform3x2(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    *command = 0.0f;
    command[1] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[8] = 0.0f;
    command[9] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[7] = values4;
    command[6] = values5;
    command[11] = values6;
    command[10] = values7;
}

void nw::gfx::writeUniform3x2WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[8] = values4;
    command[7] = values5;
    command[12] = values6;
    command[11] = values7;
}

void nw::gfx::writeUniform4x2(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    f32 values8 = values[6];
    f32 values9 = values[7];
    *command = 0.0f;
    command[1] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[8] = 0.0f;
    command[9] = 0.0f;
    command[12] = 0.0f;
    command[13] = 0.0f;
    command[3] = values2;
    command[2] = values3;
    command[7] = values4;
    command[6] = values5;
    command[11] = values6;
    command[10] = values7;
    command[15] = values8;
    command[14] = values9;
}

void nw::gfx::writeUniform4x2WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    f32 values8 = values[6];
    f32 values9 = values[7];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[13] = 0.0f;
    command[14] = 0.0f;
    command[4] = values2;
    command[3] = values3;
    command[8] = values4;
    command[7] = values5;
    command[12] = values6;
    command[11] = values7;
    command[16] = values8;
    command[15] = values9;
}

void nw::gfx::writeUniform1x1(f32* command, f32* values)
{
    f32 values2 = *values;
    *command = 0.0f;
    command[1] = 0.0f;
    command[2] = 0.0f;
    command[3] = values2;
}

void nw::gfx::writeUniform1x1WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[3] = 0.0f;
    command[4] = values2;
}

void nw::gfx::writeUniform2x1(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    *command = 0.0f;
    command[1] = 0.0f;
    command[2] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[3] = values2;
    command[7] = values3;
}

void nw::gfx::writeUniform2x1WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[3] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[7] = 0.0f;
    command[4] = values2;
    command[8] = values3;
}

void nw::gfx::writeUniform3x1(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    *command = 0.0f;
    command[1] = 0.0f;
    command[2] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[8] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[3] = values2;
    command[7] = values3;
    command[11] = values4;
}

void nw::gfx::writeUniform3x1WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[3] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[7] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[11] = 0.0f;
    command[4] = values2;
    command[8] = values3;
    command[12] = values4;
}

void nw::gfx::writeUniform4x1(f32* command, f32* values)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    *command = 0.0f;
    command[1] = 0.0f;
    command[2] = 0.0f;
    command[4] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[8] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[12] = 0.0f;
    command[13] = 0.0f;
    command[14] = 0.0f;
    command[3] = values2;
    command[7] = values3;
    command[11] = values4;
    command[15] = values5;
}

void nw::gfx::writeUniform4x1WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    command[1] = flt(header);
    *command = 0.0f;
    command[2] = 0.0f;
    command[3] = 0.0f;
    command[5] = 0.0f;
    command[6] = 0.0f;
    command[7] = 0.0f;
    command[9] = 0.0f;
    command[10] = 0.0f;
    command[11] = 0.0f;
    command[13] = 0.0f;
    command[14] = 0.0f;
    command[15] = 0.0f;
    command[3] = values2;
    command[7] = values3;
    command[11] = values4;
    command[15] = values5;
}

void al::EffectKeeper::update()
{
    s32 effectNum;
    if (mIsNeedUpdate) {
        s32 isAnyUpdated = 0;
        s32 effectIndex = isAnyUpdated;
        if (mEffectNum > 0) {
            do {
                bool isUpdated = mEffects[effectIndex]->update();
                effectNum = mEffectNum;
                if (isUpdated) isAnyUpdated = 1;
                effectIndex++;
            } while (effectNum > effectIndex);
        }
        mIsNeedUpdate = isAnyUpdated;
    }
}

al::SoundResourceLoader* al::getSoundResourceLoader()
{
    AudioModule b8;
    SoundSystem* soundSystem = al::getModuleAudioSystem();
    b8 = cAudioModule_ResourceLoader;
    return (al::SoundResourceLoader*)soundSystem->getModule(&b8);
}
