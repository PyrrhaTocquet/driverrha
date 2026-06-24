#include "dr_instance.h"
#include "dr_driver.h"
#include <vulkan/vulkan_core.h>
#include <fcntl.h>
#include <xf86drm.h>

static int open_amdgpu_node(void) {
    drmDevicePtr devices[16];
    int n = drmGetDevices2(0, devices, 16);
    if (n < 0) return -1;

    int fd = -1;
    for (int i = 0; i < n; i++) {
        drmDevicePtr d = devices[i];
        if (!(d->available_nodes & (1 << DRM_NODE_RENDER)))
            continue;
        if (d->bustype != DRM_BUS_PCI)
            continue;
        if (d->deviceinfo.pci->vendor_id != 0x1002)  // AMD
            continue;

        fd = open(d->nodes[DRM_NODE_RENDER], O_RDWR);
        if (fd >= 0)
            break;
    }
    drmFreeDevices(devices, n);
    return fd;
}

// Instance
VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateInstance(const VkInstanceCreateInfo *pCreateInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkInstance *pInstance)
{
    fprintf(stderr, "DR: vkCreateInstance()\n");

    struct dr_instance *instance = malloc(sizeof(struct dr_instance));
    set_loader_magic_value(instance);
    
    instance->fd = open_amdgpu_node();
    if (instance->fd < 0)
    {
        fprintf(stderr, "DR: no amdgpu render node found\n");
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    uint32_t major, minor;
    const int ret = amdgpu_device_initialize(instance->fd , &major, &minor, &instance->amdgpu_dev);
    if (ret < 0) {
        fprintf(stderr, "amdgpu_device_initialize failed: %s\n", strerror(errno));
    }

    fprintf(stderr, "%p\n", instance->amdgpu_dev);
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
    physical_device->instance = (struct dr_instance*) instance;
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