#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateFramebuffer( VkDevice device,
                        const VkFramebufferCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkFramebuffer *pFramebuffer);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyFramebuffer(    VkDevice device,
                            VkFramebuffer framebuffer,
                            const VkAllocationCallbacks *pAllocator);                        