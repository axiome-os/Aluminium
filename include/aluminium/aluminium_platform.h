#ifndef ALUMINIUM_PLATFORM_H
#define ALUMINIUM_PLATFORM_H

#include "aluminium.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Forward typedefs for flag types used in struct definitions below.
 * Full definitions remain at the end of this header. */
typedef uint64_t AlPipelineVertexInputStateCreateFlags;
typedef uint64_t AlPipelineInputAssemblyStateCreateFlags;
typedef uint64_t AlPipelineTessellationStateCreateFlags;
typedef uint64_t AlPipelineViewportStateCreateFlags;
typedef uint64_t AlPipelineRasterizationStateCreateFlags;
typedef uint64_t AlPipelineMultisampleStateCreateFlags;
typedef uint64_t AlPipelineDepthStencilStateCreateFlags;
typedef uint64_t AlPipelineColorBlendStateCreateFlags;
typedef uint64_t AlPipelineDynamicStateCreateFlags;

/* ========================================================================
 * Additional structure types referenced by the public API but defined here
 * to keep aluminium.h minimal. These are implementation-facing types that
 * backends and applications fill in when creating resources.
 * ======================================================================== */

/* --- buffer --- */

typedef enum AlSharingMode {
    AL_SHARING_MODE_EXCLUSIVE    = 0,
    AL_SHARING_MODE_CONCURRENT   = 1,
} AlSharingMode;

typedef struct AlBufferCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    AlDeviceSize size;
    AlBufferUsageFlags usage;
    AlSharingMode sharingMode;
    uint32_t queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
} AlBufferCreateInfo;

/* --- texture --- */

typedef enum AlTextureType {
    AL_TEXTURE_TYPE_1D         = 0,
    AL_TEXTURE_TYPE_2D         = 1,
    AL_TEXTURE_TYPE_3D         = 2,
    AL_TEXTURE_TYPE_CUBE       = 3,
} AlTextureType;

typedef enum AlSampleCountFlagBits {
    AL_SAMPLE_COUNT_1_BIT = 0x00000001,
    AL_SAMPLE_COUNT_2_BIT = 0x00000002,
    AL_SAMPLE_COUNT_4_BIT = 0x00000004,
    AL_SAMPLE_COUNT_8_BIT = 0x00000008,
    AL_SAMPLE_COUNT_16_BIT = 0x00000010,
    AL_SAMPLE_COUNT_32_BIT = 0x00000020,
    AL_SAMPLE_COUNT_64_BIT = 0x00000040,
} AlSampleCountFlagBits;
typedef uint64_t AlSampleCountFlags;

typedef enum AlImageTiling {
    AL_IMAGE_TILING_OPTIMAL  = 0,
    AL_IMAGE_TILING_LINEAR   = 1,
} AlImageTiling;

typedef struct AlTextureCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    AlTextureType imageType;
    AlFormat format;
    AlExtent3D extent;
    uint32_t mipLevels;
    uint32_t arrayLayers;
    AlSampleCountFlags samples;
    AlImageTiling tiling;
    AlTextureUsageFlags usage;
    AlSharingMode sharingMode;
    uint32_t queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
    AlImageLayout initialLayout;
} AlTextureCreateInfo;

/* --- render pipeline --- */

typedef enum AlShaderStageFlagBits {
    AL_SHADER_STAGE_VERTEX_BIT   = 0x00000001,
    AL_SHADER_STAGE_TESSELLATION_CONTROL_BIT = 0x00000002,
    AL_SHADER_STAGE_TESSELLATION_EVALUATION_BIT = 0x00000004,
    AL_SHADER_STAGE_GEOMETRY_BIT = 0x00000008,
    AL_SHADER_STAGE_FRAGMENT_BIT = 0x00000010,
    AL_SHADER_STAGE_COMPUTE_BIT  = 0x00000020,
} AlShaderStageFlagBits;
typedef uint64_t AlShaderStageFlags;

typedef struct AlSpecializationMapEntry {
    uint32_t constantID;
    uint32_t offset;
    uint32_t size;
} AlSpecializationMapEntry;

typedef struct AlSpecializationInfo {
    uint32_t mapEntryCount;
    const AlSpecializationMapEntry *pMapEntries;
    uint32_t dataSize;
    const void *pData;
} AlSpecializationInfo;

typedef struct AlPipelineShaderStageCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineShaderStageFlags flags;
    AlShaderStageFlagBits stage;
    AlShaderModule module;
    const char *pName;
    const AlSpecializationInfo *pSpecializationInfo;
} AlPipelineShaderStageCreateInfo;

typedef struct AlVertexInputBindingDescription {
    uint32_t binding;
    uint32_t stride;
    AlVertexInputRate inputRate;
} AlVertexInputBindingDescription;

