#pragma once
#include <dr_driver.h>

#include <vulkan/vulkan_core.h>

#include "dr_shader_module.h"
#include "dr_pipeline_layout.h"
#include "dr_render_pass.h"
#include "dr_graphics_pipeline.h"
#include "dr_framebuffer.h"
#include "dr_image.h"

VKAPI_ATTR void VKAPI_CALL
dr_vkGetDeviceQueue(    VkDevice device,
                        uint32_t queueFamilyIndex,
                        uint32_t queueIndex,
                        VkQueue* pQueue);

VKAPI_ATTR VkResult VKAPI_CALL 
dr_vkCreateDevice(  VkPhysicalDevice physicalDevice,
                    const VkDeviceCreateInfo *createInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkDevice *pDevice);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyDevice( VkDevice vkDevice,
                    const VkAllocationCallbacks* pAllocator);

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL 
dr_vkGetDeviceProcAddr(
    VkDevice device,
    const char* pName);