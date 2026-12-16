// main.cc - the list of samples. Add one line per sample here, then run:
// the browser shows them all.

import std;
import romulan.sample;
import samples.hello_triangle;
import samples.hello_push_data;
import samples.hello_triangle_buffer;
import samples.hello_quads;
import samples.quads_exemple;
import samples.cube;

int main(int argc, char** argv) {
  romulan::SampleRegistry registry;

  // .id must be the sample's folder name under samples/: the folder's shaders
  // are compiled to data/shaders/<id>/, where romulan::ShaderPath() looks.
  registry.Add<samples::HelloTriangle>({
      .id = "hello_triangle",
      .title = "Hello Triangle",
      .description = "Shader objects in the swapchain pass, no vertex buffer.",
      .course = "Course 1 - The render loop",
  });

  registry.Add<samples::HelloPushData>({
      .id = "hello_push_data",
      .title = "Hello Push Data",
      .description = "Using push constants to update shader values.",
      .course = "Course 1 - The render loop",
  });

  registry.Add<samples::HelloTriangleBuffer>({
      .id = "hello_triangle_buffer",
      .title = "Hello Triangle Buffer",
      .description = "Using a vertex buffer to draw a triangle.",
      .course = "Course 1 - The render loop",
  });

  registry.Add<samples::HelloQuads>({
      .id = "hello_quads",
      .title = "Hello Quads",
      .description = "Drawing multiple triangles using shader objects.",
      .course = "Course 1 - The render loop",
  });

  registry.Add<samples::QuadsExemple>({
      .id = "quads_exemple",
      .title = "Quads_Exemple",
      .description = "A square made of two triangles with positions in C++.",
      .course = "Course 1 - The render loop",
  });

  registry.Add<samples::Cube>({
      .id = "cube",
      .title = "Rotating Cube",
      .description = "A 3D cube rendered with a model-view-projection matrix.",
      .course = "Course 2 - 3D transformations",
  });

  return romulan::RunSamples(argc, argv, registry, "Graphics925");
}
