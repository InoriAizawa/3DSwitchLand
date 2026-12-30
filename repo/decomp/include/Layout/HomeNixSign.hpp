#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

class HomeNixSignNrvInOut;
namespace al { class LayoutInitInfo; }

// The sign that is shown when the HOME button is pressed while the HOME Menu can not be opened.
// 0x30 bytes
class HomeNixSign : public al::LayoutActor
{
public:
    HomeNixSign(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix); // 001D6518
    virtual void appear(); // 001D64C4 v04

};

extern HomeNixSignNrvInOut sHomeNixSignNrvInOut;
