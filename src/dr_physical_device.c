#include <dr_physical_device.h>

#include <dr_driver.h>

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice,
                            VkPhysicalDeviceFeatures* pFeatures)
{
    fprintf(stderr, "DR: vkGetPhysicalDeviceFeatures()\n");
    uint32_t *fields = (uint32_t*)pFeatures;
    for (uint32_t i = 0u; i < sizeof(VkPhysicalDeviceFeatures) / sizeof(uint32_t); i++)
    {
        fields[i] = 0u;
    }
}

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice,
                            VkPhysicalDeviceProperties* pProperties)
{
    fprintf(stderr, "DR: vkGetPhysicalDeviceProperties()\n");
    uint32_t *fields = (uint32_t*)pProperties;
    for (uint32_t i = 0u; i < sizeof(VkPhysicalDeviceProperties) / sizeof(uint32_t); i++)
    {
        fields[i] = 0u;
    }

    pProperties->apiVersion = VK_API_VERSION_1_0;
    pProperties->driverVersion = 1;
    pProperties->vendorID = 0x1234; // TODO
    pProperties->deviceID = 0x0001;
    pProperties->deviceType = VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;
    strcpy(pProperties->deviceName, "driverrha");
    pProperties->limits.maxImageDimension2D = 4096;
    pProperties->limits.framebufferColorSampleCounts = VK_SAMPLE_COUNT_1_BIT;
    pProperties->limits.framebufferDepthSampleCounts = VK_SAMPLE_COUNT_1_BIT;
}

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceMemoryProperties( VkPhysicalDevice physicalDevice,
                                        VkPhysicalDeviceMemoryProperties* pMemoryProperties)
{
    fprintf(stderr, "DR: vkGetPhysicalDeviceMemoryProperties()\n");

    pMemoryProperties->memoryTypeCount = 1;
    pMemoryProperties->memoryTypes[0] = (VkMemoryType){VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, 0};
    pMemoryProperties->memoryHeapCount = 1;
    pMemoryProperties->memoryHeaps[0] = (VkMemoryHeap){.size = 8 * 1000000u, .flags = VK_MEMORY_HEAP_DEVICE_LOCAL_BIT};
}                                        

// Queues
VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceQueueFamilyProperties(    VkPhysicalDevice physicalDevice,
                                                uint32_t *pQueueFamilyPropertyCount,
                                                VkQueueFamilyProperties *pQueueFamilyProperties)
{
    fprintf(stderr, "DR: vkGetPhysicalDeviceQueueFamilyProperties()\n");
    
    if (pQueueFamilyProperties == NULL)
    {
        *pQueueFamilyPropertyCount = 1;
        return;
    }

    pQueueFamilyProperties[0].queueFlags = VK_QUEUE_GRAPHICS_BIT;
    pQueueFamilyProperties[0].queueCount = 1;
    pQueueFamilyProperties[0].timestampValidBits = 0;
    pQueueFamilyProperties[0].minImageTransferGranularity = (VkExtent3D){1, 1, 1};
}