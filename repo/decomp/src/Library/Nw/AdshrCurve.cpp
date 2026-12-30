#include "Library/Nw/AdshrCurve.hpp"


// The same code also copies the five bytes of a StreamTrackInfo.
void nw::snd::internal::AdshrCurve::copy(const nw::snd::internal::AdshrCurve& other)
{
    mAttack = other.mAttack;
    mDecay = other.mDecay;
    mSustain = other.mSustain;
    mHold = other.mHold;
    mRelease = other.mRelease;
}
