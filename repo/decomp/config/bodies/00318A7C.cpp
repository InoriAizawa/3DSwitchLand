al::Sequence::Sequence(const char* name)
    : mName(name)
{
    mCurrentScene = NULL;
    al::ModelRenderer* modelRenderer = new al::ModelRenderer();
    mModelRenderer = modelRenderer;
    modelRenderer->init();
}
