// cube.slang - Deux cubes en pur shader sans modifier CubeDrawData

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
  float3(1.0, 0.0, 0.0), float3(0.0, 1.0, 0.0), float3(0.0, 0.0, 1.0),
  float3(1.0, 1.0, 0.0), float3(1.0, 0.0, 1.0), float3(0.0, 1.0, 1.0)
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

[shader("vertex")] VSOutput VertexMain(uint vertex_index : SV_VertexID) {
  VSOutput output;

  // Si vertex_index >= 36 (ex: draw(72)), on passe sur le 2e cube décalé en X
  bool is_second_cube = vertex_index >= 36;
  uint local_idx = vertex_index % 36;

  float3 pos = kPositions[local_idx];
  float3 col = kColors[local_idx / 6];

  if (is_second_cube) {
    pos.x += 3.0;
    col = float3(1.0) - col;
  }

  output.position = mul(cube.model_view_projection, float4(pos, 1.0));
  output.color = col;
  output.uv = kFaceUvs[local_idx % 6];
  return output;
}

[shader("fragment")] float4 FragmentMain(VSOutput input) : SV_Target {
  if (IsHeapIndexSet(cube.image_index)) {
    return HeapTexture2D(cube.image_index)
        .Sample(HeapSampler(cube.sampler_index), input.uv);
  }
  return float4(input.color, 1.0);
}