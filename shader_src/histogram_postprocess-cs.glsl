#version 450
layout(local_size_x=1, local_size_y=1, local_size_z=1) in;

layout(r32ui, binding = 0) uniform uimage1D inputHistogram;
layout(r32f, binding = 1) uniform image1D outputHistogram;

void main(void)
{
    uint m = 0;
    for (int i = 0; i < imageSize(inputHistogram); ++i) {
        m = max(m, imageLoad(inputHistogram, i).r);
    }
    float mf = float(m);
    for (int i = 0; i < imageSize(inputHistogram); ++i) {
        imageStore(outputHistogram, i, vec4(float(imageLoad(inputHistogram, i).r) / mf, 0.0, 0.0, 0.0));
    }
}
