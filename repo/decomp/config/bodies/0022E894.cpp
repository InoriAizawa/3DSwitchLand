// The linker took the copy of nw::snd::internal::AdshrCurve (a note's envelope) for the same function: its last byte is a number, so the flag is copied as one.
void nw::gfx::ResolveReferenceResult::assign(nw::gfx::ResolveReferenceResult* other)
{
    mTarget = other->mTarget;
    (u8&)mIsResolved = (u8&)other->mIsResolved;
}
