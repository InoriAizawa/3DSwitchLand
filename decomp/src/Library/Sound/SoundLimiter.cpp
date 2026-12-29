#include "Library/Sound/SoundLimiter.hpp"

#include "Library/Sound/SoundDirector.hpp"

void al::SoundLimiter::limit(al::SoundDirector* director)
{
    doLimit(director);
}

al::SoundLimiter::SoundLimiter()
{

}
