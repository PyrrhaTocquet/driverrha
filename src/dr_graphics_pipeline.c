#include "dr_driver.h"
#include <vulkan/vulkan_core.h>
#include <dr_graphics_pipeline.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateGraphicsPipelines(   VkDevice device,
                                VkPipelineCache pipelineCache,
                                uint32_t createInfoCount,
                                const VkGraphicsPipelineCreateInfo *pCreateInfos,
                                const VkAllocationCallbacks* pAllocator,
                                VkPipeline *pPipelines)
{
    fprintf(stderr, "DR: vkCreateGraphicsPipelines()\n");
    const struct dr_device *dev = (struct dr_device*)device;

    struct dr_graphics_pipeline *pipeline = malloc(sizeof(struct dr_graphics_pipeline));

    for (size_t i  = 0; i < MAX_PIPELINE_STAGES; i++)
    {
        switch (pCreateInfos->pStages[i].stage)
        {
            case VK_SHADER_STAGE_VERTEX_BIT:
                pipeline->stages[i] = VERTEX_SHADER;
                break;
            case VK_SHADER_STAGE_FRAGMENT_BIT:
                pipeline->stages[i] = FRAGMENT_SHADER;
                break;
            default:
                break;
        }
        pipeline->modules[i] = *(struct dr_shader_module*)pCreateInfos->pStages[i].module;

        FILE *file_ptr;
        if (pipeline->stages[i] == FRAGMENT_SHADER)
        {
            if ((file_ptr = fopen("fragment_raw.bin", "rb")) == NULL)
            {
                fprintf(stderr, "DR: failed to open fragment raw.bin\n");
            }

            fread(pipeline->modules[i].amdCode, sizeof(uint8_t), 138, file_ptr);
            fclose(file_ptr);
        }
        else if (pipeline->stages[i] == VERTEX_SHADER)
        {
            if ((file_ptr = fopen("vertex_raw.bin", "rb")) == NULL) {
                fprintf(stderr, "DR: failed to open vertex raw.bin\n");
            }

            fread(pipeline->modules[i].amdCode, sizeof(uint8_t), 138, file_ptr);
            fclose(file_ptr);
        }

        struct amdgpu_bo_alloc_request alloc_request = {0};
        alloc_request.alloc_size = 256;

        if (amdgpu_bo_alloc(*dev->amdgpu_dev, &alloc_request, &pipeline->modules[i].bo) < 0)
        {
            fprintf(stderr, "Could not allocate shader module buffer BO");
        }

        void* cpu_addr;
        amdgpu_bo_cpu_map(pipeline->modules[i].bo, &cpu_addr);
        memcpy(cpu_addr, pipeline->modules[i].amdCode, 138);
        amdgpu_bo_cpu_unmap(pipeline->modules[i].bo);

        if (amdgpu_va_range_alloc(*dev->amdgpu_dev, amdgpu_gpu_va_range_general, alloc_request.alloc_size, 0, 0, &pipeline->modules[i].va, &pipeline->modules[i].va_handle, 0) < 0)
        {
            fprintf(stderr, "DR: failed to allocate va range for shader module\n");
        }

        if (amdgpu_bo_va_op
            (pipeline->modules[i].bo, 0, alloc_request.alloc_size, pipeline->modules[i].va, 0, AMDGPU_VA_OP_MAP) < 0)
        {
            fprintf(stderr, "Could not map shader module BO");
        }
    }

    *pPipelines = (VkPipeline)pipeline;
    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyPipeline(   VkDevice device,
                        VkPipeline pipeline,
                        const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyPipeline()\n");

    free((struct dr_graphics_pipeline*)pipeline);
}                        