#pragma once

#include <vulkan/vk_icd.h>
#include <vulkan/vulkan_core.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <amdgpu_drm.h>
#include <amdgpu.h>

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_PIPELINE_STAGES 2

enum dr_shader_stage {
    VERTEX_SHADER = 0,
    FRAGMENT_SHADER = 1,
};

struct dr_instance
{
    VK_LOADER_DATA loader_data;
    int fd;
    amdgpu_device_handle amdgpu_dev;
};

struct dr_physical_device
{
    VK_LOADER_DATA loader_data;
    struct dr_instance *instance;
};

struct dr_device
{
    VK_LOADER_DATA loader_data;
    struct dr_physical_device *physical_device;
    amdgpu_device_handle *amdgpu_dev;
};

struct dr_queue
{
    VK_LOADER_DATA smth;
};

struct dr_shader_module
{
    size_t code_size;
    const uint32_t *spvCode;
    uint8_t *amdCode;
    enum dr_shader_stage stage;
    amdgpu_bo_handle bo;
    uint64_t va;
    amdgpu_va_handle va_handle;
};

struct dr_pipeline_layout
{
    uint32_t emptyForNow;
};

struct dr_render_pass
{
    uint32_t emptyForNow;
};

struct dr_graphics_pipeline
{
    enum dr_shader_stage stages[MAX_PIPELINE_STAGES];
    struct dr_shader_module modules[MAX_PIPELINE_STAGES];
};

struct dr_framebuffer
{
    uint32_t emptyForNow;
};

struct dr_image
{
    amdgpu_bo_handle bo;
    uint64_t size;
    uint64_t va;
    amdgpu_va_handle va_handle;
};

struct dr_image_view
{
    uint32_t emptyForNow;
    struct dr_image *image;
};

VKAPI_ATTR static inline VkResult VKAPI_CALL
dr_emptyVkFunction()
{
    return VK_SUCCESS;
}