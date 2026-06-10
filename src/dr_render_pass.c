#include "dr_driver.h"
#include <vulkan/vulkan_core.h>
#include <dr_render_pass.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateRenderPass(  VkDevice device,
                        const VkRenderPassCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkRenderPass *pRenderPass)
{
    fprintf(stderr, "DR: vkCreateRenderPass()\n");
    
    struct dr_render_pass *render_pass = malloc(sizeof(struct dr_render_pass));
    *pRenderPass = (VkRenderPass)render_pass;

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL                        
dr_vkDestroyRenderPass( VkDevice device,
                        VkRenderPass renderPass,
                        const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyRenderPass()\n");

    free((struct dr_render_pass*)renderPass);
}                    
