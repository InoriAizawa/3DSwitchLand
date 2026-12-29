f32 nw::anim::ResFloatCurve::wrapFrame(f32 frame)
{
    typedef f32 (*RepeatFunc)(f32 frame, f32 startFrame, f32 endFrame);

    if (frame < mStartFrame) return ((RepeatFunc)sPreRepeatFuncs[mPreRepeatMethod])(frame, mStartFrame, mEndFrame);
    if (frame >= mEndFrame) return ((RepeatFunc)sPostRepeatFuncs[mPostRepeatMethod])(frame, mStartFrame, mEndFrame);
    return frame;
}
