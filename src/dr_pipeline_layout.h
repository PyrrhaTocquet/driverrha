#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreatePipelineLayout(  VkDevice device,
                            const VkPipelineLayoutCreateInfo *pCreateInfo,
                            const VkAllocationCallbacks *pAllocator,
                            VkPipelineLayout *pPipelineLayout);

VKAPI_ATTR void VKAPI_CALL                            
dr_vkDestroyPipelineLayout( VkDevice device,
                            VkPipelineLayout pipelineLayout,
                            const VkAllocationCallbacks *pAllocator);                            