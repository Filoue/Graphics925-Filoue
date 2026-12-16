export module samples.hello_quads;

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

class HelloQuads final : public romulan::Sample {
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

void HelloQuads::Begin() {
  vertex_shader_ =
      CreateShader("triangle.VertexMain.spv", vk::ShaderStageFlagBits::eVertex,
                   vk::ShaderStageFlagBits::eFragment);
  fragment_shader_ = CreateShader("triangle.FragmentMain.spv",
                                  vk::ShaderStageFlagBits::eFragment, {});
}

void HelloQuads::Draw(vk::CommandBuffer cmd) {
  if (*vertex_shader_ == nullptr || *fragment_shader_ == nullptr) {
    return;
  }

  const vk::Extent2D extent = romulan::GetSwapchain().extent;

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
      .positions = {glm::vec2{0.0f, -0.5f}, glm::vec2{0.5f, 0.5f},
                    glm::vec2{-0.5f, 0.5f}, 
                    glm::vec2{0.5f, 0.5f}, glm::vec2{-0.5f, 0.5f},
                    glm::vec2{0.0f, -0.5f}}
  };
  romulan::PushData(cmd, draw_positions);

  cmd.draw(/*vertexCount*/6,/*instanceCount*/ 1, /*firstVertex*/ 0, /*firstInstance*/ 0);
}

void HelloQuads::OnGui() {
  ImGui::Begin("Hello Quads");
  ImGui::ColorEdit3("Clear colour",
                    romulan::GetDefaultSwapchainPass().clear_color.data());
  ImGui::End();
}

}
