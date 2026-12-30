#pragma once


struct S_0033C9A0;
namespace al { class ShaderSetter; }
namespace nw { namespace gfx { class ResShader; } }

// 0x4 bytes, as far as is known
struct S_0033C9A0
{
    nw::gfx::ResShader* unk0; // 0
};

// Sends the commands of one shader to the graphics chip, in its turn among everything that is drawn.
// 0x8 bytes
class al::ShaderSetter
{
public:
    ShaderSetter(nw::gfx::ResShader* shader, const char* listName); // 001C0F68
    virtual void execute(); // 001C0F64 v00
    virtual void draw(); // 00330578 v04

    nw::gfx::ResShader* mShader; // 4
};

namespace nw { namespace gfx { nw::gfx::ResShader* dereferenceShader(nw::gfx::ResShader** shader); } } // 0033C9A0