typedef struct AlVertexInputAttributeDescription {
    uint32_t location;
    uint32_t binding;
    AlFormat format;
    uint32_t offset;
} AlVertexInputAttributeDescription;

typedef struct AlPipelineVertexInputStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineVertexInputStateCreateFlags flags;
    uint32_t vertexBindingDescriptionCount;
    const AlVertexInputBindingDescription *pVertexBindingDescriptions;
    uint32_t vertexAttributeDescriptionCount;
    const AlVertexInputAttributeDescription *pVertexAttributeDescriptions;
} AlPipelineVertexInputStateCreateInfo;

typedef struct AlPipelineInputAssemblyStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineInputAssemblyStateCreateFlags flags;
    AlPrimitiveTopology topology;
    AlBool primitiveRestartEnable;
} AlPipelineInputAssemblyStateCreateInfo;

typedef struct AlPipelineTessellationStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineTessellationStateCreateFlags flags;
    uint32_t patchControlPoints;
} AlPipelineTessellationStateCreateInfo;

typedef struct AlPipelineViewportStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineViewportStateCreateFlags flags;
    uint32_t viewportCount;
    const AlViewport *pViewports;
    uint32_t scissorCount;
    const AlRect2D *pScissors;
} AlPipelineViewportStateCreateInfo;

typedef struct AlPipelineRasterizationStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineRasterizationStateCreateFlags flags;
    AlBool depthClampEnable;
    AlBool rasterizerDiscardEnable;
    AlPolygonMode polygonMode;
    AlCullMode cullMode;
    AlFrontFace frontFace;
    AlBool depthBiasEnable;
    float depthBiasConstantFactor;
    float depthBiasClamp;
    float depthBiasSlopeFactor;
    float lineWidth;
} AlPipelineRasterizationStateCreateInfo;

typedef struct AlPipelineMultisampleStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineMultisampleStateCreateFlags flags;
    AlSampleCountFlags rasterizationSamples;
    AlBool sampleShadingEnable;
    float minSampleShading;
    const AlSampleMask *pSampleMask;
    AlBool alphaToCoverageEnable;
    AlBool alphaToOneEnable;
} AlPipelineMultisampleStateCreateInfo;

typedef struct AlStencilOpState {
    AlStencilOp failOp;
    AlStencilOp passOp;
    AlStencilOp depthFailOp;
    AlCompareOp compareOp;
    uint32_t compareMask;
    uint32_t writeMask;
    uint32_t reference;
} AlStencilOpState;

typedef struct AlPipelineDepthStencilStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineDepthStencilStateCreateFlags flags;
    AlBool depthTestEnable;
    AlBool depthWriteEnable;
    AlCompareOp depthCompareOp;
    AlBool depthBoundsTestEnable;
    AlBool stencilTestEnable;
    AlStencilOpState front;
    AlStencilOpState back;
    float minDepthBounds;
    float maxDepthBounds;
} AlPipelineDepthStencilStateCreateInfo;

typedef struct AlPipelineColorBlendAttachmentState {
    AlBool blendEnable;
    AlBlendFactor srcColorBlendFactor;
    AlBlendFactor dstColorBlendFactor;
    AlBlendOp colorBlendOp;
    AlBlendFactor srcAlphaBlendFactor;
    AlBlendFactor dstAlphaBlendFactor;
    AlBlendOp alphaBlendOp;
    AlColorComponentFlags colorWriteMask;
} AlPipelineColorBlendAttachmentState;

typedef struct AlPipelineColorBlendStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineColorBlendStateCreateFlags flags;
    AlBool logicOpEnable;
    AlLogicOp logicOp;
    uint32_t attachmentCount;
    const AlPipelineColorBlendAttachmentState *pAttachments;
    float blendConstants[4];
} AlPipelineColorBlendStateCreateInfo;

typedef struct AlPipelineDynamicStateCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlPipelineDynamicStateCreateFlags flags;
    uint32_t dynamicStateCount;
    const AlDynamicState *pDynamicStates;
} AlPipelineDynamicStateCreateInfo;

typedef struct AlRenderPipelineCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    uint32_t stageCount;
    const AlPipelineShaderStageCreateInfo *pStages;
    const AlPipelineVertexInputStateCreateInfo *pVertexInputState;
    const AlPipelineInputAssemblyStateCreateInfo *pInputAssemblyState;
    const AlPipelineTessellationStateCreateInfo *pTessellationState;
    const AlPipelineViewportStateCreateInfo *pViewportState;
    const AlPipelineRasterizationStateCreateInfo *pRasterizationState;
    const AlPipelineMultisampleStateCreateInfo *pMultisampleState;
    const AlPipelineDepthStencilStateCreateInfo *pDepthStencilState;
    const AlPipelineColorBlendStateCreateInfo *pColorBlendState;
    const AlPipelineDynamicStateCreateInfo *pDynamicState;
    AlPipelineLayout layout;
    AlRenderPass renderPass;
    uint32_t subpass;
    AlRenderPipeline basePipelineHandle;
    int32_t basePipelineIndex;
} AlRenderPipelineCreateInfo;

