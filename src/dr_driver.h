#pragma once

#include <vulkan/vk_icd.h>
#include <vulkan/vulkan_core.h>

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

struct dr_instance
{
    VK_LOADER_DATA loader_data;
};

struct dr_physical_device
{
    VK_LOADER_DATA loader_data;
};

struct dr_device
{
    VK_LOADER_DATA loader_data;
};

struct dr_queue
{
    VK_LOADER_DATA smth;
};

struct dr_shader_module
{
    size_t code_size;
    const uint32_t *pCode;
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
    uint32_t emptyForNow;
};

VKAPI_ATTR static inline VkResult VKAPI_CALL
dr_emptyVkFunction()
{
    return VK_SUCCESS;
}