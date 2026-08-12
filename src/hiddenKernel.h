#pragma once
#include "adf.h"
#include <aie_api/aie.hpp>

// ---- Shared parameters (declared here, defined in hidden_funcs.cpp) ----
extern const float HK_W[8][8];
extern const float HK_M[8];
extern const float HK_STDD[8];
extern const float HK_B[8];

// ---- 8 kernel function prototypes ----
void hidden_run0(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run1(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run2(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run3(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run4(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run5(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run6(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);
void hidden_run7(adf::input_buffer<float, adf::extents<8>> &hin,
                 adf::output_buffer<float, adf::extents<1>> &hout);