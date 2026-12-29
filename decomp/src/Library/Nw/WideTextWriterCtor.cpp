#include "Library/Nw/WideTextWriterCtor.hpp"

#include "Library/Nw/WideTextWriter.hpp"

nw::font::WideTextWriter::WideTextWriter()
{
    initCharWriter();
    mWidthLimit = 3.40282347e38f;
    mCharSpace = 0.0f;
    mLineSpace = 0.0f;
    mTabWidth = 4;
    mDrawFlags = 0;
    mTagProcessor = &sWideTagProcessor;
}