typedef struct AlComputePipelineCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    const AlPipelineShaderStageCreateInfo *pStage;
    AlPipelineLayout layout;
    AlRenderPass renderPass;
    uint32_t subpass;
    AlComputePipeline basePipelineHandle;
    int32_t basePipelineIndex;
} AlComputePipelineCreateInfo;

/* --- sampler --- */

typedef enum AlSamplerMipmapMode {
    AL_SAMPLER_MIPMAP_MODE_NEAREST = 0,
    AL_SAMPLER_MIPMAP_MODE_LINEAR  = 1,
} AlSamplerMipmapMode;

typedef enum AlSamplerAddressMode {
    AL_SAMPLER_ADDRESS_MODE_REPEAT                = 0,
    AL_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT       = 1,
    AL_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE         = 2,
    AL_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER       = 3,
    AL_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE  = 4,
} AlSamplerAddressMode;

typedef enum AlBorderColor {
    AL_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK = 0,
    AL_BORDER_COLOR_INT_TRANSPARENT_BLACK   = 1,
    AL_BORDER_COLOR_FLOAT_OPAQUE_BLACK      = 2,
    AL_BORDER_COLOR_INT_OPAQUE_BLACK        = 3,
    AL_BORDER_COLOR_FLOAT_OPAQUE_WHITE      = 4,
    AL_BORDER_COLOR_INT_OPAQUE_WHITE        = 5,
} AlBorderColor;

typedef struct AlSamplerCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    AlFilter magFilter;
    AlFilter minFilter;
    AlSamplerMipmapMode mipmapMode;
    AlSamplerAddressMode addressModeU;
    AlSamplerAddressMode addressModeV;
    AlSamplerAddressMode addressModeW;
    float mipLodBias;
    AlBool anisotropyEnable;
    float maxAnisotropy;
    AlBool compareEnable;
    AlCompareOp compareOp;
    float minLod;
    float maxLod;
    AlBorderColor borderColor;
    AlBool unnormalizedCoordinates;
} AlSamplerCreateInfo;

/* --- sync --- */

typedef uint64_t AlFenceCreateFlags;
typedef uint64_t AlSemaphoreCreateFlags;
typedef uint64_t AlEventCreateFlags;

typedef struct AlFenceCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFenceCreateFlags flags;
} AlFenceCreateInfo;

typedef struct AlSemaphoreCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlSemaphoreCreateFlags flags;
} AlSemaphoreCreateInfo;

typedef struct AlEventCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlEventCreateFlags flags;
} AlEventCreateInfo;

/* --- swapchain / surface --- */

typedef enum AlColorSpaceKHR {
    AL_COLOR_SPACE_SRGB_NONLINEAR = 0,
} AlColorSpaceKHR;

typedef enum AlPresentModeKHR {
    AL_PRESENT_MODE_IMMEDIATE    = 0,
    AL_PRESENT_MODE_MAILBOX      = 1,
    AL_PRESENT_MODE_FIFO         = 2,
    AL_PRESENT_MODE_FIFO_RELAXED = 3,
} AlPresentModeKHR;

typedef enum AlCompositeAlphaFlagBits {
    AL_COMPOSITE_ALPHA_OPAQUE_BIT       = 0x00000001,
    AL_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT = 0x00000002,
    AL_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT = 0x00000004,
    AL_COMPOSITE_ALPHA_INHERIT_BIT      = 0x00000008,
} AlCompositeAlphaFlagBits;
typedef uint64_t AlCompositeAlphaFlags;

typedef struct AlSwapchainCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    AlSurface surface;
    uint32_t minImageCount;
    AlFormat imageFormat;
    AlColorSpaceKHR imageColorSpace;
    AlExtent2D imageExtent;
    uint32_t imageArrayLayers;
    AlTextureUsageFlags imageUsage;
    AlSharingMode imageSharingMode;
    uint32_t queueFamilyIndexCount;
    const uint32_t *pQueueFamilyIndices;
    AlCompositeAlphaFlags preTransform;
    AlCompositeAlphaFlags compositeAlpha;
    AlPresentModeKHR presentMode;
    AlBool clipped;
    AlSwapchain oldSwapchain;
} AlSwapchainCreateInfo;

typedef struct AlSurfaceCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    void *pNativeWindow;
} AlSurfaceCreateInfo;

/* --- memory --- */

typedef struct AlMemoryAllocateInfo {
    AlStructureType sType;
    const void *pNext;
    AlDeviceSize allocationSize;
    uint32_t memoryTypeIndex;
} AlMemoryAllocateInfo;

