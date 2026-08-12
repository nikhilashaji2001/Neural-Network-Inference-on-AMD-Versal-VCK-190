#pragma once

#include "adf.h"
#include <aie_api/aie.hpp>

class inputKernel
{
private:


public:
    inputKernel();

    void inputKernelRun(
    adf::input_buffer<float, adf::extents<8>> & input 
    ,adf::output_buffer<float, adf::extents<8>> & output1
    ,adf::output_buffer<float, adf::extents<8>> & output2
    ,adf::output_buffer<float, adf::extents<8>> & output3
    ,adf::output_buffer<float, adf::extents<8>> & output4
    ,adf::output_buffer<float, adf::extents<8>> & output5
    ,adf::output_buffer<float, adf::extents<8>> & output6
    ,adf::output_buffer<float, adf::extents<8>> & output7
    ,adf::output_buffer<float, adf::extents<8>> & output8
   
    );


    static void registerKernelClass()
    {
        REGISTER_FUNCTION(inputKernel::inputKernelRun);
    }
};