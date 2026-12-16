// quads_exemple.slang - Receives six C++ positions and draws a solid square.

struct DrawPositions {
  float2 positions[6];
};

[[vk::push_constant]] ConstantBuffer<DrawPositions> draw_positions;

struct VSOutput {
  float4 position : SV_Position;
};

[shader("vertex")] VSOutput VertexMain(uint vertex_index : SV_VulkanVertexID) {
  VSOutput output;
  output.position = float4(draw_positions.positions[vertex_index], 0.0, 1.0);
  return output;
}

[shader("fragment")] float4 FragmentMain() : SV_Target {
  return float4(0.2, 0.7, 0.9, 1.0);
}
