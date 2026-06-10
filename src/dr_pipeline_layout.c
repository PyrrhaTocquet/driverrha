#include "dr_driver.h"
#include <dr_pipeline_layout.h>
#include <vulkan/vulkan_core.h>


VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreatePipelineLayout(  VkDevice device,
                            const VkPipelineLayoutCreateInfo *pCreateInfo,
                            const VkAllocationCallbacks *pAllocator,
                            VkPipelineLayout *pPipelineLayout)
{
    fprintf(stderr, "DR: vkCreatePipelineLayout()\n");
    
    struct dr_pipeline_layout *layout = malloc(sizeof(struct dr_pipeline_layout));
    *pPipelineLayout = (VkPipelineLayout)layout;

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL                            
dr_vkDestroyPipelineLayout( VkDevice device,
                            VkPipelineLayout pipelineLayout,
                            const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyPipelineLayout()\n");
    free((struct dr_pipeline_layout*)pipelineLayout);
}                                
