#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CounterWorld;
class CounterWorldNrvAppear;
class CounterWorldNrvWait;
class CourseId;
struct S_00242EC8_0;
namespace al { class LayoutInitInfo; }
namespace nw { namespace lyt { class TextBox; } }

// 0x80 bytes, as far as is known
struct S_00242EC8_0
{
    u8 unk0[0x7c];
    s32 unk7C; // 7C
};

// 0x30 bytes
class CounterWorld : public al::LayoutActor
{
public:
    CounterWorld(const al::LayoutInitInfo& info, const CourseId& courseId); // 00136910
    virtual void appear(); // 001368F0 v04

};

namespace al { void setPaneString(al::LayoutActor* actor, const sead::SafeString& paneName, const char16* string, u16 start, u16 length); } // 00242E1C
namespace al { void setTextBoxString(nw::lyt::TextBox* textBox, const char16* string, u16 start, u16 length); } // 00242EC8
namespace rp { void setWorldCourseText(al::LayoutActor* actor, const char* paneName, const CourseId& courseId); } // 0026C374

extern CounterWorldNrvAppear sCounterWorldNrvAppear;
extern CounterWorldNrvWait sCounterWorldNrvWait;
