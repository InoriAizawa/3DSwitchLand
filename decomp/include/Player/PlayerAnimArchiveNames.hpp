#pragma once


// The names of what the player's models share: animations, effects and sounds.
// 0x20 bytes, as far as is known
class PlayerAnimArchiveNames
{
public:
    const char* mAnim; // 0
    const char* mMiniAnim; // 4
    const char* mTailAnim; // 8
    const char* mEffect; // C
    const char* mMiniEffect; // 10
    const char* mSe; // 14
    const char* mMiniSe; // 18
    const char* mDemoAnim; // 1C
};
