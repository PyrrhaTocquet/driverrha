#include "dr_driver.h"
#include <dr_image.h>
#include <inttypes.h>
#include <vulkan/vulkan_core.h>

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateImage(   VkDevice device,
                    const VkImageCreateInfo *pCreateInfo,
                    const VkAllocationCallbacks *pAllocator,
                    VkImage *pImage)
{
    fprintf(stderr, "DR: vkCreateImage()\n");
    struct dr_image *image = malloc(sizeof(struct dr_image));
    *pImage = (VkImage)image;

    struct dr_device* dev = (struct dr_device*)device;

    struct amdgpu_bo_alloc_request alloc_request = {0};
    alloc_request.alloc_size = pCreateInfo->extent.width * pCreateInfo->extent.height * pCreateInfo->extent.depth * 4 * 4; // R8G8B8A8

    if (amdgpu_bo_alloc(*dev->amdgpu_dev, &alloc_request, &image->bo) < 0)
    {
        fprintf(stderr, "Could not allocate image BO");
    }
    void* cpu_addr;
    amdgpu_bo_cpu_map(image->bo, &cpu_addr);
    memset(cpu_addr, 0, alloc_request.alloc_size);
    amdgpu_bo_cpu_unmap(image->bo);

    if (amdgpu_va_range_alloc(*dev->amdgpu_dev, amdgpu_gpu_va_range_general, alloc_request.alloc_size, 0, 0, &image->va, &image->va_handle, 0) < 0)
    {
        fprintf(stderr, "DR: failed to allocate va range for shader module\n");
    }

    if (amdgpu_bo_va_op
        (image->bo, 0, alloc_request.alloc_size, image->va, 0, AMDGPU_VA_OP_MAP) < 0)
    {
        fprintf(stderr, "Could not map shader module BO");
    }

    image->size = alloc_request.alloc_size;

    return VK_SUCCESS;
}                    

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyImage(  VkDevice device,
                    VkImage image,
                    const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyImage()\n");

    struct dr_image *img = (struct dr_image*)image;

    if (amdgpu_bo_free(img->bo) < 0) {
        fprintf(stderr, "DR: Couldn't free image buffer\n");
    }
    free((struct dr_image*)image);
}                    

VKAPI_ATTR VkResult VKAPI_CALL
dr_vkCreateImageView(   VkDevice device,
                        const VkImageViewCreateInfo *pCreateInfo,
                        const VkAllocationCallbacks *pAllocator,
                        VkImageView *pView)
{
    fprintf(stderr, "DR: vkCreateImageView()\n");
    struct dr_image_view *image_view = malloc(sizeof(struct dr_image_view));
    image_view->image = (struct dr_image*)pCreateInfo->image;
    *pView = (VkImageView)image_view;

    return VK_SUCCESS;
}

VKAPI_ATTR void VKAPI_CALL
dr_vkDestroyImageView(  VkDevice device,
                        VkImageView imageView,
                        const VkAllocationCallbacks *pAllocator)
{
    fprintf(stderr, "DR: vkDestroyImageView()\n");

    free((struct dr_image_view*)imageView);
}

VKAPI_ATTR void VKAPI_CALL
dr_vkGetImageMemoryRequirements(    VkDevice device,
                                    VkImage image,
                                    VkMemoryRequirements pMemoryRequirements)
{
    fprintf(stderr, "DR: vkGetImageMemoryRequirements()\n");
}

VKAPI_ATTR VkResult VKAPI_CALL                                    
dr_vkBindImageMemory(   VkDevice device,
                        VkImage image,
                        VkDeviceMemory memory,
                        VkDeviceSize memoryOffset)
{
    fprintf(stderr, "DR: vkBindImageMemory()\n");

    return VK_SUCCESS;
}                        