#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateRenderPass(  VkDevice device,
                        const VkRenderPassCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkRenderPass *pRenderPass);

VKAPI_ATTR void VKAPI_CALL                        
dr_vkDestroyRenderPass( VkDevice device,
                        VkRenderPass renderPass,
                        const VkAllocationCallbacks *pAllocator);