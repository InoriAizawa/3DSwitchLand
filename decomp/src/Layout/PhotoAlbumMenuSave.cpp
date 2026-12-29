#include "Layout/PhotoAlbumMenu.hpp"
#include "Types.hpp"

void PhotoAlbumMenu::invalidateSave(s32 index)
{
    mIsSavable[index] = false;
}
