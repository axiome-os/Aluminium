#ifndef ALUMINIUM_H
#define ALUMINIUM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================
 * Export macro (standalone fallback; CMake may override via
 * generate_export_header)
 * ======================================================================== */

#ifndef ALUMINIUM_API
#if defined(_WIN32)
#if defined(ALUMINIUM_BUILDING_DLL)
#define ALUMINIUM_API __declspec(dllexport)
#else
#define ALUMINIUM_API __declspec(dllimport)
#endif
#else
#define ALUMINIUM_API
#endif
#endif

/* ========================================================================
 * Version
 * ======================================================================== */

#define ALUMINIUM_VERSION_MAJOR 1
#define ALUMINIUM_VERSION_MINOR 0
#define ALUMINIUM_VERSION_PATCH 0

#define ALUMINIUM_MAKE_VERSION(major, minor, patch) \
    (((major) << 22) | ((minor) << 12) | (patch))

#define ALUMINIUM_VERSION \
    ALUMINIUM_MAKE_VERSION(ALUMINIUM_VERSION_MAJOR, \
                           ALUMINIUM_VERSION_MINOR, \
                           ALUMINIUM_VERSION_PATCH)

/* ========================================================================
 * Result codes
 * ======================================================================== */

typedef int32_t AlResult;

#define AL_SUCCESS               0
#define AL_ERROR_NOT_READY       -1
#define AL_ERROR_TIMEOUT         -2
#define AL_ERROR_OUT_OF_MEMORY   -3
#define AL_ERROR_NOT_SUPPORTED   -4
#define AL_ERROR_INVALID_HANDLE  -5
#define AL_ERROR_INVALID_VALUE   -6
#define AL_ERROR_INIT_FAILED     -7
#define AL_ERROR_DEVICE_LOST     -8
#define AL_ERROR_MAP_FAILED      -9

/* ========================================================================
 * Boolean / flags
 * ======================================================================== */

typedef uint8_t AlBool;
#define AL_TRUE  1
#define AL_FALSE 0

typedef uint64_t AlFlags;
typedef uint64_t AlCommandBufferResetFlags;

/* ========================================================================
 * Opaque handle types
 * ======================================================================== */

typedef struct AlInstance   *AlInstance;
typedef struct AlPhysicalDevice *AlPhysicalDevice;
typedef struct AlDevice     *AlDevice;
typedef struct AlQueue      *AlQueue;
typedef struct AlCommandBuffer *AlCommandBuffer;
typedef struct AlBuffer     *AlBuffer;
typedef struct AlTexture    *AlTexture;
typedef struct AlRenderPipeline *AlRenderPipeline;
typedef struct AlComputePipeline *AlComputePipeline;
typedef struct AlSampler    *AlSampler;
typedef struct AlFence      *AlFence;
typedef struct AlSemaphore  *AlSemaphore;
typedef struct AlEvent      *AlEvent;
typedef struct AlSwapchain  *AlSwapchain;
typedef struct AlSurface    *AlSurface;
typedef struct AlDeviceMemory *AlDeviceMemory;
typedef struct AlCommandBufferPool *AlCommandBufferPool;
typedef struct AlPipelineLayout *AlPipelineLayout;
typedef struct AlRenderPass *AlRenderPass;
typedef struct AlFramebuffer *AlFramebuffer;
typedef struct AlDescriptorSet *AlDescriptorSet;
typedef struct AlDescriptorSetLayout *AlDescriptorSetLayout;
typedef struct AlDescriptorPool *AlDescriptorPool;
typedef struct AlShaderModule *AlShaderModule;
typedef struct AlDisplay *AlDisplay;
typedef struct AlDebugReportCallback *AlDebugReportCallback;

/* Handle of an entry point loaded via alGetInstanceProcAddr /
 * alGetDeviceProcAddr. */
typedef void (*AlProc)(void);

/* Device size type. */
typedef uint64_t AlDeviceSize;

/* ========================================================================
 * Forward declarations of structure types defined in aluminium_platform.h.
 * These keep aluminium.h self-contained: function prototypes can reference
 * pointers to these types before the full definitions are visible.
 * ======================================================================== */

