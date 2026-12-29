#include "Library/Nw/SceneEnvironment.hpp"

#include "Types.hpp"

void nw::gfx::SceneEnvironment::reset()
{
    unk0 = 0;
    unk9C = -1;
    unkA9 = 1;
    unk4 = 0;
    unkAB = 1;
    for (s32 v = 0; unkA4 > v; v++) {
        unk24[v].unk0 = 0;
    }
    unkA4 = 0;
    unkA8 = 1;
    for (s32 i = 0; unkA0 > i; i++) {
        unkC[i] = 0;
    }
    unkA0 = 0;
    unkAA = 1;
    unk60 = 0;
    unkAC = 1;
    mCamera = NULL;
    unk78 = -1;
}
