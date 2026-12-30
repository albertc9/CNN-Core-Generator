#include "cnn_core.h"
#include "parameters.h"
#include "nnet_utils/nnet_aria.h"
#include "nnet_utils/ravel_bridges.h"
#include "nnet_utils/ravel_dense.h"
#include "weights/w14_ravel_matrix.h"
#include "nnet_utils/ravel_windows.h"
#include "nnet_utils/ravel_affine.h"
namespace ravel {
template<> struct convolution_output<config19, ap_fixed<4,1,AP_RND,AP_SAT_SYM,0>> {
    typedef ap_fixed<16,4> type;
    static ap_fixed<4,1,AP_RND,AP_SAT_SYM,0> finish(type value) {
        #pragma HLS INLINE
        ap_ufixed<15,3> rectified = 0;
        if (value > 0) rectified = value;
        config11::accum_t compared = rectified;
        return compared;
    }
};
}

void cnn_core(hls::stream<waveform_fixed_x8_t> &waveform, hls::stream<result_t> &layer17_out) {
    #pragma HLS INTERFACE axis port=waveform,layer17_out
    #pragma HLS DATAFLOW
#ifndef __SYNTHESIS__
    static bool loaded = false;
    if (!loaded) {
        nnet::load_weights_from_txt<q_conv2d_bias_t, 12>(b3, "b3.txt");
        nnet::load_weights_from_txt<q_conv2d_weight_t, 84>(w3, "w3.txt");
        nnet::load_weights_from_txt<q_conv2d_1_bias_t, 12>(b7, "b7.txt");
        nnet::load_weights_from_txt<q_conv2d_1_weight_t, 1008>(w7, "w7.txt");
        nnet::load_weights_from_txt<q_conv2d_2_bias_t, 16>(b9, "b9.txt");
        nnet::load_weights_from_txt<q_conv2d_2_weight_t, 192>(w9, "w9.txt");
        nnet::load_weights_from_txt<q_dense_bias_t, 32>(b14, "b14.txt");
        nnet::load_weights_from_txt<q_dense_weight_t, 28672>(w14, "w14.txt");
        nnet::load_weights_from_txt<q_dense_1_bias_t, 1>(b17, "b17.txt");
        nnet::load_weights_from_txt<q_dense_1_weight_t, 32>(w17, "w17.txt");
        loaded = true;
    }
#endif
    hls::stream<waveform_x8_t> waveform_quantized("waveform_quantized");
    #pragma HLS STREAM variable=waveform_quantized depth=4
    hls::stream<max_pooling2d_x4_t> layer5_out_x4("layer5_out_x4");
    #pragma HLS STREAM variable=layer5_out_x4 depth=4
    hls::stream<ravel_conv2d_1_window_t> layer7_out("layer7_out");
    #pragma HLS STREAM variable=layer7_out depth=4
    hls::stream<ravel_max_pool2d_1_window_t> layer9_out("layer9_out");
    #pragma HLS STREAM variable=layer9_out depth=4
    hls::stream<ravel_max_pool2d_1_window_t> layer11_out("layer11_out");
    #pragma HLS STREAM variable=layer11_out depth=4
    hls::stream<q_dense_t> layer14_out("layer14_out");
    #pragma HLS STREAM variable=layer14_out depth=4
    hls::stream<relu_hidden_t> layer15_out("layer15_out");
    #pragma HLS STREAM variable=layer15_out depth=4
    nnet::convert_input<waveform_fixed_x8_t, waveform_x8_t, 32>(waveform, waveform_quantized);
    nnet::phara_pool_aligned_hybrid_p8_scheduled_cl<waveform_x8_t, q_conv2d_x4_t, q_conv2d_relu_x4_t, max_pooling2d_x4_t, config3, config5>(waveform_quantized, layer5_out_x4, w3, b3);
    // RAVEL_OBSERVE max_pool2d_0:out0 layer5_out_x4 2976
    ravel::interleaved_conv<max_pooling2d_x4_t, ravel_conv2d_1_window_t, config7, 4, ravel_matrix_conv2d_1, 2>(layer5_out_x4, layer7_out);
    // RAVEL_OBSERVE conv2d_1:out0 layer7_out 1344
    ravel::shared_conv<ravel_conv2d_1_window_t, ravel_max_pool2d_1_window_t, config19, 4, ravel_matrix_conv2d_2, 2>(layer7_out, layer9_out);
    ravel::finished_pool<ravel_max_pool2d_1_window_t, config11, 4>(layer9_out, layer11_out);
    // RAVEL_OBSERVE max_pool2d_1:out0 layer11_out 896
    // RAVEL_OBSERVE reshape_0:out0 layer11_out 896
    ravel::dense_matrix_short_stream<ravel_max_pool2d_1_window_t, q_dense_t, config14, w14_ravel_matrix_form>(layer11_out, layer14_out, w14_ravel_matrix, b14);
    // RAVEL_OBSERVE dense_0:out0 layer14_out 32
    nnet::relu<q_dense_t, relu_hidden_t, relu_config15>(layer14_out, layer15_out);
    // RAVEL_OBSERVE relu_2:out0 layer15_out 32
    nnet::dense<relu_hidden_t, result_t, config17>(layer15_out, layer17_out, w17, b17);
    // RAVEL_OBSERVE dense_1:out0 layer17_out 1
}
