#pragma once


namespace sead { class TaskBase; }
namespace sead { class TaskConstructArg; }

namespace sead { sead::TaskBase* createAudioMgrTask(const sead::TaskConstructArg& arg); } // 0039A764
namespace sead { sead::TaskBase* createControllerMgrTask(const sead::TaskConstructArg& arg); } // 0039A7AC
