#include "Layout/PaneWorldTextShort.hpp"

#include "Layout/CounterWorld.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Message/WorldText.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void rp::setPaneWorldTextShort(al::LayoutActor* layout, const char* paneName, const CourseId& courseId)
{
    s32 args[3];
    const char16* format = rp::getWorldText(courseId, false);
    sead::WFormatFixedSafeString<16> text;
    text.formatV(format, args_at(args));
    sead::appendWithFormat(&text, L"%d", ((CourseId&)courseId).getWorldNumber());
    al::setPaneString(layout, sead::SafeString(paneName), text.cstr(), 0);
}
