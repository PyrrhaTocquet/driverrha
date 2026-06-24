#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateImage(   VkDevice device,
                    const VkImageCreateInfo *pCreateInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkImage *pImage);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyImage(  VkDevice device,
                    VkImage image,
                    const VkAllocationCallbacks *pAllocator);

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateImageView(   VkDevice device,
                        const VkImageViewCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkImageView *pView);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyImageView(  VkDevice device,
                        VkImageView imageView,
                        const VkAllocationCallbacks *pAllocator);

VKAPI_ATTR void VKAPI_CALL
dr_vkGetImageMemoryRequirements(    VkDevice device,
                                    VkImage image,
                                    VkMemoryRequirements pMemoryRequirements);

VKAPI_ATTR VkResult VKAPI_CALL                                    
dr_vkBindImageMemory(   VkDevice device,
                        VkImage image,
                        VkDeviceMemory memory,
                        VkDeviceSize memoryOffset);