#include "adf.h"
#include "adf/new_frontend/adf.h"
#include "inputKernel.h"
#include "hiddenKernel.h"     // << functions header
#include "outputKernel.h"
#include "aie_api/aie.hpp"
#include "aie_api/aie_adf.hpp"

using namespace adf;

class mygraph : public graph {
public:
  input_plio  in1;
  output_plio out1;
  kernel k1, k2;
  kernel kh1, kh2, kh3, kh4, kh5, kh6, kh7, kh8;

  mygraph() {
    in1  = input_plio ::create(plio_32_bits, "data/noise1.txt");
    out1 = output_plio::create(plio_32_bits, "data/final_out.txt");

    k1 = kernel::create_object<inputKernel>();
    source(k1) = "src/inputKernel.cpp";
    runtime<ratio>(k1) = 0.9;

    kh1 = kernel::create(hidden_run0); source(kh1) = "src/hiddenKernel.cpp"; runtime<ratio>(kh1) = 0.9;
    kh2 = kernel::create(hidden_run1); source(kh2) = "src/hiddenKernel.cpp"; runtime<ratio>(kh2) = 0.9;
    kh3 = kernel::create(hidden_run2); source(kh3) = "src/hiddenKernel.cpp"; runtime<ratio>(kh3) = 0.9;
    kh4 = kernel::create(hidden_run3); source(kh4) = "src/hiddenKernel.cpp"; runtime<ratio>(kh4) = 0.9;
    kh5 = kernel::create(hidden_run4); source(kh5) = "src/hiddenKernel.cpp"; runtime<ratio>(kh5) = 0.9;
    kh6 = kernel::create(hidden_run5); source(kh6) = "src/hiddenKernel.cpp"; runtime<ratio>(kh6) = 0.9;
    kh7 = kernel::create(hidden_run6); source(kh7) = "src/hiddenKernel.cpp"; runtime<ratio>(kh7) = 0.9;
    kh8 = kernel::create(hidden_run7); source(kh8) = "src/hiddenKernel.cpp"; runtime<ratio>(kh8) = 0.9;

    k2 = kernel::create_object<outputKernel>();
    source(k2) = "src/outputKernel.cpp";
    runtime<ratio>(k2) = 0.9;

    // Connections
    connect <> l1(in1.out[0], k1.in[0]);

    connect<> lhin1(k1.out[0], kh1.in[0]);
    connect<> lhin2(k1.out[1], kh2.in[0]);
    connect<> lhin3(k1.out[2], kh3.in[0]);
    connect<> lhin4(k1.out[3], kh4.in[0]);
    connect<> lhin5(k1.out[4], kh5.in[0]);
    connect<> lhin6(k1.out[5], kh6.in[0]);
    connect<> lhin7(k1.out[6], kh7.in[0]);
    connect<> lhin8(k1.out[7], kh8.in[0]);

    connect<> lhout1(kh1.out[0], k2.in[0]);
    connect<> lhout2(kh2.out[0], k2.in[1]);
    connect<> lhout3(kh3.out[0], k2.in[2]);
    connect<> lhout4(kh4.out[0], k2.in[3]);
    connect<> lhout5(kh5.out[0], k2.in[4]);
    connect<> lhout6(kh6.out[0], k2.in[5]);
    connect<> lhout7(kh7.out[0], k2.in[6]);
    connect<> lhout8(kh8.out[0], k2.in[7]);

    connect<> l2(k2.out[0], out1.in[0]);
  }
};