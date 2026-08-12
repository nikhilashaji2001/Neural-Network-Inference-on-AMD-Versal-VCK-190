#pragma once
#include "adf.h"
#include <aie_api/aie.hpp>

class outputKernel {
public:
  outputKernel() {}

  // 8 hidden inputs (each 1 value), 1 final output (1 value)
  void outputKernelRun(
    adf::input_buffer<float, adf::extents<1>> & in1,
    adf::input_buffer<float, adf::extents<1>> & in2,
    adf::input_buffer<float, adf::extents<1>> & in3,
    adf::input_buffer<float, adf::extents<1>> & in4,
    adf::input_buffer<float, adf::extents<1>> & in5,
    adf::input_buffer<float, adf::extents<1>> & in6,
    adf::input_buffer<float, adf::extents<1>> & in7,
    adf::input_buffer<float, adf::extents<1>> & in8,
    adf::output_buffer<float, adf::extents<1>> & outY
  );

  static void registerKernelClass() {
    REGISTER_FUNCTION(outputKernel::outputKernelRun);
  }
};