typedef struct AlQueueCreateInfo                  AlQueueCreateInfo;
typedef struct AlCommandBufferCreateInfo          AlCommandBufferCreateInfo;
typedef struct AlCommandBufferBeginInfo           AlCommandBufferBeginInfo;
typedef struct AlCommandBufferInheritanceInfo     AlCommandBufferInheritanceInfo;
typedef struct AlRenderPassBeginInfo              AlRenderPassBeginInfo;
typedef struct AlBufferCreateInfo                 AlBufferCreateInfo;
typedef struct AlTextureCreateInfo                AlTextureCreateInfo;
typedef struct AlRenderPipelineCreateInfo         AlRenderPipelineCreateInfo;
typedef struct AlComputePipelineCreateInfo        AlComputePipelineCreateInfo;
typedef struct AlSamplerCreateInfo                AlSamplerCreateInfo;
typedef struct AlFenceCreateInfo                  AlFenceCreateInfo;
typedef struct AlSemaphoreCreateInfo              AlSemaphoreCreateInfo;
typedef struct AlEventCreateInfo                  AlEventCreateInfo;
typedef struct AlSwapchainCreateInfo              AlSwapchainCreateInfo;
typedef struct AlSurfaceCreateInfo                AlSurfaceCreateInfo;
typedef struct AlMemoryAllocateInfo               AlMemoryAllocateInfo;
typedef struct AlQueueSubmit                      AlQueueSubmit;
typedef struct AlBufferCopy                       AlBufferCopy;
typedef struct AlBufferTextureCopy                AlBufferTextureCopy;
typedef struct AlImageSubresourceLayers           AlImageSubresourceLayers;
typedef struct AlImageSubresourceRange            AlImageSubresourceRange;
typedef struct AlBlitRegion                       AlBlitRegion;
typedef struct AlMemoryBarrier                    AlMemoryBarrier;
typedef struct AlBufferMemoryBarrier              AlBufferMemoryBarrier;
typedef struct AlTextureMemoryBarrier             AlTextureMemoryBarrier;
typedef struct AlClearValue                       AlClearValue;
typedef struct AlPipelineShaderStageCreateInfo    AlPipelineShaderStageCreateInfo;
typedef struct AlPipelineVertexInputStateCreateInfo AlPipelineVertexInputStateCreateInfo;
typedef struct AlPipelineInputAssemblyStateCreateInfo AlPipelineInputAssemblyStateCreateInfo;
typedef struct AlPipelineTessellationStateCreateInfo AlPipelineTessellationStateCreateInfo;
typedef struct AlPipelineViewportStateCreateInfo  AlPipelineViewportStateCreateInfo;
typedef struct AlPipelineRasterizationStateCreateInfo AlPipelineRasterizationStateCreateInfo;
typedef struct AlPipelineMultisampleStateCreateInfo AlPipelineMultisampleStateCreateInfo;
typedef struct AlPipelineDepthStencilStateCreateInfo AlPipelineDepthStencilStateCreateInfo;
typedef struct AlPipelineColorBlendStateCreateInfo AlPipelineColorBlendStateCreateInfo;
typedef struct AlPipelineDynamicStateCreateInfo   AlPipelineDynamicStateCreateInfo;
typedef struct AlSpecializationInfo               AlSpecializationInfo;
typedef struct AlSpecializationMapEntry           AlSpecializationMapEntry;
typedef struct AlVertexInputBindingDescription    AlVertexInputBindingDescription;
typedef struct AlVertexInputAttributeDescription  AlVertexInputAttributeDescription;
typedef struct AlStencilOpState                   AlStencilOpState;
typedef struct AlPipelineColorBlendAttachmentState AlPipelineColorBlendAttachmentState;
typedef struct AlDebugReportCallbackCreateInfo    AlDebugReportCallbackCreateInfo;

/* ========================================================================
 * Enum types (full definitions)
 * ======================================================================== */

/* AlSubpassContents is needed by aluminium.h prototypes; define it here
 * so the header is self-contained. The full definition is also repeated
 * in aluminium_platform.h — the typedef there is intentionally identical
 * and harmless because include guards prevent double-definition. */
typedef enum AlSubpassContents {
    AL_SUBPASS_CONTENTS_INLINE        = 0,
    AL_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS = 1,
} AlSubpassContents;

/* AlImageLayout and AlFilter are defined fully here too, so aluminium.h
 * prototypes can reference them without including aluminium_platform.h.
 * aluminium_platform.h repeats them identically behind include guards. */
typedef enum AlImageLayout {
    AL_IMAGE_LAYOUT_UNDEFINED              = 0,
    AL_IMAGE_LAYOUT_GENERAL                = 1,
    AL_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL = 2,
    AL_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL = 3,
    AL_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL = 4,
    AL_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL = 5,
    AL_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL   = 6,
    AL_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL   = 7,
    AL_IMAGE_LAYOUT_PREINITIALIZED         = 8,
    AL_IMAGE_LAYOUT_PRESENT_SRC            = 9,
} AlImageLayout;

typedef enum AlFilter {
    AL_FILTER_NEAREST = 0,
    AL_FILTER_LINEAR  = 1,
} AlFilter;

typedef enum AlStructureType {
    AL_STRUCTURE_TYPE_APPLICATION_INFO            = 0,
    AL_STRUCTURE_TYPE_INSTANCE_CREATE_INFO        = 1,
    AL_STRUCTURE_TYPE_DEVICE_CREATE_INFO          = 2,
    AL_STRUCTURE_TYPE_QUEUE_CREATE_INFO           = 3,
    AL_STRUCTURE_TYPE_COMMAND_BUFFER_CREATE_INFO  = 4,
    AL_STRUCTURE_TYPE_BUFFER_CREATE_INFO          = 5,
    AL_STRUCTURE_TYPE_TEXTURE_CREATE_INFO         = 6,
    AL_STRUCTURE_TYPE_RENDER_PIPELINE_CREATE_INFO = 7,
    AL_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO = 8,
    AL_STRUCTURE_TYPE_SAMPLER_CREATE_INFO         = 9,
    AL_STRUCTURE_TYPE_FENCE_CREATE_INFO           = 10,
    AL_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO       = 11,
    AL_STRUCTURE_TYPE_EVENT_CREATE_INFO           = 12,
    AL_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO       = 13,
    AL_STRUCTURE_TYPE_SURFACE_CREATE_INFO         = 14,
    AL_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO        = 15,
    AL_STRUCTURE_TYPE_QUEUE_SUBMIT_INFO           = 16,
} AlStructureType;

typedef enum AlFormat {
    AL_FORMAT_UNKNOWN               = 0,
    AL_FORMAT_R8G8B8A8_UNORM        = 1,
    AL_FORMAT_B8G8R8A8_UNORM        = 2,
    AL_FORMAT_R8G8B8A8_SRGB         = 3,
    AL_FORMAT_B8G8R8A8_SRGB         = 4,
    AL_FORMAT_R32G32B32A32_SFLOAT   = 5,
    AL_FORMAT_D24_UNORM_S8_UINT     = 6,
    AL_FORMAT_D32_SFLOAT            = 7,
} AlFormat;

typedef enum AlPrimitiveTopology {
    AL_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST = 0,
    AL_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP = 1,
    AL_PRIMITIVE_TOPOLOGY_LINE_LIST     = 2,
    AL_PRIMITIVE_TOPOLOGY_POINT_LIST    = 3,
} AlPrimitiveTopology;

