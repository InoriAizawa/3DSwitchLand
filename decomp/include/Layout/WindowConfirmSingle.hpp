#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Raw.hpp"

class ButtonGroup;
namespace al { class LayoutInitInfo; }

// 0x34 bytes
class WindowConfirmSingle : public al::LayoutActor
{
public:
    WindowConfirmSingle(const char* name, const al::LayoutInitInfo& info); // 00190CC8
    virtual void appear(); // 00190C84 v04
    bool isEnd(); // 0032C8B4

    ButtonGroup* mButtonGroup; // 30
};
