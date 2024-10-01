#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "GraphicsManager.h"
#include <iostream>
#include "spdlog/spdlog.h"
#include <webgpu/webgpu.h>
#include <glfw3webgpu.h>
#include "glm/glm.hpp"
#include <string>
#include "ResourceManager.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <algorithm>
#include <vector>

using namespace glm;
using namespace std;

const struct {
    // position
    float x, y;
    // texcoords
    float u, v;
} vertices[] = {
    // position       // texcoords
  { -1.0f,  -1.0f,    0.0f,  1.0f },
  {  1.0f,  -1.0f,    1.0f,  1.0f },
  { -1.0f,   1.0f,    0.0f,  0.0f },
  {  1.0f,   1.0f,    1.0f,  0.0f },
};

//struct VertexInput
//struct VertexOutput

struct InstanceData {
    vec3 translation;
    vec2 scale;
};

struct Uniforms {
    mat4 projection;
};


struct Sprite {
    const char* sprite_name;
    float posistion, scale, z;
};

struct SpriteData {
    int width, height;
    WGPUTexture texture;
};

namespace {
    Uniforms uniforms;
}

ResourceManager resourceManager;
GLFWwindow* window;
WGPUInstance instance;
WGPUSurface surface;
WGPUAdapter adapter;
WGPUDevice device;
WGPUQueue queue;
WGPUBuffer vertex_buffer;
WGPUBuffer uniform_buffer;
WGPUSampler sampler;
WGPUShaderModule shader_module;
WGPURenderPipeline pipeline;
WGPUTexture tex;
int windowHeight = 1080;
int windowWidth = 1920;
template< typename T > constexpr const T* to_ptr(const T& val) { return &val; }
template< typename T, std::size_t N > constexpr const T* to_ptr(const T(&& arr)[N]) { return arr; }

unordered_map< string, SpriteData > iMap = {};

GLFWwindow* GraphicsManager::getWindow() {
	return window;
}

