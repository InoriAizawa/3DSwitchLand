#include "Library/Nn/GrInitialCommands.hpp"

#include "Library/Crt/MemoryClear.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32* nn::gr::makeLightingOffCommand(u32* command, bool addsDummy)
{
    if (addsDummy) {
        *command = 0;
        command[1] = 0x200080;
        command[2] = 0;
        command[3] = 0;
        command = &command[4];
    }
    *command = 0;
    command[1] = 0xF008F;
    command[2] = 1;
    command[3] = 0xF01C6;
    command[4] = 0;
    command[5] = 0xF01C2;
    return &command[6];
}

// Turns off everything that a drawer might have left on: vertex attributes, lighting, textures.
u32* nn::gr::makeInitialStateCommand(u32* command)
{
    u32* commands = nn::gr::makeShaderModeResetCommand(command);
    *commands = 0;
    commands[1] = 0xF0201;
    commands[2] = 0;
    commands[3] = 0xF0202;
    __aeabi_memclr(&commands[4], 0x98);
    commands[5] = (s32)(s32)0x823F0203;
    u32* attribute = &commands[42];
    s32 i = 0;
    s32 j = 0xC;
    do {
        *attribute = i;
        attribute[1] = (s32)(s32)0x803F0232;
        attribute[2] = 0;
        j--;
        attribute[3] = 0;
        attribute[4] = 0;
        attribute[5] = 0;
        i++;
        attribute = &attribute[6];
    } while (j != 0);
    commands[114] = 0;
    commands[115] = 0x100E0;
    u32* rest = nn::gr::makeTextureOffCommand(nn::gr::makeLightingOffCommand(&commands[116], true), true);
    *rest = 0;
    rest[1] = 0x10062;
    rest[2] = 0x10118;
    rest[3] = 0;
    rest[4] = 0;
    rest[5] = 0x10047;
    return nn::gr::makeOutputStateResetCommand(&rest[6], true);
}
