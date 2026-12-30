KinokoOneUpFast::KinokoOneUpFast(const sead::SafeString& name)
    : KinokoOneUp(name)
{
    mClippingCenter = *&sead::Vector3f::zero;
}