void GraphicsManager::Startup() {
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	window = glfwCreateWindow(windowWidth, windowHeight, "game_window", false ? glfwGetPrimaryMonitor() : 0, 0);
	if (!window)
	{
		std::cerr << "Failed to create a window." << std::endl;
		glfwTerminate();
	}
	glfwSetWindowAspectRatio(window, 1000, 1000);


	instance = wgpuCreateInstance(to_ptr(WGPUInstanceDescriptor{}));
	if (instance == NULL) {
        glfwTerminate();
		return;
	}

    surface = glfwCreateWindowWGPUSurface(instance, window);

    adapter = nullptr;
    wgpuInstanceRequestAdapter(
        instance,
        to_ptr(WGPURequestAdapterOptions{ .compatibleSurface = surface }),
        [](WGPURequestAdapterStatus status, WGPUAdapter adapter, char const* message, void* adapter_ptr) {
            if (status != WGPURequestAdapterStatus_Success) {
                std::cerr << "Failed to get a WebGPU adapter: " << message << std::endl;
                glfwTerminate();
                return;
            }

            *static_cast<WGPUAdapter*>(adapter_ptr) = adapter;
        },
        &(adapter)
    );

    device = nullptr;
    wgpuAdapterRequestDevice(
        adapter,
        nullptr,
        [](WGPURequestDeviceStatus status, WGPUDevice device, char const* message, void* device_ptr) {
            if (status != WGPURequestDeviceStatus_Success) {
                std::cerr << "Failed to get a WebGPU device: " << message << std::endl;
                glfwTerminate();
                return;
            }

            *static_cast<WGPUDevice*>(device_ptr) = device;
        },
        &(device)
    );

    // An error callback to help with debugging
    wgpuDeviceSetUncapturedErrorCallback(
        device,
        [](WGPUErrorType type, char const* message, void*) {
            std::cerr << "WebGPU uncaptured error type " << int(type) << " with message: " << message << std::endl;
        },
        nullptr
    );

    queue = wgpuDeviceGetQueue(device);

    vertex_buffer = wgpuDeviceCreateBuffer(device, to_ptr(WGPUBufferDescriptor{
    .label = "Vertex Buffer",
    .usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Vertex,
    .size = sizeof(vertices)
        }));
    wgpuQueueWriteBuffer(queue, vertex_buffer, 0, vertices, sizeof(vertices));

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    wgpuSurfaceConfigure(surface, to_ptr(WGPUSurfaceConfiguration{
        .device = device,
        .format = wgpuSurfaceGetPreferredFormat(surface, adapter),
        .usage = WGPUTextureUsage_RenderAttachment,
        .width = (uint32_t)width,
        .height = (uint32_t)height
        }));

    uniform_buffer = wgpuDeviceCreateBuffer(device, to_ptr(WGPUBufferDescriptor{
    .label = "Uniform Buffer",
    .usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Uniform,
    .size = sizeof(Uniforms)
        }));

    sampler = wgpuDeviceCreateSampler(device, to_ptr(WGPUSamplerDescriptor{
    .addressModeU = WGPUAddressMode_ClampToEdge,
    .addressModeV = WGPUAddressMode_ClampToEdge,
    .magFilter = WGPUFilterMode_Linear,
    .minFilter = WGPUFilterMode_Linear,
    .maxAnisotropy = 1
        }));



    // ????
    const char* source = R"(
    struct Uniforms {
        projection: mat4x4f,
    };
    
    @group(0) @binding(0) var<uniform> uniforms: Uniforms;
    @group(0) @binding(1) var texSampler: sampler;
    @group(0) @binding(2) var texData: texture_2d<f32>;
    
    struct VertexInput {
        @location(0) position: vec2f,
        @location(1) texcoords: vec2f,
        @location(2) translation: vec3f,
        @location(3) scale: vec2f,
    };
    
    struct VertexOutput {
        @builtin(position) position: vec4f,
        @location(0) texcoords: vec2f,
    };
    
    @vertex
    fn vertex_shader_main( in: VertexInput ) -> VertexOutput {
        var out: VertexOutput;
        out.position = uniforms.projection * vec4f( vec3f( in.scale * in.position, 0.0 ) + in.translation, 1.0 );
        out.texcoords = in.texcoords;
        return out;
    }
    
    @fragment
    fn fragment_shader_main( in: VertexOutput ) -> @location(0) vec4f {
        let color = textureSample( texData, texSampler, in.texcoords ).rgba;
        return color;
    })";

    WGPUShaderModuleWGSLDescriptor code_desc = {};
    code_desc.chain.sType = WGPUSType_ShaderModuleWGSLDescriptor;
    code_desc.code = source; // The shader source as a `char*`
    WGPUShaderModuleDescriptor shader_desc = {};
    shader_desc.nextInChain = &code_desc.chain;
    shader_module = wgpuDeviceCreateShaderModule(device, &shader_desc);

    pipeline = wgpuDeviceCreateRenderPipeline(device, to_ptr(WGPURenderPipelineDescriptor{

        // Describe the vertex shader inputs
        .vertex = {
            .module = shader_module,
            .entryPoint = "vertex_shader_main",
            // Vertex attributes.
            .bufferCount = 2,
            .buffers = to_ptr<WGPUVertexBufferLayout>({
            // We have one buffer with our per-vertex position and UV data. This data never changes.
            // Note how the type, byte offset, and stride (bytes between elements) exactly matches our `vertex_buffer`.
            {
                .arrayStride = 4 * sizeof(float),
                .attributeCount = 2,
                .attributes = to_ptr<WGPUVertexAttribute>({
                    // Position x,y are first.
                    {
                        .format = WGPUVertexFormat_Float32x2,
                        .offset = 0,
                        .shaderLocation = 0
                    },
                    // Texture coordinates u,v are second.
                    {
                        .format = WGPUVertexFormat_Float32x2,
                        .offset = 2 * sizeof(float),
                        .shaderLocation = 1
                    }
                    })
            },
                // We will use a second buffer with our per-sprite translation and scale. This data will be set in our draw function.
                {
                    .arrayStride = sizeof(InstanceData),
                    // This data is per-instance. All four vertices will get the same value. Each instance of drawing the vertices will get a different value.
                    // The type, byte offset, and stride (bytes between elements) exactly match the array of `InstanceData` structs we will upload in our draw function.
                    .stepMode = WGPUVertexStepMode_Instance,
                    .attributeCount = 2,
                    .attributes = to_ptr<WGPUVertexAttribute>({
                    // Translation as a 3D vector.
                    {
                        .format = WGPUVertexFormat_Float32x3,
                        .offset = offsetof(InstanceData, translation),
                        .shaderLocation = 2
                    },
                        // Scale as a 2D vector for non-uniform scaling.
                        {
                            .format = WGPUVertexFormat_Float32x2,
                            .offset = offsetof(InstanceData, scale),
                            .shaderLocation = 3
                        }
                        })
                }
                })
            },

        // Interpret our 4 vertices as a triangle strip
        .primitive = WGPUPrimitiveState{
            .topology = WGPUPrimitiveTopology_TriangleStrip,
            },

            // No multi-sampling (1 sample per pixel, all bits on).
            .multisample = WGPUMultisampleState{
                .count = 1,
                .mask = ~0u
                },

        // Describe the fragment shader and its output
        .fragment = to_ptr(WGPUFragmentState{
            .module = shader_module,
            .entryPoint = "fragment_shader_main",

            // Our fragment shader outputs a single color value per pixel.
            .targetCount = 1,
            .targets = to_ptr<WGPUColorTargetState>({
                {
                    .format = wgpuSurfaceGetPreferredFormat(surface, adapter),
                    // The images we want to draw may have transparency, so let's turn on alpha blending with over compositing (ɑ⋅foreground + (1-ɑ)⋅background).
                    // This will blend with whatever has already been drawn.
                    .blend = to_ptr(WGPUBlendState{
                    // Over blending for color
                    .color = {
                        .operation = WGPUBlendOperation_Add,
                        .srcFactor = WGPUBlendFactor_SrcAlpha,
                        .dstFactor = WGPUBlendFactor_OneMinusSrcAlpha
                        },
                        // Leave destination alpha alone
                        .alpha = {
                            .operation = WGPUBlendOperation_Add,
                            .srcFactor = WGPUBlendFactor_Zero,
                            .dstFactor = WGPUBlendFactor_One
                            }
                        }),
                    .writeMask = WGPUColorWriteMask_All
                }})
            })
        }));
}

