#include "Layout/ButtonCreate.hpp"

#include "Layout/ButtonAppear.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonDecide.hpp"
#include "Layout/ButtonPaneAnim.hpp"
#include "Layout/ButtonTouch.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nw/Pane.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

ButtonBase* rp::createButton(al::LayoutActor* layout, const char* paneName, const char* name, bool isNoTouch, bool isStartAppear)
{
    void* touch;
    void* button;
    al::createPaneGroup(layout, paneName, 2);
    sead::FormatFixedSafeString<64> boxPaneName("Box%s", paneName);
    nw::lyt::Pane* pane = al::getPane(layout, boxPaneName.cstr());
    if (!isNoTouch) {
        touch = new ButtonTouch(pane);
    } else {
        touch = operator new(32);
        if (touch) {
            new (touch) ButtonTouch(pane);
            field<s32>(touch, 0x0) = (s32)data_003CEF50;
        }
    }
    void* p3 = touch;
    ButtonPaneAnim* paneAnim = new ButtonPaneAnim(layout, paneName);
    if (!isStartAppear) {
        button = operator new(0x28);
        if (button) {
            new (button) ButtonDecide((ButtonTouch*)p3, paneAnim, name);
            return (ButtonBase*)button;
        }
    } else {
        button = new ButtonAppear((ButtonTouch*)p3, paneAnim, name);
    }
    return (ButtonBase*)button;
}
