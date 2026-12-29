#pragma once

#include "Types.hpp"

namespace nn { namespace applet { class DisplayCaptureInfo; } }

namespace nn { namespace gxlow { s32 ipcImportDisplayCaptureInfo(s32* session, nn::applet::DisplayCaptureInfo* info); } } // 00296278
namespace nn { namespace applet { s32 leaveToSystemApplet(); } } // 002962BC
