#include "Layout/PaneMiiPicture.hpp"

#include "Layout/ButtonCursor.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonInvalidate.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Message/LmsMessage.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSetTextSize.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "Types.hpp"

void rp::setPaneMiiPicture(al::LayoutActor* layout, const char* miiPaneName, const char* shadowPaneName, cfl::StoreData* mii, s32 color)
{
    MiiTextureHolder* textureHolder;
    if (getMiiSystem()) {
        al::MiiSystem* miiSystem = getMiiSystem();
        if (miiSystem->mTextureHolder) {
            if (!getMiiSystem()) {
                textureHolder = NULL;
            } else {
                al::MiiSystem* holderMiiSystem = getMiiSystem();
                textureHolder = holderMiiSystem->mTextureHolder;
            }
            void* texture = textureHolder->findTexture(mii, color);
            if (texture) {
                al::setPaneMiiTexture(layout, miiPaneName, texture);
                al::setPaneMiiTexture(layout, shadowPaneName, texture);
            }
        }
    }
}

void rp::resetButtonGroup(ButtonGroup* group)
{
    group->resetButtons();
    ButtonCursor* cursor = group->mCursor;
    if (!cursor || group->mIsCursorDisabled) return;
    cursor->end();
}

void rp::setPaneSystemMessage(al::LayoutActor* layout, const char* paneName, al::MessageHolder* messageHolder, const char* label)
{
    rp::setPaneMessageRecursive(al::getPane(layout, paneName), messageHolder, label);
}

const char16* al::MessageHolder::getText(const char* label)
{
    static const char16 cNoText[] = {'N', 'U', 'L', 'L', 0};

    const char* text = LMS_GetTextByLabel(mMessageSet->mBinary, label);
    if (!text) return cNoText;
    return (const char16*)text;
}