typedef enum AlPolygonMode {
    AL_POLYGON_MODE_FILL  = 0,
    AL_POLYGON_MODE_LINE  = 1,
    AL_POLYGON_MODE_POINT = 2,
} AlPolygonMode;

typedef enum AlCullMode {
    AL_CULL_MODE_NONE       = 0,
    AL_CULL_MODE_FRONT      = 1,
    AL_CULL_MODE_BACK       = 2,
    AL_CULL_MODE_FRONT_AND_BACK = 3,
} AlCullMode;

typedef enum AlFrontFace {
    AL_FRONT_FACE_CLOCKWISE     = 0,
    AL_FRONT_FACE_COUNTER_CLOCKWISE = 1,
} AlFrontFace;

typedef enum AlCompareOp {
    AL_COMPARE_OP_NEVER          = 0,
    AL_COMPARE_OP_LESS           = 1,
    AL_COMPARE_OP_EQUAL          = 2,
    AL_COMPARE_OP_LESS_OR_EQUAL  = 3,
    AL_COMPARE_OP_GREATER        = 4,
    AL_COMPARE_OP_NOT_EQUAL      = 5,
    AL_COMPARE_OP_GREATER_OR_EQUAL = 6,
    AL_COMPARE_OP_ALWAYS         = 7,
} AlCompareOp;

typedef enum AlStencilOp {
    AL_STENCIL_OP_KEEP                = 0,
    AL_STENCIL_OP_ZERO                = 1,
    AL_STENCIL_OP_REPLACE             = 2,
    AL_STENCIL_OP_INCREMENT_AND_CLAMP = 3,
    AL_STENCIL_OP_DECREMENT_AND_CLAMP = 4,
    AL_STENCIL_OP_INVERT              = 5,
    AL_STENCIL_OP_INCREMENT_AND_WRAP  = 6,
    AL_STENCIL_OP_DECREMENT_AND_WRAP  = 7,
} AlStencilOp;

typedef enum AlBlendFactor {
    AL_BLEND_FACTOR_ZERO                 = 0,
    AL_BLEND_FACTOR_ONE                  = 1,
    AL_BLEND_FACTOR_SRC_COLOR            = 2,
    AL_BLEND_FACTOR_ONE_MINUS_SRC_COLOR  = 3,
    AL_BLEND_FACTOR_DST_COLOR            = 4,
    AL_BLEND_FACTOR_ONE_MINUS_DST_COLOR  = 5,
    AL_BLEND_FACTOR_SRC_ALPHA            = 6,
    AL_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA  = 7,
    AL_BLEND_FACTOR_DST_ALPHA            = 8,
    AL_BLEND_FACTOR_ONE_MINUS_DST_ALPHA  = 9,
} AlBlendFactor;

typedef enum AlBlendOp {
    AL_BLEND_OP_ADD              = 0,
    AL_BLEND_OP_SUBTRACT         = 1,
    AL_BLEND_OP_REVERSE_SUBTRACT = 2,
    AL_BLEND_OP_MIN              = 3,
    AL_BLEND_OP_MAX              = 4,
} AlBlendOp;

typedef enum AlCommandBufferLevel {
    AL_COMMAND_BUFFER_LEVEL_PRIMARY   = 0,
    AL_COMMAND_BUFFER_LEVEL_SECONDARY = 1,
} AlCommandBufferLevel;

typedef enum AlQueueFlagBits {
    AL_QUEUE_GRAPHICS_BIT = 0x00000001,
    AL_QUEUE_COMPUTE_BIT  = 0x00000002,
    AL_QUEUE_TRANSFER_BIT = 0x00000004,
} AlQueueFlagBits;
typedef uint64_t AlQueueFlags;

typedef enum AlBufferUsageFlagBits {
    AL_BUFFER_USAGE_TRANSFER_SRC_BIT      = 0x00000001,
    AL_BUFFER_USAGE_TRANSFER_DST_BIT      = 0x00000002,
    AL_BUFFER_USAGE_VERTEX_BUFFER_BIT     = 0x00000004,
    AL_BUFFER_USAGE_INDEX_BUFFER_BIT      = 0x00000008,
    AL_BUFFER_USAGE_UNIFORM_BUFFER_BIT    = 0x00000010,
    AL_BUFFER_USAGE_STORAGE_BUFFER_BIT    = 0x00000020,
    AL_BUFFER_USAGE_INDIRECT_BUFFER_BIT   = 0x00000040,
} AlBufferUsageFlagBits;
typedef uint64_t AlBufferUsageFlags;

typedef enum AlTextureUsageFlagBits {
    AL_TEXTURE_USAGE_SAMPLED_BIT          = 0x00000001,
    AL_TEXTURE_USAGE_STORAGE_BIT          = 0x00000002,
    AL_TEXTURE_USAGE_COLOR_ATTACHMENT_BIT = 0x00000004,
    AL_TEXTURE_USAGE_DEPTH_STENCIL_BIT    = 0x00000008,
    AL_TEXTURE_USAGE_TRANSFER_SRC_BIT     = 0x00000010,
    AL_TEXTURE_USAGE_TRANSFER_DST_BIT     = 0x00000020,
} AlTextureUsageFlagBits;
typedef uint64_t AlTextureUsageFlags;

typedef enum AlMemoryPropertyFlagBits {
    AL_MEMORY_PROPERTY_DEVICE_LOCAL_BIT        = 0x00000001,
    AL_MEMORY_PROPERTY_HOST_VISIBLE_BIT        = 0x00000002,
    AL_MEMORY_PROPERTY_HOST_COHERENT_BIT       = 0x00000004,
    AL_MEMORY_PROPERTY_HOST_CACHED_BIT         = 0x00000008,
    AL_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT    = 0x00000010,
} AlMemoryPropertyFlagBits;
typedef uint64_t AlMemoryPropertyFlags;

