#include <dr_device.h>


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

    return (PFN_vkVoidFunction)dr_emptyVkFunction; 
}