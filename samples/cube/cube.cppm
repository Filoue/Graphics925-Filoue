// cube.cppm - Draws a rotating 3D cube with shader objects and vertex pulling.

export module samples.cube;

import std;

import imgui;
import vulkan;
import glm;

import core.file_system;
import core.logger;

import romulan.common;
import romulan.descriptor_heap;
import romulan.engine;
import romulan.pipeline;
import romulan.renderer;
import romulan.sample;
import romulan.texture;
import romulan.window;

export namespace samples {

// Draws a colored cube and rotates it around two axes.
class Cube final : public romulan::Sample {
 public:
  void Begin() override;
  void Update(float dt) override;
  void Draw(vk::CommandBuffer cmd) override;
  void OnGui() override;

 private:
  vk::raii::ShaderEXT vertex_shader_{nullptr};
  vk::raii::ShaderEXT fragment_shader_{nullptr};
  romulan::Texture texture_;
  std::uint32_t image_index_ = romulan::kUnsetHeapIndex;
  std::uint32_t sampler_index_ = romulan::kUnsetHeapIndex;
  float angle_radians_ = 0.0f;
};

}  // namespace samples

module :private;

namespace samples {

namespace {

constexpr std::string_view kCubeTexturePath = "./assets/cube_texture.png";

struct CubeDrawData {
  glm::mat4 model_view_projection;
  std::uint32_t image_index;
  std::uint32_t sampler_index;
};

vk::raii::ShaderEXT CreateShader(std::string_view spv_file,
                                 vk::ShaderStageFlagBits stage,
                                 vk::ShaderStageFlags next_stage) {
  const std::string path = romulan::ShaderPath(spv_file);
  const core::BufferFile code = core::LoadFile(path);
  if (code.data() == nullptr) {
    core::LogError(std::format("Cannot read shader {}", path));
    return vk::raii::ShaderEXT{nullptr};
  }

  const vk::ShaderCreateInfoEXT create_info{
      .flags = vk::ShaderCreateFlagBitsEXT::eDescriptorHeap,
      .stage = stage,
      .nextStage = next_stage,
      .codeType = vk::ShaderCodeTypeEXT::eSpirv,
      .codeSize = code.length(),
      .pCode = code.data(),
      .pName = "main",
  };
  auto result = romulan::GetDriver().device.createShadersEXT(create_info);
  if (romulan::CheckError(result.result)) {
    core::LogError(std::format("Cannot create the shader object for {}", path));
    return vk::raii::ShaderEXT{nullptr};
  }
  return std::move(result.value.front());
}

}  // namespace

void Cube::Begin() {
  vertex_shader_ =
      CreateShader("cube.VertexMain.spv", vk::ShaderStageFlagBits::eVertex,
                   vk::ShaderStageFlagBits::eFragment);
  fragment_shader_ = CreateShader("cube.FragmentMain.spv",
                                  vk::ShaderStageFlagBits::eFragment, {});

  if (!core::FileExists(kCubeTexturePath)) {
    core::LogWarning(
        "Cube texture not found; place an image at "
        "assets/cube_texture.png to texture all six faces.");
    return;
  }

  texture_ = romulan::LoadTexture(romulan::GetVmaAllocator(), kCubeTexturePath);
  if (!texture_.image) {
    return;
  }

  const romulan::SampledTextureHandles handles =
      romulan::RegisterSampledTexture2D(romulan::GetDescriptorHeap(), texture_);
  image_index_ = handles.image_index;
  sampler_index_ = handles.sampler_index;
}

void Cube::Update(float dt) { angle_radians_ += dt * glm::radians(35.0f); }

void Cube::Draw(vk::CommandBuffer cmd) {
  if (*vertex_shader_ == nullptr || *fragment_shader_ == nullptr) {
    return;
  }

  romulan::GetDescriptorHeap().BindHeaps(cmd);

  const vk::Extent2D extent = romulan::GetSwapchain().extent;
  romulan::BindGraphicsShaders(cmd, *vertex_shader_, *fragment_shader_);
  romulan::SetDefaultDynamicState(cmd, extent);
  cmd.setPrimitiveTopology(vk::PrimitiveTopology::eTriangleList);
  cmd.setCullMode(vk::CullModeFlagBits::eNone);
  cmd.setFrontFace(vk::FrontFace::eCounterClockwise);
  cmd.setDepthTestEnable(vk::True);
  cmd.setDepthWriteEnable(vk::True);
  cmd.setDepthCompareOp(vk::CompareOp::eLess);

  const vk::Bool32 blend_enable = vk::False;
  cmd.setColorBlendEnableEXT(/*firstAttachment=*/0, /*attachmentCount=*/1,
                             &blend_enable);
  const vk::ColorComponentFlags write_mask =
      vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
      vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA;
  cmd.setColorWriteMaskEXT(/*firstAttachment=*/0, /*attachmentCount=*/1,
                           &write_mask);
  cmd.setVertexInputEXT(/*vertexBindingDescriptionCount=*/0, nullptr,
                        /*vertexAttributeDescriptionCount=*/0, nullptr);

  const float aspect =
      static_cast<float>(extent.width) / static_cast<float>(extent.height);
  glm::mat4 projection =
      glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
  projection[1][1] *= -1.0f;
  const glm::mat4 view =
      glm::lookAt(glm::vec3(0.0f, 1.5f, 4.0f), glm::vec3(0.0f),
                  glm::vec3(0.0f, 1.0f, 0.0f));
  glm::mat4 model =
      glm::rotate(glm::mat4(1.0f), angle_radians_, glm::vec3(0.0f, 1.0f, 0.0f));
  model = glm::rotate(model, glm::radians(25.0f), glm::vec3(1.0f, 0.0f, 0.0f));

  const CubeDrawData draw_data{
      .model_view_projection = projection * view * model,
      .image_index = image_index_,
      .sampler_index = sampler_index_,
  };
  romulan::PushData(cmd, draw_data);
  cmd.draw(/*vertexCount=*/36, /*instanceCount=*/1, /*firstVertex=*/0,
           /*firstInstance=*/0);
}

void Cube::OnGui() {
  ImGui::Begin("Rotating Cube");
  ImGui::ColorEdit3("Clear colour",
                    romulan::GetDefaultSwapchainPass().clear_color.data());
  ImGui::Text("Texture: assets/cube_texture.png (all six faces).");
  ImGui::End();
}

}  // namespace samples
