# The Switch's toolchain for the normal CMake of Windows (tools/switch_build.py). devkitPro's own file, with one thing
# around it: that stops when CMake is a Windows program, as devkitPro expects MSYS2's. Here all of the build, CMake, Ninja
# and devkitPro's compiler, are Windows programs which call each other with Windows' paths, and DEVKITPRO is one, too.
set(nl_host_is_windows "${CMAKE_HOST_WIN32}")
set(CMAKE_HOST_WIN32 "")
include("$ENV{DEVKITPRO}/cmake/Switch.cmake")
set(CMAKE_HOST_WIN32 "${nl_host_is_windows}")