typedef enum AlPipelineStageFlagBits {
    AL_PIPELINE_STAGE_TOP_OF_PIPE_BIT                 = 0x00000001,
    AL_PIPELINE_STAGE_DRAW_INDIRECT_BIT               = 0x00000002,
    AL_PIPELINE_STAGE_VERTEX_INPUT_BIT                = 0x00000004,
    AL_PIPELINE_STAGE_VERTEX_SHADER_BIT               = 0x00000008,
    AL_PIPELINE_STAGE_FRAGMENT_SHADER_BIT             = 0x00000010,
    AL_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT        = 0x00000020,
    AL_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT         = 0x00000040,
    AL_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT     = 0x00000080,
    AL_PIPELINE_STAGE_COMPUTE_SHADER_BIT              = 0x00000100,
    AL_PIPELINE_STAGE_TRANSFER_BIT                    = 0x00000200,
    AL_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT              = 0x00000400,
} AlPipelineStageFlagBits;
typedef uint64_t AlPipelineStageFlags;

typedef enum AlAccessFlagBits {
    AL_ACCESS_INDIRECT_COMMAND_READ_BIT      = 0x00000001,
    AL_ACCESS_INDEX_READ_BIT                 = 0x00000002,
    AL_ACCESS_VERTEX_ATTRIBUTE_READ_BIT      = 0x00000004,
    AL_ACCESS_UNIFORM_READ_BIT               = 0x00000008,
    AL_ACCESS_INPUT_ATTACHMENT_READ_BIT      = 0x00000010,
    AL_ACCESS_SHADER_READ_BIT                = 0x00000020,
    AL_ACCESS_SHADER_WRITE_BIT               = 0x00000040,
    AL_ACCESS_COLOR_ATTACHMENT_READ_BIT      = 0x00000080,
    AL_ACCESS_COLOR_ATTACHMENT_WRITE_BIT     = 0x00000100,
    AL_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT  = 0x00000200,
    AL_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT = 0x00000400,
    AL_ACCESS_TRANSFER_READ_BIT              = 0x00000800,
    AL_ACCESS_TRANSFER_WRITE_BIT             = 0x00001000,
    AL_ACCESS_HOST_READ_BIT                  = 0x00002000,
    AL_ACCESS_HOST_WRITE_BIT                 = 0x00004000,
    AL_ACCESS_MEMORY_READ_BIT                = 0x00008000,
    AL_ACCESS_MEMORY_WRITE_BIT               = 0x00010000,
} AlAccessFlagBits;
typedef uint64_t AlAccessFlags;

typedef enum AlDependencyFlagBits {
    AL_DEPENDENCY_BY_REGION_BIT   = 0x00000001,
    AL_DEPENDENCY_DEVICE_GROUP_BIT = 0x00000004,
} AlDependencyFlagBits;
typedef uint64_t AlDependencyFlags;

typedef enum AlCommandBufferUsageFlagBits {
    AL_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT         = 0x00000001,
    AL_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT    = 0x00000002,
    AL_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT        = 0x00000004,
} AlCommandBufferUsageFlagBits;
typedef uint64_t AlCommandBufferUsageFlags;

typedef enum AlQueryType {
    AL_QUERY_TYPE_OCCLUSION      = 0,
    AL_QUERY_TYPE_PIPELINE_STATISTICS = 1,
    AL_QUERY_TYPE_TIMESTAMP      = 2,
} AlQueryType;

typedef enum AlIndexType {
    AL_INDEX_TYPE_UINT16 = 0,
    AL_INDEX_TYPE_UINT32 = 1,
} AlIndexType;

typedef enum AlPipelineBindPoint {
    AL_PIPELINE_BIND_POINT_GRAPHICS = 0,
    AL_PIPELINE_BIND_POINT_COMPUTE  = 1,
} AlPipelineBindPoint;

typedef enum AlDebugSeverity {
    AL_DEBUG_SEVERITY_ERROR           = 0,
    AL_DEBUG_SEVERITY_WARNING         = 1,
    AL_DEBUG_SEVERITY_INFO            = 2,
    AL_DEBUG_SEVERITY_DEBUG           = 3,
} AlDebugSeverity;

typedef enum AlDebugType {
    AL_DEBUG_TYPE_GENERAL             = 0,
    AL_DEBUG_TYPE_VALIDATION          = 1,
    AL_DEBUG_TYPE_PERFORMANCE         = 2,
    AL_DEBUG_TYPE_DEPRECATED          = 3,
} AlDebugType;

/* Additional flag/enum types needed by platform.h structs but referenced
 * from aluminium.h. Defined here to keep the header self-contained. */
typedef uint64_t AlPipelineShaderStageFlags;

typedef enum AlVertexInputRate {
    AL_VERTEX_INPUT_RATE_VERTEX   = 0,
    AL_VERTEX_INPUT_RATE_INSTANCE = 1,
} AlVertexInputRate;

typedef uint32_t AlSampleMask;

typedef struct AlExtensionProperties {
    char extensionName[256];
    uint32_t specVersion;
} AlExtensionProperties;

/* Remaining flag/enum types needed by platform.h structs. */
typedef uint64_t AlColorComponentFlags;
typedef uint64_t AlQueryControlFlags;
typedef uint64_t AlPipelineStatisticsFlags;

typedef enum AlLogicOp {
    AL_LOGIC_OP_CLEAR            = 0,
    AL_LOGIC_OP_AND              = 1,
    AL_LOGIC_OP_AND_REVERSE      = 2,
    AL_LOGIC_OP_AND_INVERTED     = 3,
    AL_LOGIC_OP_NO_OP            = 4,
    AL_LOGIC_OP_XOR              = 5,
    AL_LOGIC_OP_OR               = 6,
    AL_LOGIC_OP_NOR              = 7,
    AL_LOGIC_OP_EQUIVALENT       = 8,
    AL_LOGIC_OP_INVERT           = 9,
    AL_LOGIC_OP_OR_REVERSE       = 10,
    AL_LOGIC_OP_OR_INVERTED      = 11,
    AL_LOGIC_OP_NAND             = 12,
    AL_LOGIC_OP_SET              = 13,
} AlLogicOp;

