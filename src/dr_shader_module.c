#include "dr_driver.h"
#include <dr_shader_module.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateShaderModule(   VkDevice device,
                            const VkShaderModuleCreateInfo *pCreateInfo,
                            const VkAllocationCallbacks *pAllocator,
                            VkShaderModule *pShaderModule)
{
    fprintf(stderr, "DR: vkCreateShaderModule()\n");

    struct dr_shader_module *shader_module = malloc(sizeof(struct dr_shader_module));

    shader_module->code_size = pCreateInfo->codeSize;
    shader_module->spvCode = pCreateInfo->pCode;

    shader_module->amdCode = malloc(138);

    *pShaderModule = (VkShaderModule)shader_module;

    return VK_SUCCESS;
}


VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyShaderModule(   VkDevice device,
                            VkShaderModule shaderModule,
                            const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyShaderModule()\n");

    struct dr_shader_module *shader_module = (struct dr_shader_module*)shaderModule;

    free(shader_module->amdCode);
    free(shader_module);
}                            
                            