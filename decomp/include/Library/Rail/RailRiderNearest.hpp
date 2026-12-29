#pragma once


namespace al { class MessageHolder; }

namespace nn { namespace applet { bool isPowerButtonPressed(); } } // 00242A78
namespace nn { namespace applet { bool isHomeButtonPressed(); } } // 00242A88
namespace rp { al::MessageHolder* getSystemMessage(const char* messageName); } // 00242AA8