typedef enum AlDynamicState {
    AL_DYNAMIC_STATE_VIEWPORT            = 0,
    AL_DYNAMIC_STATE_SCISSOR             = 1,
    AL_DYNAMIC_STATE_LINE_WIDTH          = 2,
    AL_DYNAMIC_STATE_DEPTH_BIAS          = 3,
    AL_DYNAMIC_STATE_BLEND_CONSTANTS     = 4,
    AL_DYNAMIC_STATE_DEPTH_BOUNDS        = 5,
    AL_DYNAMIC_STATE_STENCIL_COMPARE_MASK = 6,
    AL_DYNAMIC_STATE_STENCIL_WRITE_MASK  = 7,
    AL_DYNAMIC_STATE_STENCIL_REFERENCE   = 8,
} AlDynamicState;

typedef enum AlBufferImageCopyFlags {
    AL_BUFFER_IMAGE_COPY_NONE = 0,
} AlBufferImageCopyFlags;

/* ========================================================================
 * Basic types
 * ======================================================================== */

/* ========================================================================
 * Basic types
 * ======================================================================== */

typedef struct AlExtent2D {
    uint32_t width;
    uint32_t height;
} AlExtent2D;

typedef struct AlExtent3D {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
} AlExtent3D;

typedef struct AlOffset2D {
    int32_t x;
    int32_t y;
} AlOffset2D;

typedef struct AlOffset3D {
    int32_t x;
    int32_t y;
    int32_t z;
} AlOffset3D;

typedef struct AlRect2D {
    AlOffset2D offset;
    AlExtent2D extent;
} AlRect2D;

typedef struct AlViewport {
    float x;
    float y;
    float width;
    float height;
    float minDepth;
    float maxDepth;
} AlViewport;

typedef union AlClearColorValue {
    float float32[4];
    int32_t int32[4];
    uint32_t uint32[4];
} AlClearColorValue;

typedef struct AlClearDepthStencilValue {
    float depth;
    uint32_t stencil;
} AlClearDepthStencilValue;

typedef struct AlClearValue {
    AlClearColorValue color;
    AlClearDepthStencilValue depthStencil;
} AlClearValue;

typedef struct AlApplicationInfo {
    AlStructureType sType;
    const void *pNext;
    const char *pApplicationName;
    uint32_t applicationVersion;
    const char *pEngineName;
    uint32_t engineVersion;
    uint32_t apiVersion;
} AlApplicationInfo;

typedef struct AlInstanceCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    const AlApplicationInfo *pApplicationInfo;
    uint32_t enabledExtensionCount;
    const char *const *ppEnabledExtensionNames;
} AlInstanceCreateInfo;

typedef struct AlPhysicalDeviceProperties {
    char deviceName[256];
    uint32_t vendorID;
    uint32_t deviceID;
    uint32_t apiVersion;
    uint32_t driverVersion;
    AlPipelineStageFlags pipelineStages;
    AlAccessFlags accessTypes;
    AlTextureUsageFlags textureUsage;
    AlBufferUsageFlags bufferUsage;
    AlQueueFlags queueFlags;
    uint32_t maxComputeWorkGroupSize[3];
    uint32_t maxComputeWorkGroupInvocations;
    uint32_t maxTextureDimension1D;
    uint32_t maxTextureDimension2D;
    uint32_t maxTextureDimension3D;
    uint32_t maxFramebufferWidth;
    uint32_t maxFramebufferHeight;
    uint64_t maxMemoryAllocationSize;
    uint64_t minMemoryMapAlignment;
} AlPhysicalDeviceProperties;

typedef struct AlQueueFamilyProperties {
    AlQueueFlags queueFlags;
    uint32_t queueCount;
    uint32_t timestampValidBits;
    AlExtent3D minImageTransferGranularity;
} AlQueueFamilyProperties;

typedef struct AlMemoryType {
    uint32_t propertyFlags;
    uint32_t heapIndex;
} AlMemoryType;

typedef struct AlMemoryHeap {
    uint64_t size;
    uint32_t propertyFlags;
} AlMemoryHeap;

typedef struct AlPhysicalDeviceMemoryProperties {
    uint32_t memoryTypeCount;
    AlMemoryType memoryTypes[16];
    uint32_t memoryHeapCount;
    AlMemoryHeap memoryHeaps[8];
} AlPhysicalDeviceMemoryProperties;

typedef struct AlDeviceCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    uint32_t queueCreateInfoCount;
    const AlQueueCreateInfo *pQueueCreateInfos;
    uint32_t enabledExtensionCount;
    const char *const *ppEnabledExtensionNames;
} AlDeviceCreateInfo;

typedef struct AlQueueCreateInfo {
    AlStructureType sType;
    const void *pNext;
    AlFlags flags;
    uint32_t queueFamilyIndex;
    uint32_t queueCount;
    const float *pQueuePriorities;
} AlQueueCreateInfo;

/* ========================================================================
 * Instance / device
 * ======================================================================== */

ALUMINIUM_API AlResult alCreateInstance(
    const AlInstanceCreateInfo *pCreateInfo,
    AlInstance *pInstance);

ALUMINIUM_API void alDestroyInstance(
    AlInstance instance,
    const void *pAllocator);

ALUMINIUM_API AlResult alEnumeratePhysicalDevices(
    AlInstance instance,
    uint32_t *pPhysicalDeviceCount,
    AlPhysicalDevice *pPhysicalDevices);

ALUMINIUM_API void alGetPhysicalDeviceProperties(
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceProperties *pProperties);

