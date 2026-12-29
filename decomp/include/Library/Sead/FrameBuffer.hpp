#pragma once


namespace sead { class FrameBuffer; }

// 0x4 bytes, as far as is known
class sead::FrameBuffer
{
public:
    virtual ~FrameBuffer(); // 002D9CD8 v00
    virtual void bindImpl_() = 0; // v08

};
