#include "dr_driver.h"
#include "dr_framebuffer.h"
#include "dr_image.h"
#include "dr_render_pass.h"
#include "dr_shader_module.h"
#include <dr_device.h>
#include <string.h>


VKAPI_ATTR void VKAPI_CALL
dr_vkGetDeviceQueue(    VkDevice device,
                        uint32_t queueFamilyIndex,
                        uint32_t queueIndex,
                        VkQueue* pQueue)
{
    fprintf(stderr, "DR: vkGetDeviceQueue()\n");

    struct dr_queue *queue = (struct dr_queue*)malloc(sizeof(struct dr_queue));
    set_loader_magic_value(queue);
    *pQueue = (VkQueue)queue;
}                    

// Device
VKAPI_ATTR VkResult VKAPI_CALL 
dr_vkCreateDevice(  VkPhysicalDevice physicalDevice,
                    const VkDeviceCreateInfo *createInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkDevice *pDevice)
{
    fprintf(stderr, "DR: vkCreateDevice()\n");

    struct dr_device *device = malloc(sizeof(struct dr_device));
    set_loader_magic_value(device);
    
    device->physical_device = (struct dr_physical_device*)physicalDevice;
    device->amdgpu_dev = &device->physical_device->instance->amdgpu_dev;

    *pDevice = (VkDevice)device;

    return VK_SUCCESS;
}      

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyDevice( VkDevice vkDevice,
                    const VkAllocationCallbacks* pAllocator)
{
    fprintf(stderr, "DR: vkDestroyDevice()\n");

    struct dr_device *device = (struct dr_device*)vkDevice;
    free(device); 
}                    

VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL 
dr_vkGetDeviceProcAddr(
    VkDevice device,
    const char* pName)
{
    fprintf(stderr, "DR: GetDeviceProcAddr: %s\n", pName);

    if (strcmp(pName, "vkDestroyDevice") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyDevice;
    if (strcmp(pName, "vkGetDeviceQueue") == 0)
        return (PFN_vkVoidFunction)dr_vkGetDeviceQueue;
    if (strcmp(pName, "vkCreateShaderModule") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateShaderModule;
    if (strcmp(pName, "vkDestroyShaderModule") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyShaderModule;
    if (strcmp(pName, "vkCreatePipelineLayout") == 0)
        return (PFN_vkVoidFunction)dr_vkCreatePipelineLayout;
    if (strcmp(pName, "vkDestroyPipelineLayout") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyPipelineLayout;
    if (strcmp(pName, "vkCreateRenderPass") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateRenderPass;
    if (strcmp(pName, "vkDestroyRenderPass") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyRenderPass;
    if (strcmp(pName, "vkCreateGraphicsPipelines") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateGraphicsPipelines;
    if (strcmp(pName, "vkDestroyPipeline") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyPipeline;
    if (strcmp(pName, "vkCreateImage") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateImage;
    if (strcmp(pName, "vkDestroyImage") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyImage;
    if (strcmp(pName, "vkCreateImageView") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateImageView;
    if (strcmp(pName, "vkDestroyImageView") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyImageView;
    if (strcmp(pName, "vkCreateFramebuffer") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateFramebuffer;
    if (strcmp(pName, "vkDestroyFramebuffer") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyFramebuffer;
    if (strcmp(pName, "vkGetImageMemoryRequirements") == 0)
        return (PFN_vkVoidFunction)dr_vkGetImageMemoryRequirements;
    if (strcmp(pName, "vkBindImageMemory") == 0)
        return (PFN_vkVoidFunction)dr_vkBindImageMemory;

    return (PFN_vkVoidFunction)dr_emptyVkFunction; 
}