ALUMINIUM_API void alGetPhysicalDeviceQueueFamilyProperties(
    AlPhysicalDevice physicalDevice,
    uint32_t *pQueueFamilyPropertyCount,
    AlQueueFamilyProperties *pQueueFamilyProperties);

ALUMINIUM_API void alGetPhysicalDeviceMemoryProperties(
    AlPhysicalDevice physicalDevice,
    AlPhysicalDeviceMemoryProperties *pMemoryProperties);

ALUMINIUM_API AlResult alCreateDevice(
    AlPhysicalDevice physicalDevice,
    const AlDeviceCreateInfo *pCreateInfo,
    AlDevice *pDevice);

ALUMINIUM_API void alDestroyDevice(
    AlDevice device,
    const void *pAllocator);

/* ========================================================================
 * Queues
 * ======================================================================== */

ALUMINIUM_API void alGetDeviceQueue(
    AlDevice device,
    uint32_t queueFamilyIndex,
    uint32_t queueIndex,
    AlQueue *pQueue);

ALUMINIUM_API AlResult alSubmitQueue(
    AlQueue queue,
    uint32_t submitCount,
    const AlQueueSubmit *pSubmits,
    AlFence fence);

ALUMINIUM_API AlResult alQueueWaitIdle(AlQueue queue);
ALUMINIUM_API AlResult alDeviceWaitIdle(AlDevice device);

/* ========================================================================
 * Command buffers
 * ======================================================================== */

ALUMINIUM_API AlResult alCreateCommandBuffer(
    AlDevice device,
    const AlCommandBufferCreateInfo *pCreateInfo,
    AlCommandBuffer *pCommandBuffer);

ALUMINIUM_API void alDestroyCommandBuffer(
    AlDevice device,
    AlCommandBuffer commandBuffer,
    const void *pAllocator);

ALUMINIUM_API AlResult alBeginCommandBuffer(
    AlCommandBuffer commandBuffer,
    const AlCommandBufferBeginInfo *pBeginInfo);

ALUMINIUM_API AlResult alEndCommandBuffer(AlCommandBuffer commandBuffer);

ALUMINIUM_API AlResult alResetCommandBuffer(
    AlCommandBuffer commandBuffer,
    AlCommandBufferResetFlags flags);

/* ========================================================================
 * Command buffer recording commands
 * ======================================================================== */

ALUMINIUM_API void alCmdBeginRenderPass(
    AlCommandBuffer commandBuffer,
    const AlRenderPassBeginInfo *pRenderPassBegin,
    AlSubpassContents contents);

ALUMINIUM_API void alCmdEndRenderPass(AlCommandBuffer commandBuffer);

ALUMINIUM_API void alCmdNextSubpass(
    AlCommandBuffer commandBuffer,
    AlSubpassContents contents);

ALUMINIUM_API void alCmdBindRenderPipeline(
    AlCommandBuffer commandBuffer,
    AlRenderPipeline pipeline);

ALUMINIUM_API void alCmdBindComputePipeline(
    AlCommandBuffer commandBuffer,
    AlComputePipeline pipeline);

ALUMINIUM_API void alCmdBindVertexBuffers(
    AlCommandBuffer commandBuffer,
    uint32_t firstBinding,
    uint32_t bindingCount,
    const AlBuffer *pBuffers,
    const AlDeviceSize *pOffsets);

ALUMINIUM_API void alCmdBindIndexBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer buffer,
    AlDeviceSize offset,
    AlIndexType indexType);

ALUMINIUM_API void alCmdBindDescriptorSets(
    AlCommandBuffer commandBuffer,
    AlPipelineBindPoint pipelineBindPoint,
    AlPipelineLayout layout,
    uint32_t firstSet,
    uint32_t setCount,
    const AlDescriptorSet *pDescriptorSets,
    uint32_t dynamicOffsetCount,
    const uint32_t *pDynamicOffsets);

ALUMINIUM_API void alCmdDraw(
    AlCommandBuffer commandBuffer,
    uint32_t vertexCount,
    uint32_t instanceCount,
    uint32_t firstVertex,
    uint32_t firstInstance);

ALUMINIUM_API void alCmdDrawIndexed(
    AlCommandBuffer commandBuffer,
    uint32_t indexCount,
    uint32_t instanceCount,
    uint32_t firstIndex,
    int32_t vertexOffset,
    uint32_t firstInstance);

ALUMINIUM_API void alCmdDrawIndirect(
    AlCommandBuffer commandBuffer,
    AlBuffer buffer,
    AlDeviceSize offset,
    uint32_t drawCount,
    uint32_t stride);

ALUMINIUM_API void alCmdDispatch(
    AlCommandBuffer commandBuffer,
    uint32_t groupCountX,
    uint32_t groupCountY,
    uint32_t groupCountZ);

ALUMINIUM_API void alCmdDispatchIndirect(
    AlCommandBuffer commandBuffer,
    AlBuffer buffer,
    AlDeviceSize offset);

ALUMINIUM_API void alCmdSetViewport(
    AlCommandBuffer commandBuffer,
    uint32_t firstViewport,
    uint32_t viewportCount,
    const AlViewport *pViewports);

ALUMINIUM_API void alCmdSetScissor(
    AlCommandBuffer commandBuffer,
    uint32_t firstScissor,
    uint32_t scissorCount,
    const AlRect2D *pScissors);

ALUMINIUM_API void alCmdSetLineWidth(
    AlCommandBuffer commandBuffer,
    float lineWidth);

ALUMINIUM_API void alCmdSetDepthBias(
    AlCommandBuffer commandBuffer,
    float depthBiasConstantFactor,
    float depthBiasClamp,
    float depthBiasSlopeFactor);

ALUMINIUM_API void alCmdCopyBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer srcBuffer,
    AlBuffer dstBuffer,
    uint32_t regionCount,
    const AlBufferCopy *pRegions);

