#pragma once


namespace nngx { class Buffer; }
namespace nngx { class BufferState; }
namespace nngx { class VertexStateCollection; }

// 0x844 bytes, as far as is known
class nngx::BufferState
{
public:
    nngx::Buffer* mNodes[512]; // 0
    nngx::VertexStateCollection* mDefaultCollection; // 800
    nngx::Buffer* mDeletedCollection; // 804
    nngx::Buffer* mBoundArrayBuffer; // 808
    nngx::Buffer* mBoundElementArrayBuffer; // 80C
    nngx::Buffer* mVertexBuffers[12]; // 810
    nngx::Buffer* mBoundCollection; // 840
};
