// cube.slang - Vertex pulling for 36 vertices, with one color per cube face.

import romulan.heap;

struct CubeDrawData {
  float4x4 model_view_projection;
  uint image_index;
  uint sampler_index;
};

[[vk::push_constant]] ConstantBuffer<CubeDrawData> cube;

static const float3 kPositions[36] = {
  float3(-1, -1,  1), float3( 1, -1,  1), float3( 1,  1,  1),
  float3(-1, -1,  1), float3( 1,  1,  1), float3(-1,  1,  1),
  float3( 1, -1, -1), float3(-1, -1, -1), float3(-1,  1, -1),
  float3( 1, -1, -1), float3(-1,  1, -1), float3( 1,  1, -1),
  float3(-1, -1, -1), float3(-1, -1,  1), float3(-1,  1,  1),
  float3(-1, -1, -1), float3(-1,  1,  1), float3(-1,  1, -1),
  float3( 1, -1,  1), float3( 1, -1, -1), float3( 1,  1, -1),
  float3( 1, -1,  1), float3( 1,  1, -1), float3( 1,  1,  1),
  float3(-1,  1,  1), float3( 1,  1,  1), float3( 1,  1, -1),
  float3(-1,  1,  1), float3( 1,  1, -1), float3(-1,  1, -1),
  float3(-1, -1, -1), float3( 1, -1, -1), float3( 1, -1,  1),
  float3(-1, -1, -1), float3( 1, -1,  1), float3(-1, -1,  1)
};

static const float3 kColors[6] = {
  float3(0.9, 0.2, 0.2),
  float3(0.2, 0.9, 0.2),
  float3(0.2, 0.4, 0.9),
  float3(0.9, 0.7, 0.2),
  float3(0.8, 0.2, 0.8),
  float3(0.2, 0.8, 0.8)
};

static const float2 kFaceUvs[6] = {
  float2(0.0, 0.0), float2(1.0, 0.0), float2(1.0, 1.0),
  float2(0.0, 0.0), float2(1.0, 1.0), float2(0.0, 1.0)
};

struct VSOutput {
  float4 position : SV_Position;
  float3 color : COLOR;
  float2 uv : TEXCOORD0;
};

[shader("vertex")] VSOutput VertexMain(uint vertex_index : SV_VulkanVertexID) {
  VSOutput output;
  output.position =
      mul(cube.model_view_projection, float4(kPositions[vertex_index], 1.0));
  output.color = kColors[vertex_index / 6];
  output.uv = kFaceUvs[vertex_index % 6];
  return output;
}

[shader("fragment")] float4 FragmentMain(VSOutput input) : SV_Target {
  if (IsHeapIndexSet(cube.image_index)) {
    return HeapTexture2D(cube.image_index)
        .Sample(HeapSampler(cube.sampler_index), input.uv);
  }
  return float4(input.color, 1.0);
}
