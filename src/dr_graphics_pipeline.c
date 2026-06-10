#include "dr_driver.h"
#include <vulkan/vulkan_core.h>
#include <dr_graphics_pipeline.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateGraphicsPipelines(   VkDevice device,
                                VkPipelineCache pipelineCache,
                                uint32_t createInfoCount,
                                const VkGraphicsPipelineCreateInfo *pCreateInfos,
                                const VkAllocationCallbacks* pAllocator,
                                VkPipeline *pPipelines)
{
    fprintf(stderr, "DR: vkCreateGraphicsPipelines()\n");

    struct dr_graphics_pipeline *pipeline = malloc(sizeof(struct dr_graphics_pipeline));
    *pPipelines = (VkPipeline)pipeline;

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyPipeline(   VkDevice device,
                        VkPipeline pipeline,
                        const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyPipeline()\n");

    free((struct dr_graphics_pipeline*)pipeline);
}                        