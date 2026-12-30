#include "Library/Sead/VectorConstruct.hpp"

#include "Math/Vector.hpp"
#include "Types.hpp"

void constructQuatf(sead::Quatf* quat)
{

}

sead::ProcessMeterSectionBuffer::ProcessMeterSectionBuffer()
{
    mSize = 0;
    mBuffer = NULL;
}

sead::Plane3f::Plane3f()
{
    mNormal = *&sead::Vector3f::ex;
    mDistance = 0.0f;
}

void constructVector2f(sead::Vector2f* vector)
{

}

void constructVector3f(sead::Vector3f* vector)
{

}
