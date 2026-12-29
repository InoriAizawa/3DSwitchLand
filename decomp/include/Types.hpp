// The basic types and what the game's compiler had built in.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef wchar_t char16; // of two bytes: -fshort-wchar
typedef __SIZE_TYPE__ size_t;

#ifndef NULL
#define NULL 0
#endif

#define CHECK_SIZEOF(type, size) typedef char type##_has_the_right_size[sizeof(type) == (size) ? 1 : -1]

// A constructor's argument that is made only to be handed to the parent's constructor.
template <class T>
inline T* handedUp(const T& made)
{
    return const_cast<T*>(&made);
}

inline void* operator new(size_t, void* place) { return place; }

// The library fills and clears arrays with functions that it gets the address of. C++ can't take that of a constructor, a destructor or a
// member function, so these stand for them.
template <class T>
inline T* construct(void* place)
{
    return new (place) T;
}

template <class T>
inline T* copyConstruct(void* place, const T& other)
{
    return new (place) T(other);
}

template <class T>
inline T* destruct(T* object)
{
    object->~T();
    return object;
}

template <class T, void (T::*function)()>
inline void method(T* self)
{
    (self->*function)();
}

template <class T, class A, class B, class C, void (T::*function)(A, B, C)>
inline void method(T* self, A a, B b, C c)
{
    (self->*function)(a, b, c);
}

template <class T, class A, class B, class C, class D, class E, void (T::*function)(A, B, C, D, E)>
inline void method(T* self, A a, B b, C c, D d, E e)
{
    (self->*function)(a, b, c, d, e);
}
