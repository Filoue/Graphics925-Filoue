### What happened

When I launch the application, RomulanLib displays a “cannot run on this
computer” dialog. The NVIDIA adapter reports Vulkan 1.4, but the dialog says
the required `hostImageCopy` feature is missing.

### Device and driver reported by the dialog

- NVIDIA RTX Spark N1X (Blackwell RTX GPU)
- Vulkan 1.4.357
- NVIDIA driver 621.40
- Missing feature: `hostImageCopy`

The dialog also lists Microsoft Direct3D12/Dozen Mesa 26.3.0-devel adapters.
They report Vulkan 1.2.359 and are missing Vulkan 1.4 and several required
extensions, including `VK_EXT_shader_object` and `VK_EXT_descriptor_heap`.

### Steps to reproduce

1. Build and launch the application on a system with an NVIDIA RTX Spark N1X.
2. Observe the device-compatibility dialog.

### Expected behavior

Please clarify whether `hostImageCopy` is an intentional requirement for
RomulanLib. If it is required, is there a supported driver or configuration
that enables it on this GPU?

### Actual behavior

The application refuses to run, even though the NVIDIA driver reports Vulkan
1.4.357.

I’ve attached a screenshot of the dialog.