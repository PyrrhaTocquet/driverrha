#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateGraphicsPipelines(   VkDevice device,
                                VkPipelineCache pipelineCache,
                                uint32_t createInfoCount,
                                const VkGraphicsPipelineCreateInfo *pCreateInfos,
                                const VkAllocationCallbacks* pAllocator,
                                VkPipeline *pPipelines);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyPipeline(   VkDevice device,
                        VkPipeline pipeline,
                        const VkAllocationCallbacks *pAllocator);