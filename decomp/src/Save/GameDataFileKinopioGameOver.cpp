#include "Layout/FileInfo.hpp"
#include "Types.hpp"

void GameDataFile::nextKinopioGameOver()
{
    mKinopioGameOverIndex = ((s8)mKinopioGameOverIndex + 1) % 0xA;
}
