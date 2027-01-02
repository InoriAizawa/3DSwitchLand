# The Switch 2's toolchain for the normal CMake of Windows (tools/switch_build.py): libounce's own file, with the same thing
# around it as switch-windows.cmake has for the Switch 1.
set(nl_host_is_windows "${CMAKE_HOST_WIN32}")
set(CMAKE_HOST_WIN32 "")
include("$ENV{DEVKITPRO}/libounce/cmake/Switch2.cmake")
set(CMAKE_HOST_WIN32 "${nl_host_is_windows}")