void GraphicsManager::Shutdown() {
    wgpuTextureRelease(tex);
    wgpuRenderPipelineRelease(pipeline);
    wgpuShaderModuleRelease(shader_module);
    wgpuSamplerRelease(sampler);
    wgpuBufferRelease(uniform_buffer);
    wgpuBufferRelease(vertex_buffer);
    wgpuQueueRelease(queue);
    wgpuDeviceRelease(device);
    wgpuAdapterRelease(adapter);
    wgpuSurfaceRelease(surface);
    wgpuInstanceRelease(instance);
	glfwTerminate();
}

void GraphicsManager::Draw(const vector< Sprite >& sprites) {
    WGPUBuffer instance_buffer = wgpuDeviceCreateBuffer(device, to_ptr<WGPUBufferDescriptor>({
    .label = "Instance Buffer",
    .usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Vertex,
    .size = sizeof(InstanceData) * sprites.size()
        }));
    
    WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(device, nullptr);
    
    WGPUSurfaceTexture surface_texture{};
    wgpuSurfaceGetCurrentTexture(surface, &surface_texture);
    WGPUTextureView current_texture_view = wgpuTextureCreateView(surface_texture.texture, nullptr);

    WGPURenderPassEncoder render_pass = wgpuCommandEncoderBeginRenderPass(encoder, to_ptr<WGPURenderPassDescriptor>({
    .colorAttachmentCount = 1,
    .colorAttachments = to_ptr<WGPURenderPassColorAttachment>({{
        .view = current_texture_view,
        .loadOp = WGPULoadOp_Clear,
        .storeOp = WGPUStoreOp_Store,
        // Choose the background color.
        .clearValue = WGPUColor{ 0, 204, 204, 1.0 }
        }})
        }));

    wgpuRenderPassEncoderSetPipeline(render_pass, pipeline);

    wgpuRenderPassEncoderSetVertexBuffer(render_pass, 0 /* slot */, vertex_buffer, 0, 4 * 4 * sizeof(float));

    wgpuRenderPassEncoderSetVertexBuffer(render_pass, 1 /* slot */, instance_buffer, 0, sizeof(InstanceData) * sprites.size());

    // Start with an identity matrix.
    uniforms.projection = mat4{ 1 };
    // Scale x and y by 1/100.
    uniforms.projection[0][0] = uniforms.projection[1][1] = 1. / 100.;
    // Scale the long edge by an additional 1/(long/short) = short/long.
    if (windowWidth < windowHeight) {
        uniforms.projection[1][1] *= windowWidth;
        uniforms.projection[1][1] /= windowHeight;
    }
    else {
        uniforms.projection[0][0] *= windowHeight;
        uniforms.projection[0][0] /= windowWidth;
    }
    wgpuQueueWriteBuffer(queue, uniform_buffer, 0, &uniforms, sizeof(Uniforms));

    auto sprites_copy = sprites;
    std::sort(sprites_copy.begin(), sprites_copy.end(), [](const Sprite& lhs, const Sprite& rhs) { return lhs.z > rhs.z; });

    int i = 0;
    for (Sprite sprite : sprites_copy) {
        float iheight = iMap[sprite.sprite_name].height;
        float iwidth = iMap[sprite.sprite_name].width;
        InstanceData idata = {};
        if (iwidth < iheight) {
            idata.scale = vec2( double(iwidth) / iheight, 1.0);
        }
        else {
            idata.scale = vec2(1.0, double(iheight) / iwidth);
        }

        idata.scale *= sprite.scale;
        idata.translation = vec3(0, 0, 0);

        wgpuQueueWriteBuffer(queue, instance_buffer, i * sizeof(InstanceData), &idata, sizeof(InstanceData));

        auto layout = wgpuRenderPipelineGetBindGroupLayout(pipeline, 0);
        WGPUBindGroup bind_group = wgpuDeviceCreateBindGroup(device, to_ptr(WGPUBindGroupDescriptor{
            .layout = layout,
            .entryCount = 3,
            // The entries `.binding` matches what we wrote in the shader.
            .entries = to_ptr<WGPUBindGroupEntry>({
                {
                    .binding = 0,
                    .buffer = uniform_buffer,
                    .size = sizeof(Uniforms)
                },
                {
                    .binding = 1,
                    .sampler = sampler,
                },
                {
                    .binding = 2,
                    .textureView = wgpuTextureCreateView(tex, nullptr)
                }
                })
            }));
        wgpuBindGroupLayoutRelease(layout);

        wgpuRenderPassEncoderSetBindGroup(render_pass, 0, bind_group, 0, nullptr);

        wgpuRenderPassEncoderDraw(render_pass, 4, 1, 0, i);

        wgpuRenderPassEncoderEnd(render_pass);

        WGPUCommandBuffer command = wgpuCommandEncoderFinish(encoder, nullptr);
        wgpuQueueSubmit(queue, 1, &command);

        wgpuSurfacePresent(surface);

        wgpuCommandBufferRelease(command);
        wgpuBindGroupRelease(bind_group);
        i++;
    }

    wgpuRenderPassEncoderRelease(render_pass);
    wgpuTextureViewRelease(current_texture_view);
    wgpuCommandEncoderRelease(encoder);
    wgpuBufferRelease(instance_buffer);
}

