#pragma once

#include "Types.hpp"

class ProductStateKinopioGameOver;
class ProductStateKinopioGameOverNrvLoad;

namespace rp { void nextKinopioGameOver(); } // 00138EF8
namespace rp { const char* getKinopioGameOverStageName(s32 index); } // 00140EE4
namespace rp { void killKinopioGameOverScene(ProductStateKinopioGameOver* state); } // 001B5FB0
namespace rp { s32 getKinopioGameOverIndex(); } // 00327084

extern ProductStateKinopioGameOverNrvLoad sProductStateKinopioGameOverNrvLoad;
