#pragma once
#include <dr_driver.h>


VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateInstance(const VkInstanceCreateInfo *pCreateInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkInstance *pInstance);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyInstance(   const VkInstance instance,
                        const VkAllocationCallbacks *pAllocator);

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkEnumeratePhysicalDevices(  VkInstance instance,
                                uint32_t *pPhysicalDeviceCount,
                                VkPhysicalDevice *pPhysicalDevices);

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkEnumerateInstanceExtensionProperties(  const char *pLayerName,
                                            uint32_t* pPropertyCount,
                                            VkExtensionProperties *pProperties);