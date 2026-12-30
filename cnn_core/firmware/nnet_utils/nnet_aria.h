#ifndef NNET_ARIA_H_
#define NNET_ARIA_H_

#include "hls_stream.h"
#include "nnet_common.h"
#include "nnet_dense.h"
#include "nnet_mult.h"

namespace nnet {

// Bring words of the fixed core input type to the type of the first quantizer
// of the model. Its scalar type carries the rounding and the saturation.
template <class data_T, class res_T, unsigned WORDS>
void convert_input(hls::stream<data_T> &data, hls::stream<res_T> &res) {
    static_assert(data_T::size == res_T::size, "Input conversion keeps the lanes of a word");
ConvertInput:
    for (unsigned word = 0; word < WORDS; word++) {
        #pragma HLS PIPELINE II=1
        const data_T incoming = data.read();
        res_T outgoing;
        #pragma HLS ARRAY_PARTITION variable=outgoing complete
        for (unsigned lane = 0; lane < data_T::size; lane++) {
            #pragma HLS UNROLL
            outgoing[lane] = incoming[lane];
        }
        res.write(outgoing);
    }
}

template <class BASE_CONFIG_T>
struct aria_first_conv_mult_config : BASE_CONFIG_T {
    static const unsigned multiplier_limit = 672;
};

template <class data_T, class res_T, typename CONFIG_T>
void first_conv_2row_4lane_temporal_wide_cl(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,
    typename CONFIG_T::weight_t weights[
        CONFIG_T::filt_height * CONFIG_T::filt_width * CONFIG_T::n_chan * CONFIG_T::n_filt],
    typename CONFIG_T::bias_t biases[CONFIG_T::n_filt]
) {
    static_assert(CONFIG_T::n_chan == 1, "Aria first convolution requires one channel");
    static_assert(CONFIG_T::filt_width == 1, "Aria first convolution requires filt_width=1");
    static_assert(CONFIG_T::stride_width == 1, "Aria first convolution requires stride_width=1");
    static_assert(CONFIG_T::in_width * 2 == data_T::size, "Aria input word must contain two rows");
    static_assert(CONFIG_T::n_filt * CONFIG_T::out_width == res_T::size,
                  "Aria convolution output must contain every width/filter lane");
    static_assert(CONFIG_T::in_height % 2 == 0, "Aria input height must be even");
    static_assert(CONFIG_T::stride_height >= 2, "Aria pair schedule requires stride_height>=2");

    typedef typename data_T::value_type data_value_t;
    typedef typename res_T::value_type res_value_t;
    data_value_t row_buf[CONFIG_T::filt_height][CONFIG_T::in_width];
    #pragma HLS ARRAY_PARTITION variable=row_buf complete dim=0

    unsigned next_window_end = CONFIG_T::filt_height - 1;

ReadPairsWide:
    for (unsigned i_pair = 0; i_pair < CONFIG_T::in_height / 2; i_pair++) {
        #pragma HLS PIPELINE II=1
        data_T in_pack = data.read();
        data_value_t row0[CONFIG_T::in_width];
        data_value_t row1[CONFIG_T::in_width];
        #pragma HLS ARRAY_PARTITION variable=row0 complete
        #pragma HLS ARRAY_PARTITION variable=row1 complete
        for (unsigned c = 0; c < CONFIG_T::in_width; c++) {
            #pragma HLS UNROLL
            row0[c] = in_pack[c];
            row1[c] = in_pack[CONFIG_T::in_width + c];
        }

        data_value_t old_buf[CONFIG_T::filt_height][CONFIG_T::in_width];
        #pragma HLS ARRAY_PARTITION variable=old_buf complete dim=0
        for (unsigned b = 0; b < CONFIG_T::filt_height; b++) {
            #pragma HLS UNROLL
            for (unsigned c = 0; c < CONFIG_T::in_width; c++) {
                #pragma HLS UNROLL
                old_buf[b][c] = row_buf[b][c];
            }
        }
        for (unsigned c = 0; c < CONFIG_T::in_width; c++) {
            #pragma HLS UNROLL
            row_buf[0][c] = row1[c];
            row_buf[1][c] = row0[c];
        }
        for (unsigned b = 2; b < CONFIG_T::filt_height; b++) {
            #pragma HLS UNROLL
            for (unsigned c = 0; c < CONFIG_T::in_width; c++) {
                #pragma HLS UNROLL
                row_buf[b][c] = old_buf[b - 2][c];
            }
        }

        const unsigned pair_row0 = i_pair * 2;
        const bool emit_row0 = next_window_end == pair_row0;
        const bool emit_row1 = next_window_end == pair_row0 + 1;
        if (emit_row0 || emit_row1) {
            res_T res_pack;
            PRAGMA_DATA_PACK(res_pack)
        WriteOutputWidth:
            for (unsigned i_iw = 0; i_iw < CONFIG_T::out_width; i_iw++) {
                #pragma HLS UNROLL
                data_value_t kernel_data[CONFIG_T::filt_height];
                #pragma HLS ARRAY_PARTITION variable=kernel_data complete
                for (unsigned k = 0; k < CONFIG_T::filt_height - 2; k++) {
                    #pragma HLS UNROLL
                    kernel_data[k] = emit_row0
                        ? old_buf[CONFIG_T::filt_height - 2 - k][i_iw]
                        : old_buf[CONFIG_T::filt_height - 3 - k][i_iw];
                }
                kernel_data[CONFIG_T::filt_height - 2] = emit_row0 ? old_buf[0][i_iw] : row0[i_iw];
                kernel_data[CONFIG_T::filt_height - 1] = emit_row0 ? row0[i_iw] : row1[i_iw];

                res_value_t res_out[CONFIG_T::n_filt];
                #pragma HLS ARRAY_PARTITION variable=res_out complete
                using mult_config = aria_first_conv_mult_config<
                    typename CONFIG_T::mult_config>;
                mult_config::template kernel<
                    data_value_t, res_value_t, mult_config>::dense(
                        kernel_data, res_out, weights, biases);
                for (unsigned i_f = 0; i_f < CONFIG_T::n_filt; i_f++) {
                    #pragma HLS UNROLL
                    res_pack[i_iw * CONFIG_T::n_filt + i_f] = res_out[i_f];
                }
            }
            res.write(res_pack);
            next_window_end += CONFIG_T::stride_height;
        }
    }
}

template <class data_T, class res_T, typename CONFIG_T>
void first_conv_4row_compute_window(
    typename data_T::value_type rows[8][CONFIG_T::in_width],
    unsigned offset,
    res_T &res_pack,
    typename CONFIG_T::weight_t weights[
        CONFIG_T::filt_height * CONFIG_T::filt_width * CONFIG_T::n_chan * CONFIG_T::n_filt],
    typename CONFIG_T::bias_t biases[CONFIG_T::n_filt]
) {
    #pragma HLS INLINE
    PRAGMA_DATA_PACK(res_pack)
ComputeOutputWidth:
    for (unsigned i_iw = 0; i_iw < CONFIG_T::out_width; i_iw++) {
        #pragma HLS UNROLL
        typename data_T::value_type kernel_data[CONFIG_T::filt_height];
        #pragma HLS ARRAY_PARTITION variable=kernel_data complete
        for (unsigned k = 0; k < CONFIG_T::filt_height; k++) {
            #pragma HLS UNROLL
            kernel_data[k] = rows[offset + k][i_iw];
        }
        typename res_T::value_type res_out[CONFIG_T::n_filt];
        #pragma HLS ARRAY_PARTITION variable=res_out complete
        using mult_config = aria_first_conv_mult_config<
            typename CONFIG_T::mult_config>;
        mult_config::template kernel<
            typename data_T::value_type,
            typename res_T::value_type,
            mult_config>::dense(
                kernel_data, res_out, weights, biases);
        for (unsigned i_f = 0; i_f < CONFIG_T::n_filt; i_f++) {
            #pragma HLS UNROLL
            res_pack[i_iw * CONFIG_T::n_filt + i_f] = res_out[i_f];
        }
    }
}

template <class data_T, class res_T, typename CONFIG_T>
void first_conv_4row_4lane_temporal_wide_cl(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,
    typename CONFIG_T::weight_t weights[
        CONFIG_T::filt_height * CONFIG_T::filt_width * CONFIG_T::n_chan * CONFIG_T::n_filt],
    typename CONFIG_T::bias_t biases[CONFIG_T::n_filt]
) {
    static_assert(CONFIG_T::n_chan == 1, "Aria first convolution requires one channel");
    static_assert(CONFIG_T::filt_height == 5 && CONFIG_T::filt_width == 1,
                  "Aria P4 convolution requires a 5x1 kernel");
    static_assert(CONFIG_T::stride_height == 3 && CONFIG_T::stride_width == 1,
                  "Aria P4 convolution requires stride 3x1");
    static_assert(CONFIG_T::in_width * 4 == data_T::size,
                  "Aria P4 input word must contain four rows");
    static_assert(CONFIG_T::n_filt * CONFIG_T::out_width == res_T::size,
                  "Aria convolution output must contain every width/filter lane");
    static_assert(CONFIG_T::in_height % 4 == 0,
                  "Aria P4 input height must be divisible by four");

    typename data_T::value_type previous[4][CONFIG_T::in_width];
    typename data_T::value_type window_rows[8][CONFIG_T::in_width];
    #pragma HLS ARRAY_PARTITION variable=previous complete dim=0
    #pragma HLS ARRAY_PARTITION variable=window_rows complete dim=0
    bool pending = false;
    unsigned word = 0;
    unsigned word_phase = 0;

ReadAndDrainP4:
    for (unsigned cycle = 0; cycle < CONFIG_T::out_height + 1; cycle++) {
        #pragma HLS PIPELINE II=1
        if (pending) {
            res_T output;
            first_conv_4row_compute_window<data_T, res_T, CONFIG_T>(
                window_rows, 3, output, weights, biases);
            res.write(output);
            pending = false;
        } else {
            data_T input_word = data.read();
            for (unsigned row = 0; row < 4; row++) {
                #pragma HLS UNROLL
                for (unsigned column = 0; column < CONFIG_T::in_width; column++) {
                    #pragma HLS UNROLL
                    if (word != 0) {
                        window_rows[row][column] = previous[row][column];
                    }
                    window_rows[row + 4][column] =
                        input_word[row * CONFIG_T::in_width + column];
                }
            }

            if (word != 0) {
                const unsigned offset = word_phase == 1 ? 0 :
                                        word_phase == 2 ? 2 : 1;
                res_T output;
                first_conv_4row_compute_window<data_T, res_T, CONFIG_T>(
                    window_rows, offset, output, weights, biases);
                res.write(output);
                pending = word_phase == 1;
            }

            for (unsigned row = 0; row < 4; row++) {
                #pragma HLS UNROLL
                for (unsigned column = 0; column < CONFIG_T::in_width; column++) {
                    #pragma HLS UNROLL
                    previous[row][column] =
                        input_word[row * CONFIG_T::in_width + column];
                }
            }
            word++;
            word_phase = word_phase == 2 ? 0 : word_phase + 1;
        }
    }
}

template <class data_T, class res_T, typename CONFIG_T>
void maxpool2d_wide_nonoverlap_cl(
    hls::stream<data_T> &data, hls::stream<res_T> &res
) {
    static_assert(CONFIG_T::pool_height == 2 && CONFIG_T::stride_height == 2,
                  "Aria pooling requires non-overlapping 2x1 windows");
    static_assert(CONFIG_T::pool_width == 1 && CONFIG_T::stride_width == 1,
                  "Aria pooling requires width 1");
    static_assert(CONFIG_T::pad_top == 0 && CONFIG_T::pad_bottom == 0 &&
                  CONFIG_T::pad_left == 0 && CONFIG_T::pad_right == 0,
                  "Aria pooling does not support padding");
    static_assert(CONFIG_T::pool_op == nnet::Max, "Aria pooling requires Max");
    static_assert(data_T::size == CONFIG_T::in_width * CONFIG_T::n_filt,
                  "Aria pool input packing mismatch");
    static_assert(res_T::size == CONFIG_T::out_width * CONFIG_T::n_filt,
                  "Aria pool output packing mismatch");

    typename data_T::value_type previous[data_T::size];
    #pragma HLS ARRAY_PARTITION variable=previous complete
    bool second_row = false;
PoolRows:
    for (unsigned row = 0; row < CONFIG_T::in_height; row++) {
        #pragma HLS PIPELINE II=1
        data_T current = data.read();
        if (!second_row) {
            for (unsigned i = 0; i < data_T::size; i++) {
                #pragma HLS UNROLL
                previous[i] = current[i];
            }
        } else {
            res_T output;
            PRAGMA_DATA_PACK(output)
            for (unsigned i = 0; i < res_T::size; i++) {
                #pragma HLS UNROLL
                output[i] = previous[i] > current[i] ? previous[i] : current[i];
            }
            res.write(output);
        }
        second_row = !second_row;
    }
}

template <
    unsigned BUFFER_ROWS,
    class data_T,
    class conv_T,
    class activation_T,
    class res_T,
    typename CONV_CONFIG_T>
void phara_pool_aligned_direct_compute(
    typename data_T::value_type row_buffer[BUFFER_ROWS][CONV_CONFIG_T::in_width],
    unsigned supertile_start,
    res_T &output,
    typename CONV_CONFIG_T::weight_t weights[
        CONV_CONFIG_T::filt_height * CONV_CONFIG_T::filt_width *
        CONV_CONFIG_T::n_chan * CONV_CONFIG_T::n_filt],
    typename CONV_CONFIG_T::bias_t biases[CONV_CONFIG_T::n_filt]
) {
    #pragma HLS INLINE
    PRAGMA_DATA_PACK(output)
ComputePooledWidth:
    for (unsigned column = 0;
         column < CONV_CONFIG_T::out_width;
         column++) {
        #pragma HLS UNROLL
        typename data_T::value_type first_kernel[CONV_CONFIG_T::filt_height];
        typename data_T::value_type second_kernel[CONV_CONFIG_T::filt_height];
        #pragma HLS ARRAY_PARTITION variable=first_kernel complete
        #pragma HLS ARRAY_PARTITION variable=second_kernel complete
        for (unsigned kernel_row = 0;
             kernel_row < CONV_CONFIG_T::filt_height;
             kernel_row++) {
            #pragma HLS UNROLL
            first_kernel[kernel_row] =
                row_buffer[(supertile_start + kernel_row) % BUFFER_ROWS][column];
            second_kernel[kernel_row] =
                row_buffer[(supertile_start +
                            CONV_CONFIG_T::stride_height +
                            kernel_row) % BUFFER_ROWS][column];
        }
        typename conv_T::value_type first_conv[CONV_CONFIG_T::n_filt];
        typename conv_T::value_type second_conv[CONV_CONFIG_T::n_filt];
        #pragma HLS ARRAY_PARTITION variable=first_conv complete
        #pragma HLS ARRAY_PARTITION variable=second_conv complete
        using mult_config = aria_first_conv_mult_config<
            typename CONV_CONFIG_T::mult_config>;
        mult_config::template kernel<
            typename data_T::value_type,
            typename conv_T::value_type,
            mult_config>::dense(first_kernel, first_conv, weights, biases);
        mult_config::template kernel<
            typename data_T::value_type,
            typename conv_T::value_type,
            mult_config>::dense(second_kernel, second_conv, weights, biases);
        for (unsigned filter = 0;
             filter < CONV_CONFIG_T::n_filt;
             filter++) {
            #pragma HLS UNROLL
            typename activation_T::value_type first_activation =
                first_conv[filter] > 0
                    ? (typename activation_T::value_type)first_conv[filter]
                    : (typename activation_T::value_type)0;
            typename activation_T::value_type second_activation =
                second_conv[filter] > 0
                    ? (typename activation_T::value_type)second_conv[filter]
                    : (typename activation_T::value_type)0;
            output[column * CONV_CONFIG_T::n_filt + filter] =
                first_activation > second_activation
                    ? first_activation
                    : second_activation;
        }
    }
}

template <class input_value_T, class conv_value_T>
void phara_affine_graph(
    input_value_T inputs[9],
    conv_value_T outputs[24]
) {
    #pragma HLS INLINE
    typedef ap_int<18> accum_code_t;
    ap_int<input_value_T::width> phara_x0_input_code;
    phara_x0_input_code.range(input_value_T::width - 1, 0) =
        inputs[0].range(input_value_T::width - 1, 0);
    accum_code_t phara_x0 = phara_x0_input_code;
    ap_int<input_value_T::width> phara_x1_input_code;
    phara_x1_input_code.range(input_value_T::width - 1, 0) =
        inputs[1].range(input_value_T::width - 1, 0);
    accum_code_t phara_x1 = phara_x1_input_code;
    ap_int<input_value_T::width> phara_x2_input_code;
    phara_x2_input_code.range(input_value_T::width - 1, 0) =
        inputs[2].range(input_value_T::width - 1, 0);
    accum_code_t phara_x2 = phara_x2_input_code;
    ap_int<input_value_T::width> phara_x3_input_code;
    phara_x3_input_code.range(input_value_T::width - 1, 0) =
        inputs[3].range(input_value_T::width - 1, 0);
    accum_code_t phara_x3 = phara_x3_input_code;
    ap_int<input_value_T::width> phara_x4_input_code;
    phara_x4_input_code.range(input_value_T::width - 1, 0) =
        inputs[4].range(input_value_T::width - 1, 0);
    accum_code_t phara_x4 = phara_x4_input_code;
    ap_int<input_value_T::width> phara_x5_input_code;
    phara_x5_input_code.range(input_value_T::width - 1, 0) =
        inputs[5].range(input_value_T::width - 1, 0);
    accum_code_t phara_x5 = phara_x5_input_code;
    ap_int<input_value_T::width> phara_x6_input_code;
    phara_x6_input_code.range(input_value_T::width - 1, 0) =
        inputs[6].range(input_value_T::width - 1, 0);
    accum_code_t phara_x6 = phara_x6_input_code;
    ap_int<input_value_T::width> phara_x7_input_code;
    phara_x7_input_code.range(input_value_T::width - 1, 0) =
        inputs[7].range(input_value_T::width - 1, 0);
    accum_code_t phara_x7 = phara_x7_input_code;
    ap_int<input_value_T::width> phara_x8_input_code;
    phara_x8_input_code.range(input_value_T::width - 1, 0) =
        inputs[8].range(input_value_T::width - 1, 0);
    accum_code_t phara_x8 = phara_x8_input_code;
    accum_code_t phara_shared9 = phara_x2 + phara_x3;
    accum_code_t phara_shared10 = phara_x4 + phara_x6;
    accum_code_t phara_x5_5f_shift2 = phara_x5 << 2;
    accum_code_t phara_shared11 = phara_x5 - phara_x5_5f_shift2;
    accum_code_t phara_shared12 = phara_x0 + phara_x1;
    accum_code_t phara_x6_5f_shift1 = phara_x6 << 1;
    accum_code_t phara_shared13 = phara_x4 + phara_x6_5f_shift1;
    accum_code_t phara_x2_5f_shift1 = phara_x2 << 1;
    accum_code_t phara_shared14 = phara_x3 - phara_x2_5f_shift1;
    accum_code_t phara_x4_5f_shift1 = phara_x4 << 1;
    accum_code_t phara_shared15 = phara_x5 + phara_x4_5f_shift1;
    accum_code_t phara_x7_5f_shift1 = phara_x7 << 1;
    accum_code_t phara_shared16 = phara_x8 + phara_x7_5f_shift1;
    accum_code_t phara_shared17 = phara_x5 + phara_shared10;
    accum_code_t phara_shared18 = phara_x2 - phara_x3;
    accum_code_t phara_shared19 = phara_x4 + phara_x5;
    accum_code_t phara_shared20 = phara_x7 - phara_x8;
    accum_code_t phara_shared21 = phara_shared9 + phara_shared10;
    accum_code_t phara_x5_5f_shift1 = phara_x5 << 1;
    accum_code_t phara_shared22 = phara_x1 + phara_x5_5f_shift1;
    accum_code_t phara_x2_5f_shift2 = phara_x2 << 2;
    accum_code_t phara_shared23 = phara_x2 - phara_x2_5f_shift2;
    accum_code_t phara_shared24 = phara_x4 - phara_x5;
    accum_code_t phara_shared25 = phara_x8 - phara_x7_5f_shift1;
    accum_code_t phara_x3_5f_shift2 = phara_x3 << 2;
    accum_code_t phara_shared26 = phara_shared14 - phara_x3_5f_shift2;
    accum_code_t phara_shared27 = phara_x3 - phara_shared11;
    accum_code_t phara_shared28 = phara_x0 + phara_shared15;
    accum_code_t phara_shared29 = phara_x6 - phara_shared9;
    accum_code_t phara_shared9_5f_shift1 = phara_shared9 << 1;
    accum_code_t phara_shared30 = phara_x6 - phara_shared9_5f_shift1;
    accum_code_t phara_x3_5f_shift1 = phara_x3 << 1;
    accum_code_t phara_shared31 = phara_x2 + phara_x3_5f_shift1;
    accum_code_t phara_shared32 = phara_x6 - phara_x4_5f_shift1;
    accum_code_t phara_shared33 = phara_x7 + phara_x8;
    accum_code_t phara_x0_5f_shift3 = phara_x0 << 3;
    accum_code_t phara_shared34 = phara_shared9 + phara_x0_5f_shift3;
    accum_code_t phara_shared11_5f_shift1 = phara_shared11 << 1;
    accum_code_t phara_shared35 = phara_x0 + phara_shared11_5f_shift1;
    accum_code_t phara_shared36 = phara_shared11 - phara_shared16;
    accum_code_t phara_shared26_5f_shift2 = phara_shared26 << 2;
    accum_code_t phara_shared37 = phara_x0 + phara_shared26_5f_shift2;
    accum_code_t phara_shared38 = phara_x1 - phara_shared26;
    accum_code_t phara_shared13_5f_shift1 = phara_shared13 << 1;
    accum_code_t phara_shared39 = phara_shared14 - phara_shared13_5f_shift1;
    accum_code_t phara_shared21_5f_shift4 = phara_shared21 << 4;
    accum_code_t phara_shared40 = phara_x6 - phara_shared21_5f_shift4;
    accum_code_t phara_shared12_5f_shift4 = phara_shared12 << 4;
    accum_code_t phara_shared41 = phara_x1 + phara_shared12_5f_shift4;
    accum_code_t phara_shared42 = phara_shared41 - phara_x5_5f_shift1;
    accum_code_t phara_shared10_5f_shift2 = phara_shared10 << 2;
    accum_code_t phara_shared43 = phara_x3 + phara_shared10_5f_shift2;
    accum_code_t phara_shared44 = phara_x4 + phara_shared9;
    accum_code_t phara_shared12_5f_shift2 = phara_shared12 << 2;
    accum_code_t phara_shared45 = phara_x4 - phara_shared12_5f_shift2;
    accum_code_t phara_shared9_5f_shift5 = phara_shared9 << 5;
    accum_code_t phara_shared46 = phara_x5 + phara_shared9_5f_shift5;
    accum_code_t phara_shared47 = phara_x7 - phara_shared46;
    accum_code_t phara_shared48 = phara_shared10 + phara_shared18;
    accum_code_t phara_shared49 = phara_x1 - phara_x6;
    accum_code_t phara_shared50 = phara_x3 + phara_x2_5f_shift1;
    accum_code_t phara_shared51 = phara_x5 + phara_x7;
    accum_code_t phara_shared52 = phara_shared29 + phara_x3_5f_shift2;
    accum_code_t phara_constant0 = 2048;
    accum_code_t phara_y0_5f_f0_5f_sum0 = phara_x5 - phara_constant0;
    accum_code_t phara_shared12_5f_shift3 = phara_shared12 << 3;
    accum_code_t phara_y0_5f_f0_5f_sum1 = phara_y0_5f_f0_5f_sum0 + phara_shared12_5f_shift3;
    accum_code_t phara_y0_5f_f0_5f_sum2 = phara_shared43 - phara_y0_5f_f0_5f_sum1;
    accum_code_t phara_shared29_5f_shift4 = phara_shared29 << 4;
    accum_code_t phara_y0_5f_f0_5f_sum3 = phara_y0_5f_f0_5f_sum2 - phara_shared29_5f_shift4;
    accum_code_t phara_shared42_5f_shift1 = phara_shared42 << 1;
    accum_code_t phara_y0_5f_f0_5f_sum4 = phara_y0_5f_f0_5f_sum3 + phara_shared42_5f_shift1;
    accum_code_t phara_constant1 = 3584;
    accum_code_t phara_x1_5f_shift2 = phara_x1 << 2;
    accum_code_t phara_y0_5f_f1_5f_sum0 = phara_constant1 + phara_x1_5f_shift2;
    accum_code_t phara_x6_5f_shift4 = phara_x6 << 4;
    accum_code_t phara_y0_5f_f1_5f_sum1 = phara_shared12 + phara_x6_5f_shift4;
    accum_code_t phara_y0_5f_f1_5f_sum2 = phara_shared24 + phara_shared23;
    accum_code_t phara_y0_5f_f1_5f_sum3 = phara_y0_5f_f1_5f_sum0 + phara_y0_5f_f1_5f_sum2;
    accum_code_t phara_shared45_5f_shift2 = phara_shared45 << 2;
    accum_code_t phara_y0_5f_f1_5f_sum4 = phara_y0_5f_f1_5f_sum1 - phara_shared45_5f_shift2;
    accum_code_t phara_shared44_5f_shift3 = phara_shared44 << 3;
    accum_code_t phara_y0_5f_f1_5f_sum5 = phara_shared35 - phara_shared44_5f_shift3;
    accum_code_t phara_y0_5f_f1_5f_sum6 = phara_y0_5f_f1_5f_sum3 + phara_y0_5f_f1_5f_sum4;
    accum_code_t phara_y0_5f_f1_5f_sum5_5f_shift2 = phara_y0_5f_f1_5f_sum5 << 2;
    accum_code_t phara_y0_5f_f1_5f_sum7 = phara_y0_5f_f1_5f_sum6 - phara_y0_5f_f1_5f_sum5_5f_shift2;
    accum_code_t phara_constant2 = 2560;
    accum_code_t phara_y0_5f_f2_5f_sum0 = phara_constant2 + phara_shared13;
    accum_code_t phara_y0_5f_f2_5f_sum1 = phara_shared22 - phara_shared34;
    accum_code_t phara_shared17_5f_shift5 = phara_shared17 << 5;
    accum_code_t phara_y0_5f_f2_5f_sum2 = phara_y0_5f_f2_5f_sum0 - phara_shared17_5f_shift5;
    accum_code_t phara_y0_5f_f2_5f_sum3 = phara_y0_5f_f2_5f_sum1 - phara_y0_5f_f2_5f_sum2;
    accum_code_t phara_shared37_5f_shift1 = phara_shared37 << 1;
    accum_code_t phara_y0_5f_f2_5f_sum4 = phara_shared37_5f_shift1 - phara_y0_5f_f2_5f_sum3;
    accum_code_t phara_y0_5f_f3_5f_sum0 = phara_x2 + phara_x6;
    accum_code_t phara_y0_5f_f3_5f_sum1 = phara_constant0 - phara_y0_5f_f3_5f_sum0;
    accum_code_t phara_shared19_5f_shift5 = phara_shared19 << 5;
    accum_code_t phara_y0_5f_f3_5f_sum2 = phara_shared28 - phara_shared19_5f_shift5;
    accum_code_t phara_shared39_5f_shift2 = phara_shared39 << 2;
    accum_code_t phara_y0_5f_f3_5f_sum3 = phara_y0_5f_f3_5f_sum1 + phara_shared39_5f_shift2;
    accum_code_t phara_y0_5f_f3_5f_sum4 = phara_y0_5f_f3_5f_sum2 + phara_y0_5f_f3_5f_sum3;
    accum_code_t phara_y0_5f_f3_5f_sum5 = phara_shared42 - phara_shared37_5f_shift1;
    accum_code_t phara_y0_5f_f3_5f_sum5_5f_shift1 = phara_y0_5f_f3_5f_sum5 << 1;
    accum_code_t phara_y0_5f_f3_5f_sum6 = phara_y0_5f_f3_5f_sum4 - phara_y0_5f_f3_5f_sum5_5f_shift1;
    accum_code_t phara_x1_5f_shift1 = phara_x1 << 1;
    accum_code_t phara_y0_5f_f4_5f_sum0 = phara_constant1 + phara_x1_5f_shift1;
    accum_code_t phara_x5_5f_shift3 = phara_x5 << 3;
    accum_code_t phara_y0_5f_f4_5f_sum1 = phara_x2 - phara_x5_5f_shift3;
    accum_code_t phara_y0_5f_f4_5f_sum2 = phara_y0_5f_f4_5f_sum0 + phara_shared13_5f_shift1;
    accum_code_t phara_y0_5f_f4_5f_sum1_5f_shift2 = phara_y0_5f_f4_5f_sum1 << 2;
    accum_code_t phara_y0_5f_f4_5f_sum3 = phara_shared34 + phara_y0_5f_f4_5f_sum1_5f_shift2;
    accum_code_t phara_y0_5f_f4_5f_sum4 = phara_shared35 + phara_y0_5f_f4_5f_sum2;
    accum_code_t phara_y0_5f_f4_5f_sum5 = phara_y0_5f_f4_5f_sum4 - phara_shared40;
    accum_code_t phara_y0_5f_f4_5f_sum6 = phara_y0_5f_f4_5f_sum5 - phara_y0_5f_f4_5f_sum3;
    accum_code_t phara_constant3 = -1536;
    accum_code_t phara_y0_5f_f5_5f_sum0 = phara_x6 - phara_constant3;
    accum_code_t phara_y0_5f_f5_5f_sum1 = phara_shared19 - phara_y0_5f_f5_5f_sum0;
    accum_code_t phara_shared10_5f_shift1 = phara_shared10 << 1;
    accum_code_t phara_y0_5f_f5_5f_sum2 = phara_shared12 + phara_shared10_5f_shift1;
    accum_code_t phara_shared32_5f_shift2 = phara_shared32 << 2;
    accum_code_t phara_y0_5f_f5_5f_sum3 = phara_shared11 - phara_shared32_5f_shift2;
    accum_code_t phara_y0_5f_f5_5f_sum2_5f_shift1 = phara_y0_5f_f5_5f_sum2 << 1;
    accum_code_t phara_y0_5f_f5_5f_sum4 = phara_y0_5f_f5_5f_sum1 - phara_y0_5f_f5_5f_sum2_5f_shift1;
    accum_code_t phara_y0_5f_f5_5f_sum3_5f_shift2 = phara_y0_5f_f5_5f_sum3 << 2;
    accum_code_t phara_y0_5f_f5_5f_sum5 = phara_y0_5f_f5_5f_sum4 + phara_y0_5f_f5_5f_sum3_5f_shift2;
    accum_code_t phara_shared38_5f_shift3 = phara_shared38 << 3;
    accum_code_t phara_y0_5f_f5_5f_sum6 = phara_y0_5f_f5_5f_sum5 + phara_shared38_5f_shift3;
    accum_code_t phara_y0_5f_f6_5f_sum0 = phara_x0 - phara_constant3;
    accum_code_t phara_x0_5f_shift5 = phara_x0 << 5;
    accum_code_t phara_y0_5f_f6_5f_sum1 = phara_shared22 - phara_x0_5f_shift5;
    accum_code_t phara_shared22_5f_shift4 = phara_shared22 << 4;
    accum_code_t phara_y0_5f_f6_5f_sum2 = phara_y0_5f_f6_5f_sum0 + phara_shared22_5f_shift4;
    accum_code_t phara_shared50_5f_shift4 = phara_shared50 << 4;
    accum_code_t phara_y0_5f_f6_5f_sum3 = phara_shared44 - phara_shared50_5f_shift4;
    accum_code_t phara_y0_5f_f6_5f_sum4 = phara_y0_5f_f6_5f_sum1 - phara_y0_5f_f6_5f_sum2;
    accum_code_t phara_y0_5f_f6_5f_sum5 = phara_y0_5f_f6_5f_sum3 - phara_shared39_5f_shift2;
    accum_code_t phara_y0_5f_f6_5f_sum6 = phara_y0_5f_f6_5f_sum4 - phara_y0_5f_f6_5f_sum5;
    accum_code_t phara_y0_5f_f7_5f_sum0 = phara_constant3 - phara_x1_5f_shift2;
    accum_code_t phara_x3_5f_shift4 = phara_x3 << 4;
    accum_code_t phara_y0_5f_f7_5f_sum1 = phara_shared12 + phara_x3_5f_shift4;
    accum_code_t phara_y0_5f_f7_5f_sum2 = phara_shared19 - phara_y0_5f_f7_5f_sum0;
    accum_code_t phara_y0_5f_f7_5f_sum3 = phara_shared15 - phara_shared23;
    accum_code_t phara_shared12_5f_shift5 = phara_shared12 << 5;
    accum_code_t phara_y0_5f_f7_5f_sum4 = phara_shared43 + phara_shared12_5f_shift5;
    accum_code_t phara_y0_5f_f7_5f_sum5 = phara_y0_5f_f7_5f_sum2 - phara_y0_5f_f7_5f_sum1;
    accum_code_t phara_y0_5f_f7_5f_sum3_5f_shift3 = phara_y0_5f_f7_5f_sum3 << 3;
    accum_code_t phara_y0_5f_f7_5f_sum6 = phara_y0_5f_f7_5f_sum5 - phara_y0_5f_f7_5f_sum3_5f_shift3;
    accum_code_t phara_y0_5f_f7_5f_sum7 = phara_y0_5f_f7_5f_sum4 - phara_y0_5f_f7_5f_sum6;
    accum_code_t phara_constant4 = 512;
    accum_code_t phara_y0_5f_f8_5f_sum0 = phara_x1 + phara_constant4;
    accum_code_t phara_y0_5f_f8_5f_sum1 = phara_x6 - phara_x5_5f_shift1;
    accum_code_t phara_y0_5f_f8_5f_sum2 = phara_shared24 - phara_x3_5f_shift4;
    accum_code_t phara_shared18_5f_shift2 = phara_shared18 << 2;
    accum_code_t phara_y0_5f_f8_5f_sum3 = phara_y0_5f_f8_5f_sum0 - phara_shared18_5f_shift2;
    accum_code_t phara_shared49_5f_shift2 = phara_shared49 << 2;
    accum_code_t phara_y0_5f_f8_5f_sum4 = phara_y0_5f_f8_5f_sum1 + phara_shared49_5f_shift2;
    accum_code_t phara_y0_5f_f8_5f_sum5 = phara_shared34 - phara_y0_5f_f8_5f_sum3;
    accum_code_t phara_y0_5f_f8_5f_sum4_5f_shift2 = phara_y0_5f_f8_5f_sum4 << 2;
    accum_code_t phara_y0_5f_f8_5f_sum6 = phara_y0_5f_f8_5f_sum2 - phara_y0_5f_f8_5f_sum4_5f_shift2;
    accum_code_t phara_y0_5f_f8_5f_sum7 = phara_y0_5f_f8_5f_sum6 - phara_y0_5f_f8_5f_sum5;
    accum_code_t phara_constant5 = -2048;
    accum_code_t phara_y0_5f_f9_5f_sum0 = phara_constant5 + phara_x4_5f_shift1;
    accum_code_t phara_y0_5f_f9_5f_sum1 = phara_shared49 - phara_shared23;
    accum_code_t phara_shared18_5f_shift4 = phara_shared18 << 4;
    accum_code_t phara_y0_5f_f9_5f_sum2 = phara_y0_5f_f9_5f_sum0 - phara_shared18_5f_shift4;
    accum_code_t phara_y0_5f_f9_5f_sum3 = phara_y0_5f_f9_5f_sum1 + phara_shared12_5f_shift5;
    accum_code_t phara_shared28_5f_shift3 = phara_shared28 << 3;
    accum_code_t phara_y0_5f_f9_5f_sum4 = phara_y0_5f_f9_5f_sum2 + phara_shared28_5f_shift3;
    accum_code_t phara_y0_5f_f9_5f_sum5 = phara_y0_5f_f9_5f_sum4 - phara_y0_5f_f9_5f_sum3;
    accum_code_t phara_x0_5f_shift2 = phara_x0 << 2;
    accum_code_t phara_y0_5f_f10_5f_sum0 = phara_constant3 + phara_x0_5f_shift2;
    accum_code_t phara_x6_5f_shift3 = phara_x6 << 3;
    accum_code_t phara_y0_5f_f10_5f_sum1 = phara_shared9 + phara_x6_5f_shift3;
    accum_code_t phara_shared31_5f_shift2 = phara_shared31 << 2;
    accum_code_t phara_y0_5f_f10_5f_sum2 = phara_y0_5f_f10_5f_sum0 + phara_shared31_5f_shift2;
    accum_code_t phara_y0_5f_f10_5f_sum3 = phara_shared15 + phara_shared9_5f_shift1;
    accum_code_t phara_y0_5f_f10_5f_sum4 = phara_shared28 + phara_y0_5f_f10_5f_sum1;
    accum_code_t phara_shared45_5f_shift3 = phara_shared45 << 3;
    accum_code_t phara_y0_5f_f10_5f_sum5 = phara_y0_5f_f10_5f_sum2 + phara_shared45_5f_shift3;
    accum_code_t phara_y0_5f_f10_5f_sum3_5f_shift4 = phara_y0_5f_f10_5f_sum3 << 4;
    accum_code_t phara_y0_5f_f10_5f_sum6 = phara_y0_5f_f10_5f_sum4 + phara_y0_5f_f10_5f_sum3_5f_shift4;
    accum_code_t phara_y0_5f_f10_5f_sum7 = phara_y0_5f_f10_5f_sum5 - phara_y0_5f_f10_5f_sum6;
    accum_code_t phara_y0_5f_f11_5f_sum0 = phara_constant4 - phara_x5_5f_shift1;
    accum_code_t phara_x6_5f_shift2 = phara_x6 << 2;
    accum_code_t phara_y0_5f_f11_5f_sum1 = phara_shared10 - phara_x6_5f_shift2;
    accum_code_t phara_y0_5f_f11_5f_sum2 = phara_shared12 + phara_y0_5f_f11_5f_sum0;
    accum_code_t phara_y0_5f_f11_5f_sum3 = phara_shared18 + phara_shared22;
    accum_code_t phara_y0_5f_f11_5f_sum4 = phara_y0_5f_f11_5f_sum1 - phara_y0_5f_f11_5f_sum2;
    accum_code_t phara_shared17_5f_shift3 = phara_shared17 << 3;
    accum_code_t phara_y0_5f_f11_5f_sum5 = phara_y0_5f_f11_5f_sum3 + phara_shared17_5f_shift3;
    accum_code_t phara_y0_5f_f11_5f_sum5_5f_shift2 = phara_y0_5f_f11_5f_sum5 << 2;
    accum_code_t phara_y0_5f_f11_5f_sum6 = phara_y0_5f_f11_5f_sum4 + phara_y0_5f_f11_5f_sum5_5f_shift2;
    accum_code_t phara_shared38_5f_shift4 = phara_shared38 << 4;
    accum_code_t phara_y0_5f_f11_5f_sum7 = phara_y0_5f_f11_5f_sum6 + phara_shared38_5f_shift4;
    accum_code_t phara_y0_5f_f11_5f_negate = -phara_y0_5f_f11_5f_sum7;
    accum_code_t phara_y1_5f_f0_5f_sum0 = phara_constant0 + phara_x3_5f_shift1;
    accum_code_t phara_x8_5f_shift4 = phara_x8 << 4;
    accum_code_t phara_y1_5f_f0_5f_sum1 = phara_y1_5f_f0_5f_sum0 - phara_x8_5f_shift4;
    accum_code_t phara_shared19_5f_shift2 = phara_shared19 << 2;
    accum_code_t phara_y1_5f_f0_5f_sum2 = phara_shared20 - phara_shared19_5f_shift2;
    accum_code_t phara_shared30_5f_shift2 = phara_shared30 << 2;
    accum_code_t phara_y1_5f_f0_5f_sum3 = phara_y1_5f_f0_5f_sum1 + phara_shared30_5f_shift2;
    accum_code_t phara_y1_5f_f0_5f_sum2_5f_shift2 = phara_y1_5f_f0_5f_sum2 << 2;
    accum_code_t phara_y1_5f_f0_5f_sum4 = phara_y1_5f_f0_5f_sum3 - phara_y1_5f_f0_5f_sum2_5f_shift2;
    accum_code_t phara_y1_5f_f0_5f_sum5 = phara_y1_5f_f0_5f_sum4 - phara_shared47;
    accum_code_t phara_y1_5f_f1_5f_sum0 = phara_x7 - phara_constant1;
    accum_code_t phara_x7_5f_shift3 = phara_x7 << 3;
    accum_code_t phara_y1_5f_f1_5f_sum1 = phara_y1_5f_f1_5f_sum0 + phara_x7_5f_shift3;
    accum_code_t phara_y1_5f_f1_5f_sum2 = phara_shared9 + phara_shared16;
    accum_code_t phara_y1_5f_f1_5f_sum3 = phara_shared21 - phara_y1_5f_f1_5f_sum1;
    accum_code_t phara_y1_5f_f1_5f_sum2_5f_shift2 = phara_y1_5f_f1_5f_sum2 << 2;
    accum_code_t phara_y1_5f_f1_5f_sum4 = phara_shared48 - phara_y1_5f_f1_5f_sum2_5f_shift2;
    accum_code_t phara_y1_5f_f1_5f_sum5 = phara_y1_5f_f1_5f_sum3 + phara_shared17_5f_shift5;
    accum_code_t phara_y1_5f_f1_5f_sum4_5f_shift2 = phara_y1_5f_f1_5f_sum4 << 2;
    accum_code_t phara_y1_5f_f1_5f_sum6 = phara_y1_5f_f1_5f_sum5 - phara_y1_5f_f1_5f_sum4_5f_shift2;
    accum_code_t phara_x2_5f_shift3 = phara_x2 << 3;
    accum_code_t phara_y1_5f_f2_5f_sum0 = phara_constant2 + phara_x2_5f_shift3;
    accum_code_t phara_y1_5f_f2_5f_sum1 = phara_shared14 - phara_y1_5f_f2_5f_sum0;
    accum_code_t phara_shared11_5f_shift2 = phara_shared11 << 2;
    accum_code_t phara_y1_5f_f2_5f_sum2 = phara_shared20 - phara_shared11_5f_shift2;
    accum_code_t phara_shared33_5f_shift1 = phara_shared33 << 1;
    accum_code_t phara_y1_5f_f2_5f_sum3 = phara_shared13 + phara_shared33_5f_shift1;
    accum_code_t phara_y1_5f_f2_5f_sum4 = phara_shared17 - phara_y1_5f_f2_5f_sum1;
    accum_code_t phara_y1_5f_f2_5f_sum3_5f_shift3 = phara_y1_5f_f2_5f_sum3 << 3;
    accum_code_t phara_y1_5f_f2_5f_sum5 = phara_y1_5f_f2_5f_sum2 + phara_y1_5f_f2_5f_sum3_5f_shift3;
    accum_code_t phara_y1_5f_f2_5f_sum5_5f_shift1 = phara_y1_5f_f2_5f_sum5 << 1;
    accum_code_t phara_y1_5f_f2_5f_sum6 = phara_y1_5f_f2_5f_sum4 - phara_y1_5f_f2_5f_sum5_5f_shift1;
    accum_code_t phara_y1_5f_f3_5f_sum0 = phara_x2 - phara_x4;
    accum_code_t phara_y1_5f_f3_5f_sum1 = phara_constant0 + phara_shared20;
    accum_code_t phara_shared14_5f_shift1 = phara_shared14 << 1;
    accum_code_t phara_y1_5f_f3_5f_sum2 = phara_y1_5f_f3_5f_sum0 - phara_shared14_5f_shift1;
    accum_code_t phara_y1_5f_f3_5f_sum3 = phara_shared51 - phara_shared10_5f_shift1;
    accum_code_t phara_y1_5f_f3_5f_sum4 = phara_y1_5f_f3_5f_sum1 + phara_y1_5f_f3_5f_sum2;
    accum_code_t phara_shared36_5f_shift2 = phara_shared36 << 2;
    accum_code_t phara_y1_5f_f3_5f_sum5 = phara_y1_5f_f3_5f_sum3 + phara_shared36_5f_shift2;
    accum_code_t phara_shared40_5f_shift1 = phara_shared40 << 1;
    accum_code_t phara_y1_5f_f3_5f_sum6 = phara_y1_5f_f3_5f_sum4 + phara_shared40_5f_shift1;
    accum_code_t phara_y1_5f_f3_5f_sum5_5f_shift2 = phara_y1_5f_f3_5f_sum5 << 2;
    accum_code_t phara_y1_5f_f3_5f_sum7 = phara_y1_5f_f3_5f_sum6 + phara_y1_5f_f3_5f_sum5_5f_shift2;
    accum_code_t phara_y1_5f_f4_5f_sum0 = phara_constant1 - phara_x2_5f_shift3;
    accum_code_t phara_y1_5f_f4_5f_sum1 = phara_shared19 + phara_shared25;
    accum_code_t phara_y1_5f_f4_5f_sum2 = phara_shared31 + phara_y1_5f_f4_5f_sum0;
    accum_code_t phara_shared25_5f_shift1 = phara_shared25 << 1;
    accum_code_t phara_y1_5f_f4_5f_sum3 = phara_shared32 + phara_shared25_5f_shift1;
    accum_code_t phara_shared16_5f_shift4 = phara_shared16 << 4;
    accum_code_t phara_y1_5f_f4_5f_sum4 = phara_y1_5f_f4_5f_sum1 - phara_shared16_5f_shift4;
    accum_code_t phara_y1_5f_f4_5f_sum3_5f_shift1 = phara_y1_5f_f4_5f_sum3 << 1;
    accum_code_t phara_y1_5f_f4_5f_sum5 = phara_y1_5f_f4_5f_sum2 + phara_y1_5f_f4_5f_sum3_5f_shift1;
    accum_code_t phara_shared17_5f_shift4 = phara_shared17 << 4;
    accum_code_t phara_y1_5f_f4_5f_sum6 = phara_y1_5f_f4_5f_sum5 + phara_shared17_5f_shift4;
    accum_code_t phara_y1_5f_f4_5f_sum7 = phara_y1_5f_f4_5f_sum6 - phara_y1_5f_f4_5f_sum4;
    accum_code_t phara_y1_5f_f5_5f_sum0 = phara_constant3 - phara_x6_5f_shift2;
    accum_code_t phara_y1_5f_f5_5f_sum1 = phara_shared20 + phara_y1_5f_f5_5f_sum0;
    accum_code_t phara_shared33_5f_shift2 = phara_shared33 << 2;
    accum_code_t phara_y1_5f_f5_5f_sum2 = phara_shared20 - phara_shared33_5f_shift2;
    accum_code_t phara_shared13_5f_shift4 = phara_shared13 << 4;
    accum_code_t phara_y1_5f_f5_5f_sum3 = phara_shared30 + phara_shared13_5f_shift4;
    accum_code_t phara_y1_5f_f5_5f_sum2_5f_shift2 = phara_y1_5f_f5_5f_sum2 << 2;
    accum_code_t phara_y1_5f_f5_5f_sum4 = phara_y1_5f_f5_5f_sum1 + phara_y1_5f_f5_5f_sum2_5f_shift2;
    accum_code_t phara_shared27_5f_shift3 = phara_shared27 << 3;
    accum_code_t phara_y1_5f_f5_5f_sum5 = phara_y1_5f_f5_5f_sum3 + phara_shared27_5f_shift3;
    accum_code_t phara_y1_5f_f5_5f_sum6 = phara_y1_5f_f5_5f_sum4 + phara_y1_5f_f5_5f_sum5;
    accum_code_t phara_y1_5f_f6_5f_sum0 = phara_constant3 + phara_x7_5f_shift1;
    accum_code_t phara_y1_5f_f6_5f_sum1 = phara_shared11 - phara_y1_5f_f6_5f_sum0;
    accum_code_t phara_shared15_5f_shift1 = phara_shared15 << 1;
    accum_code_t phara_y1_5f_f6_5f_sum2 = phara_shared10 - phara_shared15_5f_shift1;
    accum_code_t phara_y1_5f_f6_5f_sum3 = phara_shared16 + phara_shared50;
    accum_code_t phara_y1_5f_f6_5f_sum4 = phara_shared48 + phara_y1_5f_f6_5f_sum1;
    accum_code_t phara_y1_5f_f6_5f_sum3_5f_shift1 = phara_y1_5f_f6_5f_sum3 << 1;
    accum_code_t phara_y1_5f_f6_5f_sum5 = phara_y1_5f_f6_5f_sum2 + phara_y1_5f_f6_5f_sum3_5f_shift1;
    accum_code_t phara_y1_5f_f6_5f_sum5_5f_shift3 = phara_y1_5f_f6_5f_sum5 << 3;
    accum_code_t phara_y1_5f_f6_5f_sum6 = phara_y1_5f_f6_5f_sum4 + phara_y1_5f_f6_5f_sum5_5f_shift3;
    accum_code_t phara_y1_5f_f6_5f_negate = -phara_y1_5f_f6_5f_sum6;
    accum_code_t phara_y1_5f_f7_5f_sum0 = phara_constant3 + phara_x6_5f_shift4;
    accum_code_t phara_shared16_5f_shift2 = phara_shared16 << 2;
    accum_code_t phara_y1_5f_f7_5f_sum1 = phara_y1_5f_f7_5f_sum0 + phara_shared16_5f_shift2;
    accum_code_t phara_shared15_5f_shift2 = phara_shared15 << 2;
    accum_code_t phara_y1_5f_f7_5f_sum2 = phara_shared32 + phara_shared15_5f_shift2;
    accum_code_t phara_y1_5f_f7_5f_sum2_5f_shift2 = phara_y1_5f_f7_5f_sum2 << 2;
    accum_code_t phara_y1_5f_f7_5f_sum3 = phara_y1_5f_f7_5f_sum1 + phara_y1_5f_f7_5f_sum2_5f_shift2;
    accum_code_t phara_y1_5f_f7_5f_sum4 = phara_shared52 + phara_shared47;
    accum_code_t phara_y1_5f_f7_5f_sum5 = phara_y1_5f_f7_5f_sum3 - phara_y1_5f_f7_5f_sum4;
    accum_code_t phara_y1_5f_f8_5f_sum0 = phara_x4 - phara_x6;
    accum_code_t phara_y1_5f_f8_5f_sum1 = phara_x7 - phara_constant4;
    accum_code_t phara_y1_5f_f8_5f_sum2 = phara_x4 + phara_x5_5f_shift2;
    accum_code_t phara_y1_5f_f8_5f_sum3 = phara_y1_5f_f8_5f_sum0 - phara_x8_5f_shift4;
    accum_code_t phara_shared25_5f_shift2 = phara_shared25 << 2;
    accum_code_t phara_y1_5f_f8_5f_sum4 = phara_y1_5f_f8_5f_sum1 + phara_shared25_5f_shift2;
    accum_code_t phara_shared31_5f_shift1 = phara_shared31 << 1;
    accum_code_t phara_y1_5f_f8_5f_sum5 = phara_y1_5f_f8_5f_sum2 + phara_shared31_5f_shift1;
    accum_code_t phara_y1_5f_f8_5f_sum6 = phara_shared27 - phara_y1_5f_f8_5f_sum3;
    accum_code_t phara_y1_5f_f8_5f_sum5_5f_shift2 = phara_y1_5f_f8_5f_sum5 << 2;
    accum_code_t phara_y1_5f_f8_5f_sum7 = phara_y1_5f_f8_5f_sum4 + phara_y1_5f_f8_5f_sum5_5f_shift2;
    accum_code_t phara_y1_5f_f8_5f_sum8 = phara_y1_5f_f8_5f_sum6 - phara_y1_5f_f8_5f_sum7;
    accum_code_t phara_y1_5f_f9_5f_sum0 = phara_x3 - phara_x8;
    accum_code_t phara_x4_5f_shift2 = phara_x4 << 2;
    accum_code_t phara_y1_5f_f9_5f_sum1 = phara_constant5 - phara_x4_5f_shift2;
    accum_code_t phara_y1_5f_f9_5f_sum2 = phara_x2 + phara_x7;
    accum_code_t phara_y1_5f_f9_5f_sum3 = phara_y1_5f_f9_5f_sum0 - phara_shared13;
    accum_code_t phara_y1_5f_f9_5f_sum2_5f_shift3 = phara_y1_5f_f9_5f_sum2 << 3;
    accum_code_t phara_y1_5f_f9_5f_sum4 = phara_y1_5f_f9_5f_sum1 + phara_y1_5f_f9_5f_sum2_5f_shift3;
    accum_code_t phara_shared24_5f_shift4 = phara_shared24 << 4;
    accum_code_t phara_y1_5f_f9_5f_sum5 = phara_y1_5f_f9_5f_sum3 + phara_shared24_5f_shift4;
    accum_code_t phara_shared30_5f_shift4 = phara_shared30 << 4;
    accum_code_t phara_y1_5f_f9_5f_sum6 = phara_y1_5f_f9_5f_sum4 + phara_shared30_5f_shift4;
    accum_code_t phara_y1_5f_f9_5f_sum7 = phara_y1_5f_f9_5f_sum6 - phara_y1_5f_f9_5f_sum5;
    accum_code_t phara_y1_5f_f10_5f_sum0 = phara_constant3 - phara_shared51;
    accum_code_t phara_y1_5f_f10_5f_sum1 = phara_shared13 + phara_shared23;
    accum_code_t phara_shared13_5f_shift2 = phara_shared13 << 2;
    accum_code_t phara_y1_5f_f10_5f_sum2 = phara_y1_5f_f10_5f_sum0 + phara_shared13_5f_shift2;
    accum_code_t phara_shared36_5f_shift3 = phara_shared36 << 3;
    accum_code_t phara_y1_5f_f10_5f_sum3 = phara_y1_5f_f10_5f_sum1 - phara_shared36_5f_shift3;
    accum_code_t phara_shared21_5f_shift5 = phara_shared21 << 5;
    accum_code_t phara_y1_5f_f10_5f_sum4 = phara_y1_5f_f10_5f_sum2 - phara_shared21_5f_shift5;
    accum_code_t phara_y1_5f_f10_5f_sum5 = phara_y1_5f_f10_5f_sum4 - phara_y1_5f_f10_5f_sum3;
    accum_code_t phara_y1_5f_f11_5f_sum0 = phara_constant4 - phara_shared16;
    accum_code_t phara_y1_5f_f11_5f_sum1 = phara_shared24 - phara_shared25;
    accum_code_t phara_y1_5f_f11_5f_sum2 = phara_shared10 + phara_shared33;
    accum_code_t phara_y1_5f_f11_5f_sum1_5f_shift2 = phara_y1_5f_f11_5f_sum1 << 2;
    accum_code_t phara_y1_5f_f11_5f_sum3 = phara_y1_5f_f11_5f_sum0 - phara_y1_5f_f11_5f_sum1_5f_shift2;
    accum_code_t phara_y1_5f_f11_5f_sum2_5f_shift1 = phara_y1_5f_f11_5f_sum2 << 1;
    accum_code_t phara_y1_5f_f11_5f_sum4 = phara_shared27 + phara_y1_5f_f11_5f_sum2_5f_shift1;
    accum_code_t phara_y1_5f_f11_5f_sum5 = phara_shared52 - phara_y1_5f_f11_5f_sum3;
    accum_code_t phara_y1_5f_f11_5f_sum4_5f_shift4 = phara_y1_5f_f11_5f_sum4 << 4;
    accum_code_t phara_y1_5f_f11_5f_sum6 = phara_y1_5f_f11_5f_sum5 + phara_y1_5f_f11_5f_sum4_5f_shift4;
    accum_code_t phara_y1_5f_f11_5f_negate = -phara_y1_5f_f11_5f_sum6;
    outputs[0].range(17, 0) =
        phara_y0_5f_f0_5f_sum4.range(17, 0);
    outputs[1].range(17, 0) =
        phara_y0_5f_f1_5f_sum7.range(17, 0);
    outputs[2].range(17, 0) =
        phara_y0_5f_f2_5f_sum4.range(17, 0);
    outputs[3].range(17, 0) =
        phara_y0_5f_f3_5f_sum6.range(17, 0);
    outputs[4].range(17, 0) =
        phara_y0_5f_f4_5f_sum6.range(17, 0);
    outputs[5].range(17, 0) =
        phara_y0_5f_f5_5f_sum6.range(17, 0);
    outputs[6].range(17, 0) =
        phara_y0_5f_f6_5f_sum6.range(17, 0);
    outputs[7].range(17, 0) =
        phara_y0_5f_f7_5f_sum7.range(17, 0);
    outputs[8].range(17, 0) =
        phara_y0_5f_f8_5f_sum7.range(17, 0);
    outputs[9].range(17, 0) =
        phara_y0_5f_f9_5f_sum5.range(17, 0);
    outputs[10].range(17, 0) =
        phara_y0_5f_f10_5f_sum7.range(17, 0);
    outputs[11].range(17, 0) =
        phara_y0_5f_f11_5f_negate.range(17, 0);
    outputs[12].range(17, 0) =
        phara_y1_5f_f0_5f_sum5.range(17, 0);
    outputs[13].range(17, 0) =
        phara_y1_5f_f1_5f_sum6.range(17, 0);
    outputs[14].range(17, 0) =
        phara_y1_5f_f2_5f_sum6.range(17, 0);
    outputs[15].range(17, 0) =
        phara_y1_5f_f3_5f_sum7.range(17, 0);
    outputs[16].range(17, 0) =
        phara_y1_5f_f4_5f_sum7.range(17, 0);
    outputs[17].range(17, 0) =
        phara_y1_5f_f5_5f_sum6.range(17, 0);
    outputs[18].range(17, 0) =
        phara_y1_5f_f6_5f_negate.range(17, 0);
    outputs[19].range(17, 0) =
        phara_y1_5f_f7_5f_sum5.range(17, 0);
    outputs[20].range(17, 0) =
        phara_y1_5f_f8_5f_sum8.range(17, 0);
    outputs[21].range(17, 0) =
        phara_y1_5f_f9_5f_sum7.range(17, 0);
    outputs[22].range(17, 0) =
        phara_y1_5f_f10_5f_sum5.range(17, 0);
    outputs[23].range(17, 0) =
        phara_y1_5f_f11_5f_negate.range(17, 0);
}

template <
    unsigned BUFFER_ROWS,
    class data_T,
    class conv_T,
    class activation_T,
    class res_T,
    typename CONV_CONFIG_T>
void phara_pool_aligned_hybrid_compute(
    typename data_T::value_type row_buffer[BUFFER_ROWS][CONV_CONFIG_T::in_width],
    unsigned supertile_start,
    res_T &output,
    typename CONV_CONFIG_T::weight_t weights[
        CONV_CONFIG_T::filt_height * CONV_CONFIG_T::filt_width *
        CONV_CONFIG_T::n_chan * CONV_CONFIG_T::n_filt],
    typename CONV_CONFIG_T::bias_t biases[CONV_CONFIG_T::n_filt]
) {
    #pragma HLS INLINE
    PRAGMA_DATA_PACK(output)
ComputeAffinePooledWidth:
    for (unsigned column = 0;
         column < CONV_CONFIG_T::out_width;
         column++) {
        #pragma HLS UNROLL
        typename data_T::value_type graph_inputs[9];
        typename conv_T::value_type graph_outputs[24];
        #pragma HLS ARRAY_PARTITION variable=graph_inputs complete
        #pragma HLS ARRAY_PARTITION variable=graph_outputs complete
        for (unsigned row = 0; row < 9; row++) {
            #pragma HLS UNROLL
            graph_inputs[row] =
                row_buffer[(supertile_start + row) % BUFFER_ROWS][column];
        }
        phara_affine_graph<
            typename data_T::value_type,
            typename conv_T::value_type>(graph_inputs, graph_outputs);
        for (unsigned filter = 0;
             filter < CONV_CONFIG_T::n_filt;
             filter++) {
            #pragma HLS UNROLL
            typename activation_T::value_type first_activation =
                graph_outputs[filter] > 0
                    ? (typename activation_T::value_type)graph_outputs[filter]
                    : (typename activation_T::value_type)0;
            typename activation_T::value_type second_activation =
                graph_outputs[CONV_CONFIG_T::n_filt + filter] > 0
                    ? (typename activation_T::value_type)
                        graph_outputs[CONV_CONFIG_T::n_filt + filter]
                    : (typename activation_T::value_type)0;
            output[column * CONV_CONFIG_T::n_filt + filter] =
                first_activation > second_activation
                    ? first_activation
                    : second_activation;
        }
    }
}


template <
    class data_T,
    class conv_T,
    class activation_T,
    class res_T,
    typename CONV_CONFIG_T,
    typename POOL_CONFIG_T>
void phara_pool_aligned_hybrid_p4_cl(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,
    typename CONV_CONFIG_T::weight_t weights[
        CONV_CONFIG_T::filt_height * CONV_CONFIG_T::filt_width *
        CONV_CONFIG_T::n_chan * CONV_CONFIG_T::n_filt],
    typename CONV_CONFIG_T::bias_t biases[CONV_CONFIG_T::n_filt]
) {
    static_assert(CONV_CONFIG_T::n_chan == 1,
                  "PHARA P4 requires one input channel");
    static_assert(CONV_CONFIG_T::filt_height == 5 &&
                  CONV_CONFIG_T::filt_width == 1,
                  "PHARA P4 requires a 5x1 convolution kernel");
    static_assert(CONV_CONFIG_T::stride_height == 3 &&
                  CONV_CONFIG_T::stride_width == 1,
                  "PHARA P4 requires a 3x1 convolution stride");
    static_assert(CONV_CONFIG_T::in_width * 4 == data_T::size,
                  "PHARA P4 input word must contain four rows");
    static_assert(POOL_CONFIG_T::pool_height == 2 &&
                  POOL_CONFIG_T::stride_height == 2 &&
                  POOL_CONFIG_T::pool_width == 1 &&
                  POOL_CONFIG_T::stride_width == 1,
                  "PHARA P4 requires non-overlapping 2x1 pooling");
    static_assert(POOL_CONFIG_T::pool_op == nnet::Max,
                  "PHARA P4 requires MaxPool");
    static_assert(res_T::size == CONV_CONFIG_T::out_width *
                                  CONV_CONFIG_T::n_filt,
                  "PHARA P4 pooled output packing mismatch");

    constexpr unsigned TEMPORAL_PACK = 4;
    constexpr unsigned BUFFER_ROWS = 12;
    constexpr unsigned INPUT_WORDS = CONV_CONFIG_T::in_height / TEMPORAL_PACK;
    constexpr unsigned OUTPUT_WORDS = POOL_CONFIG_T::out_height;
    typename data_T::value_type row_buffer[BUFFER_ROWS][CONV_CONFIG_T::in_width];
    #pragma HLS ARRAY_PARTITION variable=row_buffer complete dim=0
    unsigned next_pool = 0;

ReadP4Words:
    for (unsigned word = 0; word < INPUT_WORDS; word++) {
        #pragma HLS PIPELINE II=1
        data_T input_word = data.read();
        for (unsigned row = 0; row < TEMPORAL_PACK; row++) {
            #pragma HLS UNROLL
            const unsigned absolute_row = word * TEMPORAL_PACK + row;
            const unsigned buffer_row = absolute_row % BUFFER_ROWS;
            for (unsigned column = 0; column < CONV_CONFIG_T::in_width; column++) {
                #pragma HLS UNROLL
                row_buffer[buffer_row][column] =
                    input_word[row * CONV_CONFIG_T::in_width + column];
            }
        }

        const unsigned last_row = word * TEMPORAL_PACK + TEMPORAL_PACK - 1;
        const unsigned required_last_row =
            next_pool * POOL_CONFIG_T::pool_height *
                CONV_CONFIG_T::stride_height +
            (POOL_CONFIG_T::pool_height - 1) *
                CONV_CONFIG_T::stride_height +
            CONV_CONFIG_T::filt_height - 1;
        if (next_pool < OUTPUT_WORDS && required_last_row <= last_row) {
            res_T output;
            const unsigned supertile_start =
                next_pool * POOL_CONFIG_T::pool_height *
                CONV_CONFIG_T::stride_height;
            phara_pool_aligned_hybrid_compute<
                BUFFER_ROWS, data_T, conv_T, activation_T, res_T,
                CONV_CONFIG_T>(
                    row_buffer, supertile_start, output, weights, biases);
            res.write(output);
            next_pool++;
        }
    }
}

template <
    class data_T,
    class conv_T,
    class activation_T,
    class res_T,
    typename CONV_CONFIG_T,
    typename POOL_CONFIG_T>
void phara_pool_aligned_hybrid_p8_cl(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,
    typename CONV_CONFIG_T::weight_t weights[
        CONV_CONFIG_T::filt_height * CONV_CONFIG_T::filt_width *
        CONV_CONFIG_T::n_chan * CONV_CONFIG_T::n_filt],
    typename CONV_CONFIG_T::bias_t biases[CONV_CONFIG_T::n_filt]
) {
    static_assert(CONV_CONFIG_T::n_chan == 1,
                  "PHARA P8 requires one input channel");
    static_assert(CONV_CONFIG_T::filt_height == 5 &&
                  CONV_CONFIG_T::filt_width == 1,
                  "PHARA P8 requires a 5x1 convolution kernel");
    static_assert(CONV_CONFIG_T::stride_height == 3 &&
                  CONV_CONFIG_T::stride_width == 1,
                  "PHARA P8 requires a 3x1 convolution stride");
    static_assert(CONV_CONFIG_T::in_width * 8 == data_T::size,
                  "PHARA P8 input word must contain eight rows");
    static_assert(POOL_CONFIG_T::pool_height == 2 &&
                  POOL_CONFIG_T::stride_height == 2 &&
                  POOL_CONFIG_T::pool_width == 1 &&
                  POOL_CONFIG_T::stride_width == 1,
                  "PHARA P8 requires non-overlapping 2x1 pooling");
    static_assert(POOL_CONFIG_T::pool_op == nnet::Max,
                  "PHARA P8 requires MaxPool");
    static_assert(res_T::size == CONV_CONFIG_T::out_width *
                                  CONV_CONFIG_T::n_filt,
                  "PHARA P8 pooled output packing mismatch");

    constexpr unsigned TEMPORAL_PACK = 8;
    constexpr unsigned BUFFER_ROWS = 16;
    constexpr unsigned OUTPUT_WORDS = POOL_CONFIG_T::out_height;
    typename data_T::value_type row_buffer[BUFFER_ROWS][CONV_CONFIG_T::in_width];
    #pragma HLS ARRAY_PARTITION variable=row_buffer complete dim=0
    unsigned input_words = 0;

ProduceP8Words:
    for (unsigned pool = 0; pool < OUTPUT_WORDS; pool++) {
        #pragma HLS PIPELINE II=1 rewind=false
        const unsigned supertile_start =
            pool * POOL_CONFIG_T::pool_height *
            CONV_CONFIG_T::stride_height;
        const unsigned required_last_row =
            supertile_start +
            (POOL_CONFIG_T::pool_height - 1) *
                CONV_CONFIG_T::stride_height +
            CONV_CONFIG_T::filt_height - 1;
        const unsigned required_words =
            required_last_row / TEMPORAL_PACK + 1;
        if (input_words < required_words) {
            data_T input_word = data.read();
            for (unsigned row = 0; row < TEMPORAL_PACK; row++) {
                #pragma HLS UNROLL
                const unsigned absolute_row =
                    input_words * TEMPORAL_PACK + row;
                const unsigned buffer_row = absolute_row % BUFFER_ROWS;
                for (unsigned column = 0;
                     column < CONV_CONFIG_T::in_width;
                     column++) {
                    #pragma HLS UNROLL
                    row_buffer[buffer_row][column] =
                        input_word[row * CONV_CONFIG_T::in_width + column];
                }
            }
            input_words++;
        }
        res_T output;
        phara_pool_aligned_hybrid_compute<
            BUFFER_ROWS, data_T, conv_T, activation_T, res_T,
            CONV_CONFIG_T>(
                row_buffer, supertile_start, output, weights, biases);
        res.write(output);
    }
}

template <
    class data_T,
    class conv_T,
    class activation_T,
    class res_T,
    typename CONV_CONFIG_T,
    typename POOL_CONFIG_T>
void phara_pool_aligned_hybrid_p8_scheduled_cl(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,
    typename CONV_CONFIG_T::weight_t weights[
        CONV_CONFIG_T::filt_height * CONV_CONFIG_T::filt_width *
        CONV_CONFIG_T::n_chan * CONV_CONFIG_T::n_filt],
    typename CONV_CONFIG_T::bias_t biases[CONV_CONFIG_T::n_filt]
) {
    static_assert(CONV_CONFIG_T::n_chan == 1,
                  "PHARA P8 requires one input channel");
    static_assert(CONV_CONFIG_T::filt_width == 1 &&
                  CONV_CONFIG_T::stride_width == 1,
                  "PHARA P8 requires a temporal convolution");
    static_assert(CONV_CONFIG_T::in_width * 8 == data_T::size,
                  "PHARA P8 input word must contain eight rows");
    static_assert(POOL_CONFIG_T::pool_height == 2 &&
                  POOL_CONFIG_T::stride_height == 2 &&
                  POOL_CONFIG_T::pool_width == 1 &&
                  POOL_CONFIG_T::stride_width == 1,
                  "PHARA P8 requires non-overlapping 2x1 pooling");
    static_assert(POOL_CONFIG_T::pool_op == nnet::Max,
                  "PHARA P8 requires MaxPool");
    static_assert(res_T::size == CONV_CONFIG_T::out_width *
                                  CONV_CONFIG_T::n_filt,
                  "PHARA P8 pooled output packing mismatch");

    constexpr unsigned TEMPORAL_PACK = 8;
    constexpr unsigned BUFFER_ROWS = 16;
    constexpr unsigned INPUT_WORDS = CONV_CONFIG_T::in_height / TEMPORAL_PACK;
    constexpr unsigned OUTPUT_WORDS = POOL_CONFIG_T::out_height;
    constexpr unsigned CYCLES = 63;
    static_assert(BUFFER_ROWS % TEMPORAL_PACK == 0,
                  "PHARA P8 row buffer must hold whole input words");
    typename data_T::value_type row_buffer[BUFFER_ROWS][CONV_CONFIG_T::in_width];
    #pragma HLS ARRAY_PARTITION variable=row_buffer complete dim=0
    unsigned input_words = 0;
    unsigned pool = 0;

ScheduleP8Words:
    for (unsigned cycle = 0; cycle < CYCLES; cycle++) {
        #pragma HLS PIPELINE II=1 rewind=false
        const bool producing = pool < OUTPUT_WORDS;
        const unsigned supertile_start =
            pool * POOL_CONFIG_T::pool_height *
            CONV_CONFIG_T::stride_height;
        const unsigned required_words =
            (supertile_start +
             (POOL_CONFIG_T::pool_height - 1) *
                 CONV_CONFIG_T::stride_height +
             CONV_CONFIG_T::filt_height - 1) / TEMPORAL_PACK + 1;
        if (input_words < INPUT_WORDS &&
            (!producing || input_words < required_words)) {
            data_T input_word = data.read();
            for (unsigned row = 0; row < TEMPORAL_PACK; row++) {
                #pragma HLS UNROLL
                const unsigned absolute_row =
                    input_words * TEMPORAL_PACK + row;
                const unsigned buffer_row = absolute_row % BUFFER_ROWS;
                for (unsigned column = 0;
                     column < CONV_CONFIG_T::in_width;
                     column++) {
                    #pragma HLS UNROLL
                    row_buffer[buffer_row][column] =
                        input_word[row * CONV_CONFIG_T::in_width + column];
                }
            }
            input_words++;
        }
        if (producing && input_words >= required_words) {
            res_T output;
            phara_pool_aligned_hybrid_compute<
                BUFFER_ROWS, data_T, conv_T, activation_T, res_T,
                CONV_CONFIG_T>(
                    row_buffer, supertile_start, output, weights, biases);
            res.write(output);
            pool++;
        }
    }
}


template <class data_T, class res_T, typename CONFIG_T>
void dense_wide_stream(
    hls::stream<data_T> &data,
    hls::stream<res_T> &res,

    typename CONFIG_T::weight_t weights[CONFIG_T::n_in * CONFIG_T::n_out],

    typename CONFIG_T::bias_t biases[CONFIG_T::n_out]
) {
    static_assert(CONFIG_T::n_out == 1, "Aria dense specialization requires one output");
    static_assert(res_T::size == 1, "Aria dense result must contain one value");
    static_assert(CONFIG_T::n_in % data_T::size == 0, "Aria dense input packing mismatch");
    static_assert(data_T::size % 12 == 0,
                  "Aria dense input must contain complete filter groups");

    constexpr unsigned DENSE_PARALLELISM = 4;
    constexpr unsigned WIDTH_LANES = data_T::size / 12;
    constexpr unsigned WORDS = CONFIG_T::n_in / data_T::size;
    constexpr unsigned GROUPS = WIDTH_LANES / DENSE_PARALLELISM;
    static_assert(WIDTH_LANES % DENSE_PARALLELISM == 0,
                  "Aria dense parallelism must divide the width lanes");
    #pragma HLS ARRAY_PARTITION variable=weights complete
    #pragma HLS ARRAY_PARTITION variable=biases complete
    typename CONFIG_T::accum_t accumulator = (typename CONFIG_T::accum_t)biases[0];
    data_T input_word;
    unsigned word = 0;
    unsigned group = 0;
DenseValues:
    for (unsigned i = 0; i < WORDS * GROUPS; i++) {
        #pragma HLS PIPELINE II=1
        if (group == 0) {
            input_word = data.read();
        }
        for (unsigned parallel_group = 0;
             parallel_group < DENSE_PARALLELISM;
             parallel_group++) {
            #pragma HLS UNROLL
            const unsigned width = group * DENSE_PARALLELISM + parallel_group;
            for (unsigned filter = 0; filter < 12; filter++) {
                #pragma HLS UNROLL
                const unsigned data_index = width * 12 + filter;
                const unsigned weight_index = word * data_T::size + data_index;
                accumulator += (typename CONFIG_T::accum_t)CONFIG_T::template product<
                    typename data_T::value_type, typename CONFIG_T::weight_t>::product(
                        input_word[data_index], weights[weight_index]);
            }
        }
        if (group == GROUPS - 1) {
            group = 0;
            word++;
        } else {
            group++;
        }
    }

    res_T output;
    PRAGMA_DATA_PACK(output)
    output[0] = cast<typename data_T::value_type, typename res_T::value_type, CONFIG_T>(accumulator);
    res.write(output);
}

} // namespace nnet

#endif
