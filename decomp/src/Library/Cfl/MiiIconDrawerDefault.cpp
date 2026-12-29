#include "Library/Cfl/MiiIconDrawerDefault.hpp"

#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/MiiIconBase.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Types.hpp"

void MiiIconDrawer::drawDefault(s32 index, MiiTexture* texture)
{
    MiiIconDefault icon(index);
    icon.MiiIcon::load();
    draw(&icon, texture);
}

MiiIconDrawer::MiiIconDrawer()
{
    mDepthBuffer = NULL;
    mPixelNum = 0;
}
