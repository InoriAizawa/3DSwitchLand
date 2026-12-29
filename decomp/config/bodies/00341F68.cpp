bool nw::gfx::BlendOperationVector2::blend(nw::gfx::AnimResultVector2* result, void* work, nw::gfx::AnimResultVector2* source, f32* weight)
{
    nw::gfx::blendVector(this, result, source, 2, *weight);
    return true;
}
