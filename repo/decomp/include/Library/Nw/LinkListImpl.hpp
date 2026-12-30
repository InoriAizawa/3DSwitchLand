#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Types.hpp"

namespace nw { namespace ut { namespace internal { class LinkListImpl; } } }

// 0xc bytes, as far as is known
class nw::ut::internal::LinkListImpl
{
public:
    ~LinkListImpl(); // 00298378
    void eraseNode(nw::ut::internal::LinkListNode* node); // 0022C01C
    void erase(nw::ut::internal::LinkListNode* node); // 00232388
    nw::ut::internal::LinkListNode* eraseRange(nw::ut::internal::LinkListNode* begin, nw::ut::internal::LinkListNode* end); // 00232334
    void insert(nw::ut::internal::LinkListNode* at, nw::ut::internal::LinkListNode* node); // 002323E0
    nw::ut::internal::LinkListImpl* destruct(); // 002C6D30

    u32 mCount; // 0
    nw::ut::internal::LinkListNode mNode; // 4
};
