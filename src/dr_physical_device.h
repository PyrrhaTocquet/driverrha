#pragma once
#include <dr_driver.h>


VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceFeatures(VkPhysicalDevice physicalDevice,
                            VkPhysicalDeviceFeatures* pFeatures);

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceProperties(VkPhysicalDevice physicalDevice,
                            VkPhysicalDeviceProperties* pProperties);

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceMemoryProperties( VkPhysicalDevice physicalDevice,
                                        VkPhysicalDeviceMemoryProperties* pMemoryProperties);

VKAPI_ATTR void VKAPI_CALL
dr_vkGetPhysicalDeviceQueueFamilyProperties(    VkPhysicalDevice physicalDevice,
                                                uint32_t *pQueueFamilyPropertyCount,
                                                VkQueueFamilyProperties *pQueueFamilyProperties);                                        