#include "Message/WorldText.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

// The word for a world in the system messages, short or in full; special worlds have one of their own.
const char16* rp::getWorldText(const CourseId& courseId, bool isLong)
{
    const char* label;
    if (!isLong) {
        if (((CourseId&)courseId).isSpecialWorld()) {
            label = "SpecialShort";
        } else {
            label = "WorldShort";
        }
    } else if (((CourseId&)courseId).isSpecialWorld()) {
        label = "Special";
    } else {
        label = "World";
    }
    return rp::getSystemMessageText("WorldString", label);
}
