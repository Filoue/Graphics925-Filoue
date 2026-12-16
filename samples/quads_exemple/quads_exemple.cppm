// quads_exemple.cppm - Draws a square from two triangles.

export module samples.quads_exemple;

import std;

import imgui;
import vulkan;
import glm;

import core.file_system;
import core.logger;

import romulan.common;
import romulan.engine;
import romulan.pipeline;
import romulan.renderer;
import romulan.sample;
import romulan.window;

export namespace samples {

// Draws a square using positions sent from C++ to the vertex shader.
class QuadsExemple final : public romulan::Sample {
 public:
  void Begin() override;
  void Draw(vk::CommandBuffer cmd) override;
  void OnGui() override;

 private:
  vk::raii::ShaderEXT vertex_shader_{nullptr};
  vk::raii::ShaderEXT fragment_shader_{nullptr};
};

}

module :private;

namespace samples {

namespace {

struct DrawPositions {
  std::array<glm::vec2, 6> positions;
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

}

void QuadsExemple::Begin() {
  vertex_shader_ =
      CreateShader("quads_exemple.VertexMain.spv",
                   vk::ShaderStageFlagBits::eVertex,
                   vk::ShaderStageFlagBits::eFragment);
  fragment_shader_ =
      CreateShader("quads_exemple.FragmentMain.spv",
                   vk::ShaderStageFlagBits::eFragment, {});
}

void QuadsExemple::Draw(vk::CommandBuffer cmd) {
  if (*vertex_shader_ == nullptr || *fragment_shader_ == nullptr) {
    return;
  }

  const vk::Extent2D extent = romulan::GetSwapchain().extent;
  const float square_side =
      0.5f * static_cast<float>(std::min(extent.width, extent.height));
  const float half_width = square_side / static_cast<float>(extent.width);
  const float half_height = square_side / static_cast<float>(extent.height);
  romulan::BindGraphicsShaders(cmd, *vertex_shader_, *fragment_shader_);
  romulan::SetDefaultDynamicState(cmd, extent);
  cmd.setPrimitiveTopology(vk::PrimitiveTopology::eTriangleList);
  cmd.setCullMode(vk::CullModeFlagBits::eNone);
  cmd.setFrontFace(vk::FrontFace::eCounterClockwise);
  cmd.setDepthTestEnable(vk::False);
  cmd.setDepthWriteEnable(vk::False);

  const vk::Bool32 blend_enable = vk::False;
  cmd.setColorBlendEnableEXT(0, 1, &blend_enable);
  const vk::ColorComponentFlags write_mask =
      vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
      vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA;
  cmd.setColorWriteMaskEXT(0, 1, &write_mask);
  cmd.setVertexInputEXT(0, nullptr, 0, nullptr);

  const DrawPositions draw_positions{
      .positions = {glm::vec2{-half_width, -half_height},
                    glm::vec2{half_width, -half_height},
                    glm::vec2{half_width, half_height},
                    glm::vec2{-half_width, -half_height},
                    glm::vec2{half_width, half_height},
                    glm::vec2{-half_width, half_height}},
  };
  romulan::PushData(cmd, draw_positions);
  cmd.draw(6, 1, 0, 0);
}

void QuadsExemple::OnGui() {
  ImGui::Begin("Quads_Exemple");
  ImGui::ColorEdit3("Clear colour",
                    romulan::GetDefaultSwapchainPass().clear_color.data());
  ImGui::End();
}

}
