#ifndef DEFINES_H_
#define DEFINES_H_

#include "ap_fixed.h"
#include "ap_int.h"
#include "nnet_utils/nnet_types.h"
#include <array>
#include <cstddef>
#include <cstdio>
#include <tuple>
#include <tuple>


// hls-fpga-machine-learning insert numbers

// hls-fpga-machine-learning insert layer-precision
typedef nnet::array<ap_fixed<10,4,AP_RND,AP_SAT_SYM,0>, 1*1> waveform_t;
typedef ap_fixed<18,5> q_conv2d_accum_t;
typedef nnet::array<ap_fixed<18,5>, 12*1> q_conv2d_t;
typedef ap_fixed<7,0> q_conv2d_weight_t;
typedef ap_fixed<4,0> q_conv2d_bias_t;
typedef nnet::array<ap_ufixed<17,4>, 12*1> q_conv2d_relu_t;
typedef ap_fixed<18,8> q_conv2d_relu_table_t;
typedef ap_ufixed<17,4> max_pooling2d_accum_t;
typedef nnet::array<ap_fixed<9,3,AP_RND,AP_SAT_SYM,0>, 12*1> max_pooling2d_t;
typedef ap_fixed<17,4> q_conv2d_1_accum_t;
typedef nnet::array<ap_fixed<8,1,AP_RND,AP_SAT_SYM,0>, 12*1> q_conv2d_1_t;
typedef ap_fixed<8,1> q_conv2d_1_weight_t;
typedef ap_fixed<3,-1> q_conv2d_1_bias_t;
typedef ap_fixed<16,4> q_conv2d_2_accum_t;
typedef nnet::array<ap_fixed<16,4>, 16*1> q_conv2d_2_t;
typedef ap_fixed<6,1> q_conv2d_2_weight_t;
typedef ap_fixed<5,0> q_conv2d_2_bias_t;
typedef nnet::array<ap_ufixed<15,3>, 16*1> q_conv2d_2_relu_t;
typedef ap_fixed<18,8> q_conv2d_2_relu_table_t;
typedef ap_ufixed<15,3> max_pooling2d_1_accum_t;
typedef nnet::array<ap_fixed<4,1,AP_RND,AP_SAT_SYM,0>, 16*1> max_pooling2d_1_t;
typedef ap_fixed<15,9> q_dense_accum_t;
typedef nnet::array<ap_fixed<15,9>, 32*1> q_dense_t;
typedef ap_fixed<4,1> q_dense_weight_t;
typedef ap_fixed<5,1> q_dense_bias_t;
typedef ap_uint<1> layer14_index;
typedef nnet::array<ap_fixed<11,6,AP_RND,AP_SAT_SYM,0>, 32*1> relu_hidden_t;
typedef ap_fixed<18,8> relu_hidden_table_t;
typedef ap_fixed<22,11> q_dense_1_accum_t;
typedef nnet::array<ap_fixed<12,8,AP_RND,AP_SAT,0>, 1*1> result_t;
typedef ap_fixed<8,2> q_dense_1_weight_t;
typedef ap_fixed<1,-1> q_dense_1_bias_t;
typedef ap_uint<1> layer17_index;

// hls-fpga-machine-learning insert emulator-defines

// RAVEL Aria wide-stream types.
typedef nnet::array<ap_fixed<10,4,AP_RND,AP_SAT_SYM,0>, 8*4> waveform_x8_t;
typedef nnet::array<ap_fixed<10,5,AP_TRN,AP_WRAP,0>, 8*4> waveform_fixed_x8_t;
typedef nnet::array<ap_fixed<18,5>, 48> q_conv2d_x4_t;
typedef nnet::array<ap_ufixed<17,4>, 48> q_conv2d_relu_x4_t;
typedef nnet::array<ap_fixed<9,3,AP_RND,AP_SAT_SYM,0>, 48> max_pooling2d_x4_t;

typedef nnet::array<ap_fixed<8,1,AP_RND,AP_SAT_SYM,0>, 48> ravel_conv2d_1_window_t;
typedef nnet::array<ap_fixed<4,1,AP_RND,AP_SAT_SYM,0>, 64> ravel_max_pool2d_1_window_t;
#endif
