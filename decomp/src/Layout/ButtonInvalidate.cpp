#include "Layout/ButtonInvalidate.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBaseParts.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/TitleMenu.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TitleMenu::setStreetPassConfigValid(bool isValid)
{
    ButtonGroup* buttons = mButtons;
    if (!isValid) {
        rp::invalidateButton(buttons, 0);
        return;
    }
    rp::validateButton(buttons, 0, false);
}

void rp::invalidateButton(ButtonGroup* group, s32 id)
{
    rp::getButton(group, id)->invalidate();
}

void al::setPaneMiiTexture(al::LayoutActor* layout, const sead::SafeString& paneName, void* texture)
{
    if (!texture) return;
    nw::lyt::Pane* pane = al::getPane(layout, paneName.cstr());
    nw::lyt::Material* material = pane->getMaterial(0);
    if (material && (material->mMemoryCount & 3) != 0) {
        nw::lyt::TexMap* texMaps = material->mTexMaps;
        f32 textureObject = flt(texMaps->mTextureObject);
        f32 textureParam = flt(texMaps->mTextureParam);
        f32 x5 = field<f32>(texMaps, 0x8);
        f32 x6 = field<f32>(texMaps, 0xC);
        f32 flags = flt(texMaps->mFlags);
        f32 textureSize = flt(texMaps->mTextureSize);
        f32 hardwareFormat = flt(texMaps->mHardwareFormat);
        s32 physicalAddress = nngxGetPhysicalAddr(texture);
        nw::lyt::TexMap* texMaps2 = material->mTexMaps;
        (f32&)texMaps2->mTextureObject = textureObject;
        texMaps2->mPhysicalAddress = physicalAddress;
        (f32&)texMaps2->mTextureParam = textureParam;
        field<f32>(texMaps2, 0x8) = x5;
        field<f32>(texMaps2, 0xC) = x6;
        (f32&)texMaps2->mFlags = flags;
        (f32&)texMaps2->mTextureSize = textureSize;
        (f32&)texMaps2->mHardwareFormat = hardwareFormat;
        material->mFlags &= 0xFB;
    }
}