ALUMINIUM_API void alCmdCopyBufferToTexture(
    AlCommandBuffer commandBuffer,
    AlBuffer srcBuffer,
    AlTexture dstTexture,
    AlImageLayout dstImageLayout,
    uint32_t regionCount,
    const AlBufferTextureCopy *pRegions);

ALUMINIUM_API void alCmdCopyTextureToBuffer(
    AlCommandBuffer commandBuffer,
    AlTexture srcTexture,
    AlImageLayout srcImageLayout,
    AlBuffer dstBuffer,
    uint32_t regionCount,
    const AlBufferTextureCopy *pRegions);

ALUMINIUM_API void alCmdBlitTexture(
    AlCommandBuffer commandBuffer,
    AlTexture srcTexture,
    AlImageLayout srcImageLayout,
    AlTexture dstTexture,
    AlImageLayout dstImageLayout,
    uint32_t regionCount,
    const AlBlitRegion *pRegions,
    AlFilter filter);

ALUMINIUM_API void alCmdFillBuffer(
    AlCommandBuffer commandBuffer,
    AlBuffer dstBuffer,
    AlDeviceSize dstOffset,
    AlDeviceSize size,
    uint32_t data);

ALUMINIUM_API void alCmdClearColorTexture(
    AlCommandBuffer commandBuffer,
    AlTexture texture,
    AlImageLayout imageLayout,
    const AlClearColorValue *pColor,
    uint32_t rangeCount,
    const AlImageSubresourceRange *pRanges);

ALUMINIUM_API void alCmdClearDepthStencilTexture(
    AlCommandBuffer commandBuffer,
    AlTexture texture,
    AlImageLayout imageLayout,
    const AlClearDepthStencilValue *pDepthStencil,
    uint32_t rangeCount,
    const AlImageSubresourceRange *pRanges);

ALUMINIUM_API void alCmdPipelineBarrier(
    AlCommandBuffer commandBuffer,
    AlPipelineStageFlags srcStageMask,
    AlPipelineStageFlags dstStageMask,
    AlDependencyFlags dependencyFlags,
    uint32_t memoryBarrierCount,
    const AlMemoryBarrier *pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const AlBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t textureMemoryBarrierCount,
    const AlTextureMemoryBarrier *pTextureMemoryBarriers);

ALUMINIUM_API void alCmdWaitEvents(
    AlCommandBuffer commandBuffer,
    uint32_t eventCount,
    const AlEvent *pEvents,
    AlPipelineStageFlags srcStageMask,
    AlPipelineStageFlags dstStageMask,
    uint32_t memoryBarrierCount,
    const AlMemoryBarrier *pMemoryBarriers,
    uint32_t bufferMemoryBarrierCount,
    const AlBufferMemoryBarrier *pBufferMemoryBarriers,
    uint32_t textureMemoryBarrierCount,
    const AlTextureMemoryBarrier *pTextureMemoryBarriers);

ALUMINIUM_API void alCmdResetEvent(
    AlCommandBuffer commandBuffer,
    AlEvent event,
    AlPipelineStageFlags stageMask);

ALUMINIUM_API void alCmdSignalEvent(
    AlCommandBuffer commandBuffer,
    AlEvent event,
    AlPipelineStageFlags stageMask);

/* ========================================================================
 * Resources
 * ======================================================================== */

ALUMINIUM_API AlResult alCreateBuffer(
    AlDevice device,
    const AlBufferCreateInfo *pCreateInfo,
    AlBuffer *pBuffer);

ALUMINIUM_API void alDestroyBuffer(
    AlDevice device,
    AlBuffer buffer,
    const void *pAllocator);

ALUMINIUM_API AlResult alCreateTexture(
    AlDevice device,
    const AlTextureCreateInfo *pCreateInfo,
    AlTexture *pTexture);

ALUMINIUM_API void alDestroyTexture(
    AlDevice device,
    AlTexture texture,
    const void *pAllocator);

ALUMINIUM_API AlResult alCreateRenderPipeline(
    AlDevice device,
    const AlRenderPipelineCreateInfo *pCreateInfo,
    AlRenderPipeline *pPipeline);

ALUMINIUM_API void alDestroyRenderPipeline(
    AlDevice device,
    AlRenderPipeline pipeline,
    const void *pAllocator);

ALUMINIUM_API AlResult alCreateComputePipeline(
    AlDevice device,
    const AlComputePipelineCreateInfo *pCreateInfo,
    AlComputePipeline *pPipeline);

ALUMINIUM_API void alDestroyComputePipeline(
    AlDevice device,
    AlComputePipeline pipeline,
    const void *pAllocator);

ALUMINIUM_API AlResult alCreateSampler(
    AlDevice device,
    const AlSamplerCreateInfo *pCreateInfo,
    AlSampler *pSampler);

ALUMINIUM_API void alDestroySampler(
    AlDevice device,
    AlSampler sampler,
    const void *pAllocator);

/* ========================================================================
 * Memory management
 * ======================================================================== */

ALUMINIUM_API AlResult alAllocateMemory(
    AlDevice device,
    const AlMemoryAllocateInfo *pAllocateInfo,
    AlDeviceMemory *pMemory);

ALUMINIUM_API void alFreeMemory(
    AlDevice device,
    AlDeviceMemory memory,
    const void *pAllocator);

ALUMINIUM_API AlResult alMapMemory(
    AlDevice device,
    AlDeviceMemory memory,
    AlDeviceSize offset,
    AlDeviceSize size,
    AlFlags flags,
    void **ppData);

ALUMINIUM_API void alUnmapMemory(
    AlDevice device,
    AlDeviceMemory memory);

ALUMINIUM_API AlResult alBindBufferMemory(
    AlDevice device,
    AlBuffer buffer,
    AlDeviceMemory memory,
    AlDeviceSize memoryOffset);

