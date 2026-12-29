s32 al::MessageTagProcessorBase::calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context)
{
    if (code != 0xE && code != 0xF) return ((nw::font::WideTagProcessorBase*)this)->nw::font::WideTagProcessorBase::calcRect(rect, code, context);
    al::MessageTag tag(context);
    context->mString = &context->mString[tag.getSize()];
    return 0;
}
