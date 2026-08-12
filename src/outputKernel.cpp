#include "./outputKernel.h"


static constexpr float Wout[8] = {
  0.3186, -0.3150, -0.3757, -0.2758, -0.2592, 0.1227, 0.1262, 0.2929
};
static constexpr float Bout = -1.6577;  
static constexpr float mn = 725139.2792027917;
static constexpr float stdn = 179703.9557057478;
void outputKernel::outputKernelRun(
  adf::input_buffer<float, adf::extents<1>> & in1,
  adf::input_buffer<float, adf::extents<1>> & in2,
  adf::input_buffer<float, adf::extents<1>> & in3,
  adf::input_buffer<float, adf::extents<1>> & in4,
  adf::input_buffer<float, adf::extents<1>> & in5,
  adf::input_buffer<float, adf::extents<1>> & in6,
  adf::input_buffer<float, adf::extents<1>> & in7,
  adf::input_buffer<float, adf::extents<1>> & in8,
  adf::output_buffer<float, adf::extents<1>> & outY
) {
  // 1) Load the 8 hidden activations 
   float u0 = *aie::begin(in1);
   float u1 = *aie::begin(in2);
   float u2 = *aie::begin(in3);
   float u3 = *aie::begin(in4);
   float u4 = *aie::begin(in5);
   float u5 = *aie::begin(in6);
   float u6 = *aie::begin(in7);
   float u7 = *aie::begin(in8);


  // 2) Dot product + bias
  /*float y = Bout+
            Wout[0]*u0 + Wout[1]*u1 + Wout[2]*u2 + Wout[3]*u3
          + Wout[4]*u4 + Wout[5]*u5 + Wout[6]*u6 + Wout[7]*u7;
*/
float u[8] = {u0, u1, u2, u3, u4, u5, u6, u7};
float y = Bout;
printf("Initial y = Bout = %.4f\n", y);

for (int i = 0; i < 8; ++i) {
    float term = Wout[i] * u[i];
    y += term;
    printf("Step %d: Wout[%d]*u[%d] = %.4f * %.4f = %.4f, partial sum = %.4f\n",
           i, i, i, Wout[i], u[i], term, y);
}


  // (Optional) activation for classification:
  y = std::max(0.0f, y);           // ReLU

float ysc = y*stdn+mn;
printf("Final output y (after ReLU) = %.4f\n", ysc);

  // 3) Write out as u32 bit pattern
  *aie::begin(outY) = ysc;
}