f32 nw::anim::Hermite128Segment::calcHermite(nw::anim::ResFloatSegment* segment, f32 frame)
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
    return nw::anim::interpolateHermite(key->mValue, key->mOutSlope, key[1].mValue, key[1].mInSlope, frame - key->mFrame, key[1].mFrame - key->mFrame);
}