/* --- command buffer --- */

typedef struct AlCommandBufferCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlCommandBufferPool commandPool;
    AlCommandBufferLevel level;
} AlCommandBufferCreateInfo;

typedef struct AlCommandBufferBeginInfo {
    AlStructureType sType;
    const void *pNext;
    AlCommandBufferUsageFlags flags;
    const AlCommandBufferInheritanceInfo *pInheritanceInfo;
} AlCommandBufferBeginInfo;

typedef struct AlCommandBufferInheritanceInfo {
    AlStructureType sType;
    const void *pNext;
    AlRenderPass renderPass;
    uint32_t subpass;
    AlFramebuffer framebuffer;
    AlBool occlusionQueryEnable;
    AlQueryControlFlags queryFlags;
    AlPipelineStatisticsFlags pipelineStatistics;
} AlCommandBufferInheritanceInfo;

/* --- render pass begin --- */

typedef struct AlRenderPassBeginInfo {
    AlStructureType sType;
    const void *pNext;
    AlRenderPass renderPass;
    AlFramebuffer framebuffer;
    AlRect2D renderArea;
    uint32_t clearValueCount;
    const AlClearValue *pClearValues;
} AlRenderPassBeginInfo;

/* --- transfer --- */

typedef enum AlImageAspectFlags {
    AL_IMAGE_ASPECT_COLOR_BIT    = 0x00000001,
    AL_IMAGE_ASPECT_DEPTH_BIT    = 0x00000002,
    AL_IMAGE_ASPECT_STENCIL_BIT  = 0x00000004,
    AL_IMAGE_ASPECT_METADATA_BIT = 0x00000008,
} AlImageAspectFlags;

typedef struct AlImageSubresourceLayers {
    AlImageAspectFlags aspectMask;
    uint32_t mipLevel;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} AlImageSubresourceLayers;

typedef struct AlImageSubresourceRange {
    AlImageAspectFlags aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} AlImageSubresourceRange;

typedef struct AlBufferCopy {
    AlDeviceSize srcOffset;
    AlDeviceSize dstOffset;
    AlDeviceSize size;
} AlBufferCopy;

typedef struct AlBufferTextureCopy {
    AlBufferImageCopyFlags flags;
    AlDeviceSize bufferOffset;
    uint32_t bufferRowLength;
    uint32_t bufferImageHeight;
    AlImageSubresourceLayers imageSubresource;
    AlOffset3D imageOffset;
    AlExtent3D imageExtent;
} AlBufferTextureCopy;

typedef struct AlBlitRegion {
    AlImageSubresourceLayers srcSubresource;
    AlOffset3D srcOffsets[2];
    AlImageSubresourceLayers dstSubresource;
    AlOffset3D dstOffsets[2];
    AlFilter filter;
} AlBlitRegion;

/* --- synchronization barriers --- */

typedef struct AlMemoryBarrier {
    AlStructureType sType;
    const void *pNext;
    AlAccessFlags srcAccessMask;
    AlAccessFlags dstAccessMask;
} AlMemoryBarrier;

typedef struct AlBufferMemoryBarrier {
    AlStructureType sType;
    const void *pNext;
    AlAccessFlags srcAccessMask;
    AlAccessFlags dstAccessMask;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    AlBuffer buffer;
    AlDeviceSize offset;
    AlDeviceSize size;
} AlBufferMemoryBarrier;

typedef struct AlTextureMemoryBarrier {
    AlStructureType sType;
    const void *pNext;
    AlAccessFlags srcAccessMask;
    AlAccessFlags dstAccessMask;
    AlImageLayout oldLayout;
    AlImageLayout newLayout;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    AlTexture texture;
    AlImageSubresourceRange subresourceRange;
} AlTextureMemoryBarrier;

/* --- queue submit --- */

typedef struct AlQueueSubmit {
    AlStructureType sType;
    const void *pNext;
    uint32_t waitSemaphoreCount;
    const AlSemaphore *pWaitSemaphores;
    const uint64_t *pWaitSemaphoreValues;
    uint32_t commandBufferCount;
    const AlCommandBuffer *pCommandBuffers;
    uint32_t signalSemaphoreCount;
    const AlSemaphore *pSignalSemaphores;
    const uint64_t *pSignalSemaphoreValues;
} AlQueueSubmit;

/* --- debug --- */

typedef uint64_t AlDebugReportFlags;

typedef struct AlDebugReportCallbackCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlDebugReportFlags flags;
    AlDebugCallback pfnCallback;
    void *pUserData;
} AlDebugReportCallbackCreateInfo;

/* ========================================================================
 * Remaining enum / flag types used by the structures above
 * ======================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* ALUMINIUM_PLATFORM_H */
