#include "dr_driver.h"
#include <vulkan/vulkan_core.h>
#include <dr_framebuffer.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateFramebuffer( VkDevice device,
                        const VkFramebufferCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkFramebuffer *pFramebuffer)
{
    fprintf(stderr, "DR: vkCreateFramebuffer()\n");

    struct dr_framebuffer *framebuffer = malloc(sizeof(struct dr_framebuffer));
    *pFramebuffer = (VkFramebuffer)framebuffer;

    return VK_SUCCESS;
}                        

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyFramebuffer(    VkDevice device,
                            VkFramebuffer framebuffer,
                            const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyFramebuffer()\n");

    free((struct dr_framebuffer*)framebuffer);
}                            