void GraphicsManager::drawName(const char* name) {
    Sprite newSprite = { .sprite_name = name,
                        .posistion = 0,
                        .scale = 100,
                        .z = 1 };
    const vector<Sprite>& sprites = { newSprite };
    this->Draw(sprites);
}

bool GraphicsManager::quit() {
	if (glfwWindowShouldClose(window)) { return true; }
	return false;
}

bool GraphicsManager::LoadTexture(const char* name, const char* path) {
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 4);

    tex = wgpuDeviceCreateTexture(device, to_ptr(WGPUTextureDescriptor{
    .label = path,
    .usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst,
    .dimension = WGPUTextureDimension_2D,
    .size = { (uint32_t)width, (uint32_t)height, 1 },
    .format = WGPUTextureFormat_RGBA8UnormSrgb,
    .mipLevelCount = 1,
    .sampleCount = 1
        }));

    wgpuQueueWriteTexture(
        queue,
        to_ptr<WGPUImageCopyTexture>({ .texture = tex }),
        data,
        width * height * 4,
        to_ptr<WGPUTextureDataLayout>({ .bytesPerRow = (uint32_t)(width * 4), .rowsPerImage = (uint32_t)height }),
        to_ptr(WGPUExtent3D{ (uint32_t)width, (uint32_t)height, 1 })
    );

    SpriteData sData = { .width = width, .height = height, .texture = tex };
    if (iMap.contains(name)) {
        iMap.erase(name);
    }
    iMap[name] = sData;

    stbi_image_free(data);
    return true;
}