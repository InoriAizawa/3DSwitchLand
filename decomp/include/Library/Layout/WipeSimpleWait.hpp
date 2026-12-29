#pragma once


namespace al { namespace NrvWipeSimple { class WipeSimpleNrvWait; } }

void deleteArray(void* memory); // 00255678
namespace rp { bool isWipeClosed(); } // 002556DC

extern al::NrvWipeSimple::WipeSimpleNrvWait sWipeSimpleNrvWait;
