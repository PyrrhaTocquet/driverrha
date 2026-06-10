#pragma once
#include <dr_driver.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateShaderModule(   VkDevice device,
                        const VkShaderModuleCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkShaderModule *pShaderModule);

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyShaderModule(   VkDevice device,
                            VkShaderModule shaderModule,
                            const VkAllocationCallbacks *pAllocator);