#include "Library/Sead/AudioTaskInstance.hpp"

#include "Library/Sead/AudioTask.hpp"
#include "System/RootTask.hpp"

void sead::setAudioTaskInstance(sead::AudioTask* audioTask)
{
    if (!sAudioTask) {
        sAudioTask = audioTask;
        audioTask->mIsInstance = true;
    }
}
