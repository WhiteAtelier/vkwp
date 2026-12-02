// Copyright 2026 Shirao Shotaro, WhiteAtelier
// SPDX-License-Identifier: MIT
//
// See the LICENSE file in the project root for the full license text.

#ifndef VKWP_VULKAN_HPP
#define VKWP_VULKAN_HPP

#include <vkwp/config.hpp>
#include <vulkan/vulkan.h>


#if VKWP_SUPPORT_WAYLAND_SURFACE
#    include <vulkan/vulkan_wayland.h>
#endif

#if VKWP_SUPPORT_WIN32_SURFACE
// clang-format off
#    include <windows.h>
#    include <vulkan/vulkan_win32.h>
// clang-format on
#endif

#endif
