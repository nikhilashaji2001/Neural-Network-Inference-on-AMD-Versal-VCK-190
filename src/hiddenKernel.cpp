#include "hiddenKernel.h"
#include <cstdio>

// ---- Parameters (exactly your values) ----
const float HK_W[8][8] = {
  {  0.7728f,  0.3972f,  0.0449f,  0.3017f,  0.0309f,  0.2147f, -0.0889f,  0.2312f },
  { -0.2291f, -0.3675f,  0.1819f,  0.0870f,  0.1573f, -0.1038f,  0.0891f, -0.0661f },
  { -0.2645f, -0.0562f, -0.2898f,  0.1111f, -0.2664f, -0.1922f, -0.2246f,  0.2168f },
  { -0.2783f, -0.1626f, -0.0996f, -0.2122f,  0.0333f, -0.3484f,  0.3185f, -0.2995f },
  { -0.2704f, -0.0503f, -0.2390f,  0.2390f, -0.0478f,  0.1328f, -0.0422f, -0.1269f },
  {  0.5730f,  0.0058f,  0.2775f,  0.2917f,  0.3150f, -0.0163f,  0.2873f,  0.0918f },
  {  0.1791f, -0.2151f, -0.3492f, -0.1362f, -0.2704f,  0.2893f,  0.1016f,  0.1460f },
  {  0.1116f, -0.0061f,  0.2759f, -0.2504f,  0.0222f, -0.2409f,  0.1088f, -0.1215f }
};

const float HK_M[8] = {
  5.02750000e-01, 2.98400000e+00, 1.96325000e+00, 2.26298607e+03,
  1.99600000e+00, 1.00175000e+00, 4.74500000e-01, 4.99750000e-01
};

const float HK_STDD[8] = {
  4.99992437e-01, 1.41871209e+00, 8.19389674e-01, 9.98222836e+02,
  8.09928392e-01, 8.21125409e-01, 4.99349327e-01, 4.99999937e-01
};

const float HK_B[8] = {
  -1.3466f,  1.4264f,  1.7889f, -0.2091f,  1.2924f, -1.6354f,  0.3172f,  0.1176f
};

// Shared implementation
static inline void compute_hidden(int neuron,
                                  adf::input_buffer<float, adf::extents<8>> &hin,
                                  adf::output_buffer<float, adf::extents<1>> &hout) {
  float x[8], xs[8];

  auto in = aie::begin(hin);
  for (int i = 0; i < 8; ++i) x[i] = *in++;

  for (int i = 0; i < 8; ++i)
    xs[i] = (x[i] - HK_M[i]) / HK_STDD[i];
for (int i = 0; i < 8; ++i)
        printf("input %f \n", xs[i]);
  float acc = 0.0f;
  for (int i = 0; i < 8; ++i)
    acc += xs[i] * HK_W[neuron][i];

  float y = acc + HK_B[neuron];
  if (y < 0.0f) y = 0.0f; // optional ReLU

  *aie::begin(hout) = y;
  printf("Hidden neuron %d output = %f\n", neuron, y);
}

// 8 function kernels
void hidden_run0(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(0, hin, hout); }
void hidden_run1(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(1, hin, hout); }
void hidden_run2(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(2, hin, hout); }
void hidden_run3(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(3, hin, hout); }
void hidden_run4(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(4, hin, hout); }
void hidden_run5(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(5, hin, hout); }
void hidden_run6(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(6, hin, hout); }
void hidden_run7(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout) { compute_hidden(7, hin, hout); }

// Register with ADF
REGISTER_FUNCTION(hidden_run0);
REGISTER_FUNCTION(hidden_run1);
REGISTER_FUNCTION(hidden_run2);
REGISTER_FUNCTION(hidden_run3);
REGISTER_FUNCTION(hidden_run4);
REGISTER_FUNCTION(hidden_run5);
REGISTER_FUNCTION(hidden_run6);
REGISTER_FUNCTION(hidden_run7);