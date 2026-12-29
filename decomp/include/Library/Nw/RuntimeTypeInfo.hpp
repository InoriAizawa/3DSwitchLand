#pragma once


namespace nw { namespace ut { namespace internal { class RuntimeTypeInfo; } } }

// Which class an object of the nw libraries is of: each class has one, and it points to its parent's.
// 0x4 bytes, as far as is known
class nw::ut::internal::RuntimeTypeInfo
{
public:
    nw::ut::internal::RuntimeTypeInfo* mParent; // 0
};
