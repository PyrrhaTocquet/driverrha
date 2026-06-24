#include <dr_physical_device.h>

#include <dr_driver.h>
#include <libdrm/amdgpu_drm.h>
#include <stdint.h>
#include <string.h>
#include <vulkan/vulkan_core.h>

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

    struct dr_physical_device *physical_device = (void*)physicalDevice;

    uint32_t heap_vram = AMDGPU_GEM_DOMAIN_VRAM;
    uint32_t flags_vram = 0;
    struct amdgpu_heap_info info_vram = {0}; 
    int ret_vram = amdgpu_query_heap_info(physical_device->instance->amdgpu_dev, heap_vram, flags_vram, &info_vram);
    
    if (ret_vram < 0)
    {
        fprintf(stderr, "Failed: %s (errno=%d, fd=%d)\n",
            strerror(errno), errno, physical_device->instance->fd);
    }

    pMemoryProperties->memoryTypeCount = 1;
    pMemoryProperties->memoryTypes[0] = (VkMemoryType){0, 0};
    pMemoryProperties->memoryHeapCount = 1;
    pMemoryProperties->memoryHeaps[0] = (VkMemoryHeap){.size = info_vram.heap_size, .flags = VK_MEMORY_HEAP_DEVICE_LOCAL_BIT};

    fprintf(stderr, "Used VRAM: %ld)\n", info_vram.heap_usage); 

    /*
    uint32_t heap_cpu = AMDGPU_GEM_DOMAIN_GTT;
    uint32_t flags_cpu = AMDGPU_GEM_CREATE_CPU_ACCESS_REQUIRED;
    struct amdgpu_heap_info info_cpu_visible = {0}; 
    int ret_cpu = amdgpu_query_heap_info(physical_device->instance->amdgpu_dev, heap_cpu, flags_cpu, &info_cpu_visible);
    if (ret_cpu < 0)
    {
        fprintf(stderr, "Failed: %s (errno=%d, fd=%d)\n",
            strerror(errno), errno, physical_device->instance->fd);
    }

    pMemoryProperties->memoryTypes[1] = (VkMemoryType){VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 1};
    pMemoryProperties->memoryHeaps[1] = (VkMemoryHeap){.size = info_cpu_visible.heap_size, .flags = 0};
    */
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