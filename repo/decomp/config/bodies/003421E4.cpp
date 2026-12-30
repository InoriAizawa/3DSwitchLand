bool nw::gfx::BlendOperationVector3::blend(nw::gfx::AnimResultVector3* result, void* work, nw::gfx::AnimResultVector3* source, f32* weight)
{
    nw::gfx::blendVector(this, result, source, 3, *weight);
    return true;
}
