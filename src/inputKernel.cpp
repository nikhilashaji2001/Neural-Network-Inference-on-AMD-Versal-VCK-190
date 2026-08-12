#include "./inputKernel.h"
#include <cstdio>

 inputKernel::inputKernel()
{}

void inputKernel::inputKernelRun(
    adf::input_buffer<float, adf::extents<8>> & input,
    adf::output_buffer<float, adf::extents<8>> & output1,
    adf::output_buffer<float, adf::extents<8>> & output2,
    adf::output_buffer<float, adf::extents<8>> & output3,
    adf::output_buffer<float, adf::extents<8>> & output4,
    adf::output_buffer<float, adf::extents<8>> & output5,
    adf::output_buffer<float, adf::extents<8>> & output6,
    adf::output_buffer<float, adf::extents<8>> & output7,
    adf::output_buffer<float, adf::extents<8>> & output8
)
{

    // 1) Read 8-float input
    float x[8];
    auto in = aie::begin(input);
    for (int i = 0; i < 8; ++i)
        x[i] = *in++;
    for (int i = 0; i < 8; ++i)
        printf("input %f \n", x[i]);
    // 2) Copy to all eight outputs
    auto out1 = aie::begin(output1);
    auto out2 = aie::begin(output2);
    auto out3 = aie::begin(output3);
    auto out4 = aie::begin(output4);
    auto out5 = aie::begin(output5);
    auto out6 = aie::begin(output6);
    auto out7 = aie::begin(output7);
    auto out8 = aie::begin(output8);

    for (int i = 0; i < 8; ++i) {
        float val = x[i];
        *out1++ = val;
        *out2++ = val;
        *out3++ = val;
        *out4++ = val;
        *out5++ = val;
        *out6++ = val;
        *out7++ = val;
        *out8++ = val;
    }
}