ALUMINIUM_API AlResult alBindTextureMemory(
    AlDevice device,
    AlTexture texture,
    AlDeviceMemory memory,
    AlDeviceSize memoryOffset);

/* ========================================================================
 * Synchronization — explicit, application-owned
 * ======================================================================== */

ALUMINIUM_API AlResult alCreateFence(
    AlDevice device,
    const AlFenceCreateInfo *pCreateInfo,
    AlFence *pFence);

ALUMINIUM_API void alDestroyFence(
    AlDevice device,
    AlFence fence,
    const void *pAllocator);

ALUMINIUM_API AlResult alResetFences(
    AlDevice device,
    uint32_t fenceCount,
    const AlFence *pFences);

ALUMINIUM_API AlResult alGetFenceStatus(
    AlDevice device,
    AlFence fence);

ALUMINIUM_API AlResult alWaitForFences(
    AlDevice device,
    uint32_t fenceCount,
    const AlFence *pFences,
    AlBool waitAll,
    uint64_t timeoutNanoseconds);

ALUMINIUM_API AlResult alCreateSemaphore(
    AlDevice device,
    const AlSemaphoreCreateInfo *pCreateInfo,
    AlSemaphore *pSemaphore);

ALUMINIUM_API void alDestroySemaphore(
    AlDevice device,
    AlSemaphore semaphore,
    const void *pAllocator);

ALUMINIUM_API AlResult alSignalSemaphore(
    AlDevice device,
    AlSemaphore semaphore,
    uint64_t value);

ALUMINIUM_API AlResult alWaitSemaphores(
    AlDevice device,
    uint32_t semaphoreCount,
    const AlSemaphore *pSemaphores,
    const uint64_t *pValues,
    AlBool waitAll,
    uint64_t timeoutNanoseconds);

ALUMINIUM_API AlResult alCreateEvent(
    AlDevice device,
    const AlEventCreateInfo *pCreateInfo,
    AlEvent *pEvent);

ALUMINIUM_API void alDestroyEvent(
    AlDevice device,
    AlEvent event,
    const void *pAllocator);

ALUMINIUM_API AlResult alGetEventStatus(
    AlDevice device,
    AlEvent event);

ALUMINIUM_API AlResult alSetEvent(
    AlDevice device,
    AlEvent event);

ALUMINIUM_API AlResult alResetEvent(
    AlDevice device,
    AlEvent event);

ALUMINIUM_API AlResult alWaitEvents(
    AlDevice device,
    uint32_t eventCount,
    const AlEvent *pEvents,
    AlBool waitAll,
    uint64_t timeoutNanoseconds);

/* ========================================================================
 * Swapchain / presentation
 * ======================================================================== */

ALUMINIUM_API AlResult alCreateSwapchain(
    AlDevice device,
    const AlSwapchainCreateInfo *pCreateInfo,
    AlSwapchain *pSwapchain);

ALUMINIUM_API void alDestroySwapchain(
    AlDevice device,
    AlSwapchain swapchain,
    const void *pAllocator);

ALUMINIUM_API AlResult alAcquireNextImage(
    AlDevice device,
    AlSwapchain swapchain,
    uint64_t timeoutNanoseconds,
    AlSemaphore semaphore,
    AlFence fence,
    uint32_t *pImageIndex);

ALUMINIUM_API AlResult alQueuePresent(
    AlQueue queue,
    uint32_t swapchainCount,
    const AlSwapchain *pSwapchains,
    const uint32_t *pImageIndices,
    uint32_t waitSemaphoreCount,
    const AlSemaphore *pWaitSemaphores);

/* Extension names. Backends register their own; these are the well-known
 * core extension names. */
#define AL_EXT_AXIOME_DISPLAY_NAME    "AL_EXT_axiome_display"
#define AL_EXT_AXIOME_DISPLAY_SPEC_VERSION 1
#define AL_EXT_SOFTWARE_RASTERIZER_NAME "AL_EXT_software_rasterizer"
#define AL_EXT_SOFTWARE_RASTERIZER_SPEC_VERSION 1
#define AL_EXT_EXPLICIT_SYNC_NAME     "AL_EXT_explicit_sync"
#define AL_EXT_EXPLICIT_SYNC_SPEC_VERSION 1

/* ========================================================================
 * Extensions — extensible without version bumps
 * ======================================================================== */

ALUMINIUM_API AlResult alEnumerateInstanceExtensionProperties(
    const char *pLayerName,
    uint32_t *pExtensionCount,
    AlExtensionProperties *pExtensionProperties);

ALUMINIUM_API AlResult alEnumerateDeviceExtensionProperties(
    AlPhysicalDevice physicalDevice,
    const char *pLayerName,
    uint32_t *pExtensionCount,
    AlExtensionProperties *pExtensionProperties);

ALUMINIUM_API AlProc alGetInstanceProcAddr(
    AlInstance instance,
    const char *pName);

ALUMINIUM_API AlProc alGetDeviceProcAddr(
    AlDevice device,
    const char *pName);

/* ========================================================================
 * Debug / utility
 * ======================================================================== */

typedef void (*AlDebugCallback)(
    AlDebugSeverity severity,
    AlDebugType type,
    const char *pMessage,
    void *pUserData);

ALUMINIUM_API AlResult alCreateDebugReportCallback(
    AlInstance instance,
    const AlDebugReportCallbackCreateInfo *pCreateInfo,
    AlDebugReportCallback *pCallback);

ALUMINIUM_API void alDestroyDebugReportCallback(
    AlInstance instance,
    AlDebugReportCallback callback,
    const void *pAllocator);

ALUMINIUM_API const char *alResultToString(AlResult result);

#ifdef __cplusplus
}
#endif

#endif /* ALUMINIUM_H */
