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

VKAPI_ATTR static inline VkResult VKAPI_CALL
dr_emptyVkFunction()
{
    return VK_SUCCESS;
}