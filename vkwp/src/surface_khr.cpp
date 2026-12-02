// Copyright 2026 Shirao Shotaro, WhiteAtelier
// SPDX-License-Identifier: MIT
//
// See the LICENSE file in the project root for the full license text.

#include "vkwp/surface_khr.hpp"

#include "impl/assert.hpp"
#include "impl/deleter.hpp"

#include "vkwp/instance.hpp"
#include "vkwp/vulkan_error.hpp"
#include "vkwp/vulkan_functions.hpp"

#if VKWP_SUPPORT_GLFW_SURFACE
#    ifndef GLFW_INCLUDE_NONE
#        define GLFW_INCLUDE_NONE
#    endif
#    include <GLFW/glfw3.h>
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// _delete() overload
//
///////////////////////////////////////////////////////////////////////////////////////////////////
template <>
void
vkwp::impl::_delete(VkSurfaceKHR i, PFN_vkDestroySurfaceKHR fn, const std::tuple<VkInstance> & args) noexcept
{
    fn(std::get<0>(args), i, nullptr);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
//
// PipelineCache class
//
///////////////////////////////////////////////////////////////////////////////////////////////////
vkwp::SurfaceKHR
vkwp::SurfaceKHR::importExternal(std::string label, const Instance & instance, const VkSurfaceKHR external)
{
    VKWP_VALIDATE_ARG(instance);
    VKWP_VALIDATE_ARG(external);
    return SurfaceKHR{ std::move(label), external, static_cast<VkInstance>(instance) };
}

/* STATIC */
#if VKWP_SUPPORT_GLFW_SURFACE
vkwp::SurfaceKHR
vkwp::SurfaceKHR::createGLFWSurfaceKHR(std::string             label,
                                       const Instance &        instance,
                                       GLFWwindow * const      window,
                                       const VulkanFunctions * functions)
{
    SurfaceKHR   ret{ std::move(label) };
    auto * const destroy_fn = (functions != nullptr && functions->vkDestroySurfaceKHR != nullptr)
                                ? functions->vkDestroySurfaceKHR
                                : vkDestroySurfaceKHR;
    VulkanError::check(  //
        glfwCreateWindowSurface(instance, window, nullptr, ret._reset(destroy_fn, instance)),
        "Failed to glfwCreateWindowSurface().");
    return ret;
}
#endif

#if VKWP_SUPPORT_WIN32_SURFACE
/* STATIC */
vkwp::SurfaceKHR
vkwp::SurfaceKHR::createWin32SurfaceKHR(std::string                     label,
                                        const Instance &                instance,
                                        const HINSTANCE                 h_instance,
                                        const HWND                      hwnd,
                                        const OptionalCreateArgsWin32 & opt_args)
{
    SurfaceKHR                  ret{ std::move(label) };
    VkWin32SurfaceCreateInfoKHR ci{
        .sType     = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
        .pNext     = opt_args.p_next,
        .flags     = opt_args.flags,
        .hinstance = h_instance,
        .hwnd      = hwnd,
    };
    auto * const create_fn  = (opt_args.functions != nullptr && opt_args.functions->vkCreateWin32SurfaceKHR != nullptr)
                                ? opt_args.functions->vkCreateWin32SurfaceKHR
                                : vkCreateWin32SurfaceKHR;
    auto * const destroy_fn = (opt_args.functions != nullptr && opt_args.functions->vkDestroySurfaceKHR != nullptr)
                                ? opt_args.functions->vkDestroySurfaceKHR
                                : vkDestroySurfaceKHR;

    VulkanError::check(  //
        create_fn(instance, &ci, nullptr, ret._reset(destroy_fn, instance)),
        "Failed to vkCreateWin32SurfaceKHR().");
    return ret;
}
#endif

#if VKWP_SUPPORT_WAYLAND_SURFACE
/* STATIC */
vkwp::SurfaceKHR
vkwp::SurfaceKHR::createWaylandSurfaceKHR(std::string label,
                                        const Instance & instance,
                                        struct wl_display * const display,
                                        struct wl_surface * const surface)
{
    return createWaylandSurfaceKHR(std::move(label), instance, display, surface, {});
}

/* STATIC */
vkwp::SurfaceKHR
vkwp::SurfaceKHR::createWaylandSurfaceKHR(std::string                       label,
                                        const Instance &                  instance,
                                        struct wl_display * const         display,
                                        struct wl_surface * const         surface,
                                        const OptionalCreateArgsWayland & opt_args)
{
    SurfaceKHR ret{ std::move(label) };
    VkWaylandSurfaceCreateInfoKHR ci{
        .sType   = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
        .pNext   = opt_args.p_next,
        .flags   = opt_args.flags,
        .display = display,
        .surface = surface,
    };
    const auto * const functions = opt_args.functions;
    PFN_vkCreateWaylandSurfaceKHR create_fn = functions != nullptr ? functions->vkCreateWaylandSurfaceKHR : nullptr;
    if (create_fn == nullptr)
    {
        auto * const get_instance_proc_addr_fn = (functions != nullptr && functions->vkGetInstanceProcAddr != nullptr)
                                                   ? functions->vkGetInstanceProcAddr
                                                   : vkGetInstanceProcAddr;
        create_fn = reinterpret_cast<PFN_vkCreateWaylandSurfaceKHR>(
            get_instance_proc_addr_fn(instance, "vkCreateWaylandSurfaceKHR"));
        if (create_fn == nullptr)
        {
            VulkanError::check(VK_ERROR_EXTENSION_NOT_PRESENT, "Failed to resolve vkCreateWaylandSurfaceKHR().");
        }
    }
    auto * const destroy_fn = (opt_args.functions != nullptr && opt_args.functions->vkDestroySurfaceKHR != nullptr)
                                ? opt_args.functions->vkDestroySurfaceKHR
                                : vkDestroySurfaceKHR;

    VulkanError::check(
        create_fn(instance, &ci, nullptr, ret._reset(destroy_fn, instance)),
        "Failed to vkCreateWaylandSurfaceKHR().");
    return ret;
}
#endif
