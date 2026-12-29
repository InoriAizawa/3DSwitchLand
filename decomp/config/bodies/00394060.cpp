f32 nw::anim::Hermite128Segment::calcLinear(nw::anim::ResFloatSegment* segment, f32 frame)
{
    nw::anim::Hermite128Key* key = &mKeys[0];
    nw::anim::Hermite128Key* last = &key[mKeyNum - 1];
    if (!(key->mFrame > frame)) {
        key = last;
        if (!(last->mFrame <= frame)) {
            key = &mKeys[toUInt(mInverseDuration * ((f32)(mKeyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key++;
                } while (key->mFrame <= frame);
                key--;
            } else {
                do {
                    key--;
                } while (key->mFrame > frame);
            }
        }
    }
    if (key->mFrame == frame || key == last) return key->mValue;
    f32 rate = (frame - key->mFrame) / (key[1].mFrame - key->mFrame);
    return key->mValue * (1.0f - rate) + key[1].mValue * rate;
}
