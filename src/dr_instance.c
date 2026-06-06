#include "dr_instance.h"


// Instance
VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateInstance(const VkInstanceCreateInfo *pCreateInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkInstance *pInstance)
{
    fprintf(stderr, "DR: vkCreateInstance()\n");

    struct dr_instance *instance = malloc(sizeof(struct dr_instance));
    set_loader_magic_value(instance);
    *pInstance = (VkInstance)instance;


    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyInstance(   const VkInstance instance,
                        const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyInstance()\n");

    struct dr_instance *inst = (struct dr_instance *)instance;
    free(inst);
}

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkEnumeratePhysicalDevices(  VkInstance instance,
                                uint32_t *pPhysicalDeviceCount,
                                VkPhysicalDevice *pPhysicalDevices)
{
    fprintf(stderr, "DR: vkEnumeratePhysicalDevices()\n");

    if (pPhysicalDevices == NULL)
    {
        *pPhysicalDeviceCount = 1;
        return VK_SUCCESS;
    }

    struct dr_physical_device *physical_device = malloc(sizeof(struct dr_physical_device));
    set_loader_magic_value(physical_device);
    pPhysicalDevices[0] = (VkPhysicalDevice)physical_device;

    return VK_SUCCESS;
}

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkEnumerateInstanceExtensionProperties(  const char *pLayerName,
                                            uint32_t* pPropertyCount,
                                            VkExtensionProperties *pProperties)
{
    if (pLayerName != NULL)
    {
        fprintf(stderr, "DR: vkEnumerateInstanceExtensionProperties() for layer %s\n", pLayerName);
        return VK_SUCCESS;
    }
        
    fprintf(stderr, "DR: vkEnumerateInstanceExtensionProperties()\n");

    if (pProperties == NULL)
    {
        *pPropertyCount = 2;
        return VK_SUCCESS;
    }

    // Minimal support for vulkaninfo
    strcpy(pProperties[0].extensionName, "VK_KHR_surface");
    pProperties[0].specVersion = 1;
    strcpy(pProperties[1].extensionName, "VK_KHR_wayland_surface");
    pProperties[1].specVersion = 1;

    return VK_SUCCESS;
}                      