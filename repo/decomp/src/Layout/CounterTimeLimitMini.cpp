#include "Layout/CounterTimeLimitMini.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Types.hpp"

CounterTimeLimitMini::CounterTimeLimitMini(al::LayoutInitInfo* info)
    : al::SimpleLayoutAppearWaitEnd("\203\136\203\103\203\200\203\212\203\176\203\142\203\147\203\112\203\105\203\223\203\136\201\133\203\176\203\152" /* タイムリミットカウンターミニ */, "CounterTimeLimitMini", *info, NULL)
{

}
