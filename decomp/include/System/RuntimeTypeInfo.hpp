// Which class an object is of, for checks and casts while the game runs.
#pragma once

#include "Types.hpp"

namespace sead {

namespace RuntimeTypeInfo {

class Interface
{
public:
    virtual bool isDerived(const Interface* typeInfo) const = 0;
};

// Of a class without a parent.
class Root : public Interface
{
public:
    virtual bool isDerived(const Interface* typeInfo) const { return typeInfo == this; }
};

// Of a class that is a kind of Base.
template <class Base>
class Derive : public Interface
{
public:
    virtual bool isDerived(const Interface* typeInfo) const { return typeInfo == this || Base::getRuntimeTypeInfoStatic()->isDerived(typeInfo); }
};

} // namespace RuntimeTypeInfo

template <class T, class Base>
inline bool IsDerivedFrom(const Base* object)
{
    const RuntimeTypeInfo::Interface* typeInfo = T::getRuntimeTypeInfoStatic();
    return object != NULL && object->getRuntimeTypeInfo()->isDerived(typeInfo);
}

// The object as a T, or NULL if it is none.
template <class T, class Base>
inline T* DynamicCast(Base* object)
{
    return IsDerivedFrom<T>(object) ? static_cast<T*>(object) : NULL;
}

} // namespace sead

#define SEAD_RTTI_FUNCTIONS(Info)                                                                        \
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic()                            \
    {                                                                                                    \
        static const sead::RuntimeTypeInfo::Info typeInfo;                                               \
        return &typeInfo;                                                                                \
    }                                                                                                    \
    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const { return getRuntimeTypeInfoStatic(); }

// In the public part of a class: it can say what it is.
#define SEAD_RTTI_BASE(Class) SEAD_RTTI_FUNCTIONS(Root)
#define SEAD_RTTI_OVERRIDE(Class, Base) SEAD_RTTI_FUNCTIONS(Derive<Base>)
