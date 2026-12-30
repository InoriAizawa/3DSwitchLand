#include "Library/Cfl/CflMatrixTranslation.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void cfl::makeTranslationMatrix(sead::Matrix34f* out, f32 x, f32 y, f32 z)
{
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = x;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = y;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = z;
}

s32 cfl::getWorkSize(bool isLargeIcon)
{
    s32 v = !sIsCflHighResolution ? (!isLargeIcon ? 128 : 0x100) : (!isLargeIcon ? 0x200 : 0x400);
    s32 v2 = v * v * 3;
    if (1 == 0) v2 <<= 1;
    return v2 + 0x400E0;
}
