#include <vulkan/vulkan.h>

#include "dr_driver.h"

#include <dr_instance.h>
#include <dr_physical_device.h>
#include <dr_device.h>

VKAPI_ATTR VkResult VKAPI_CALL
vk_icdNegotiateLoaderICDInterfaceVersion(uint32_t *pVersion) {
    if (*pVersion > 5) *pVersion = 5;
    return VK_SUCCESS;
}

// Entry Point
VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL 
vk_icdGetPhysicalDeviceProcAddr(
    VkInstance instance,
    const char* pName)
{
    fprintf(stderr, "DR: GePhysicalDeviceProcAddr: %s\n", pName);

    return (PFN_vkVoidFunction)dr_emptyVkFunction; 
}


VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL 
vk_icdGetInstanceProcAddr(
    VkInstance instance,
    const char* pName)
{
    fprintf(stderr, "DR: GetInstanceProcAddr: %s\n", pName);

    if (strcmp(pName, "vkCreateInstance") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateInstance;
    if (strcmp(pName, "vkDestroyInstance") == 0)
        return (PFN_vkVoidFunction)dr_vkDestroyInstance;
    if (strcmp(pName, "vkEnumeratePhysicalDevices") == 0)
        return (PFN_vkVoidFunction)dr_vkEnumeratePhysicalDevices;
    if (strcmp(pName, "vkGetPhysicalDeviceFeatures") == 0)
        return (PFN_vkVoidFunction )dr_vkGetPhysicalDeviceFeatures;
    if (strcmp(pName, "vkEnumerateInstanceExtensionProperties") == 0)
        return (PFN_vkVoidFunction)dr_vkEnumerateInstanceExtensionProperties;
    if (strcmp(pName, "vkGetPhysicalDeviceProperties") == 0)
        return (PFN_vkVoidFunction)dr_vkGetPhysicalDeviceProperties;
    if (strcmp(pName, "vkGetPhysicalDeviceQueueFamilyProperties") == 0)
        return (PFN_vkVoidFunction)dr_vkGetPhysicalDeviceQueueFamilyProperties;
    if (strcmp(pName, "vkGetPhysicalDeviceMemoryProperties") == 0)
        return (PFN_vkVoidFunction)dr_vkGetPhysicalDeviceMemoryProperties;
    if (strcmp(pName, "vkCreateDevice") == 0)
        return (PFN_vkVoidFunction)dr_vkCreateDevice;
    if (strcmp(pName, "vkGetDeviceProcAddr") == 0)
        return (PFN_vkVoidFunction)dr_vkGetDeviceProcAddr;

    return (PFN_vkVoidFunction)dr_emptyVkFunction; 
}
