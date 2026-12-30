#ifndef RAVEL_DENSE_H_
#define RAVEL_DENSE_H_
#include "ap_int.h"
#include "hls_stream.h"
#include "nnet_mult.h"
namespace ravel {
constexpr unsigned dense_sum_bits(unsigned terms) { return terms < 2 ? 0 : 1 + dense_sum_bits((terms + 1) / 2); }

// Input codes of BITS bits, signed only when a value can be negative.
template<unsigned BITS, bool SIGNED> struct dense_code { typedef ap_uint<BITS> type; };
template<unsigned BITS> struct dense_code<BITS, true> { typedef ap_int<BITS> type; };
// The sum of LANES packed products. The operand of a multiplier is the
// concatenation of PACK weights, stored with the borrow of the field below.
template<class CODE, unsigned X_BITS, unsigned PACK, unsigned WEIGHT_BITS, unsigned SPACING, unsigned LANES>
ap_uint<PACK * SPACING> dense_packed_sum(const CODE values[LANES], const ap_uint<PACK * WEIGHT_BITS> weights[LANES],
                                         const ap_uint<PACK * SPACING> offsets) {
    #pragma HLS INLINE
    constexpr unsigned OPERAND = (PACK - 1) * SPACING + WEIGHT_BITS;
    ap_int<PACK * SPACING + 1> sum = offsets;
    for (unsigned lane = 0; lane < LANES; ++lane) {
        #pragma HLS UNROLL
        ap_int<OPERAND> operand = 0;
        for (unsigned field = 0; field < PACK; ++field) {
            #pragma HLS UNROLL
            const ap_uint<WEIGHT_BITS> bits = weights[lane].range((field + 1) * WEIGHT_BITS - 1, field * WEIGHT_BITS);
            const ap_int<WEIGHT_BITS> weight = bits;
            const ap_int<SPACING> extended = weight;
            const unsigned top = field + 1 == PACK ? OPERAND : (field + 1) * SPACING;
            operand.range(top - 1, field * SPACING) = extended.range(top - 1 - field * SPACING, 0);
        }
        const ap_int<OPERAND + X_BITS + 1> product = operand * values[lane];
        #pragma HLS BIND_OP variable=product op=mul impl=dsp
        sum += product;
    }
    return sum.range(PACK * SPACING - 1, 0);
}

// HLS moves a multiplier with a short input to logic against its binding,
// unless the sum of two is a function of its own. In a free-running pipeline
// such a function needs no logic to hold its result.
template<class CODE, unsigned X_BITS, unsigned PACK, unsigned WEIGHT_BITS, unsigned SPACING, unsigned LANES>
ap_uint<PACK * SPACING> dense_separate_sum(const CODE values[LANES], const ap_uint<PACK * WEIGHT_BITS> weights[LANES],
                                           const ap_uint<PACK * SPACING> offsets) {
    #pragma HLS INLINE off
    #pragma HLS PIPELINE II=1
    #pragma HLS ARRAY_PARTITION variable=values complete
    #pragma HLS ARRAY_PARTITION variable=weights complete
    return dense_packed_sum<CODE, X_BITS, PACK, WEIGHT_BITS, SPACING, LANES>(values, weights, offsets);
}

// One input group meets OUT_LANES outputs per step; PACK of them share a
// multiplier. An offset keeps every field non-negative, so splitting is wiring.
template<class IN, class OUT, class CONFIG, class FORM>
void dense_matrix_short_stream(hls::stream<IN>& input, hls::stream<OUT>& output,
        const ap_uint<FORM::mac_lanes * FORM::weight_bits> packed_weights[FORM::output_lanes][FORM::steps],
        typename CONFIG::bias_t biases[CONFIG::n_out]) {
    constexpr unsigned MAC_LANES = FORM::mac_lanes, OUT_LANES = FORM::output_lanes, STEPS = FORM::steps;
    constexpr unsigned WEIGHT_BITS = FORM::weight_bits, X_BITS = FORM::input_bits, SHIFT = FORM::accumulator_shift;
    typedef typename IN::value_type scalar;
    typedef typename OUT::value_type result;
    typedef typename CONFIG::accum_t accum;
    typedef typename dense_code<FORM::input_bits, FORM::input_signed>::type code;
    static_assert(OUT::size == CONFIG::n_out, "Dense matrix output word must hold every output");
    static_assert(CONFIG::n_in % IN::size == 0, "Dense matrix input packing mismatch");
    static_assert(IN::size % MAC_LANES == 0, "Dense matrix lanes must divide the input word");
    static_assert(CONFIG::n_out % OUT_LANES == 0, "Dense matrix output lanes must divide the outputs");
    constexpr unsigned GROUPS = IN::size / MAC_LANES;
    constexpr unsigned PHASES = CONFIG::n_out / OUT_LANES;
    constexpr unsigned SUM = accum::width;
    static_assert(STEPS == CONFIG::n_in / MAC_LANES * PHASES, "Dense matrix depth mismatch");
    constexpr unsigned PACK = FORM::products_per_multiplier, FIELD = FORM::field_bits, SPACING = FORM::spacing_bits;
    constexpr unsigned LANES = FORM::summed_lanes, BLOCKS = MAC_LANES / LANES;
    static_assert(MAC_LANES % LANES == 0 && OUT_LANES % PACK == 0, "Packed lanes must divide the group and the outputs");
    ap_uint<PACK * SPACING> offsets = 0;
    for (unsigned field = 0; field < PACK; ++field) {
        #pragma HLS UNROLL
        offsets.range((field + 1) * SPACING - 1, field * SPACING) = (ap_uint<SPACING>)FORM::offset;
    }
    // The accumulator wraps and keeps every product bit, so its codes add modulo 2**SUM.
    ap_uint<SUM> accumulators[CONFIG::n_out];
    #pragma HLS ARRAY_PARTITION variable=accumulators complete
    #pragma HLS ARRAY_PARTITION variable=biases complete
    for (unsigned unit = 0; unit < CONFIG::n_out; ++unit) {
        #pragma HLS UNROLL
        const accum bias = (accum)biases[unit];
        const ap_uint<SUM> start = bias.range(SUM - 1, 0);
        accumulators[unit] = start - (ap_uint<SUM>)(((ap_uint<SUM>)FORM::removed) << SHIFT);
    }
    IN input_word;
    unsigned group = 0, phase = 0;
DenseMatrix:
    for (unsigned step = 0; step < STEPS; ++step) {
        #pragma HLS PIPELINE II=1 style=frp
        if (group == 0 && phase == 0) input_word = input.read();
        code values[MAC_LANES];
        #pragma HLS ARRAY_PARTITION variable=values complete
        for (unsigned lane = 0; lane < MAC_LANES; ++lane) {
            #pragma HLS UNROLL
            const scalar value = input_word[group * MAC_LANES + lane];
            const ap_uint<X_BITS> bits = value.range(X_BITS - 1, 0);
            values[lane] = bits;
        }
        for (unsigned bundle = 0; bundle < OUT_LANES / PACK; ++bundle) {
            #pragma HLS UNROLL
            ap_uint<PACK * SPACING> sums[BLOCKS];
            #pragma HLS ARRAY_PARTITION variable=sums complete
            for (unsigned block = 0; block < BLOCKS; ++block) {
                #pragma HLS UNROLL
                code block_values[LANES];
                ap_uint<PACK * WEIGHT_BITS> block_weights[LANES];
                #pragma HLS ARRAY_PARTITION variable=block_values complete
                #pragma HLS ARRAY_PARTITION variable=block_weights complete
                for (unsigned link = 0; link < LANES; ++link) {
                    #pragma HLS UNROLL
                    const unsigned lane = block * LANES + link;
                    block_values[link] = values[lane];
                    for (unsigned field = 0; field < PACK; ++field) {
                        #pragma HLS UNROLL
                        const ap_uint<MAC_LANES * WEIGHT_BITS> word = packed_weights[bundle * PACK + field][step];
                        block_weights[link].range((field + 1) * WEIGHT_BITS - 1, field * WEIGHT_BITS) =
                            word.range((lane + 1) * WEIGHT_BITS - 1, lane * WEIGHT_BITS);
                    }
                }
                sums[block] = dense_separate_sum<code, X_BITS, PACK, WEIGHT_BITS, SPACING, LANES>(block_values, block_weights, offsets);
            }
            for (unsigned field = 0; field < PACK; ++field) {
                #pragma HLS UNROLL
                ap_uint<FIELD + dense_sum_bits(BLOCKS)> partial = 0;
                for (unsigned block = 0; block < BLOCKS; ++block) {
                    #pragma HLS UNROLL
                    const ap_uint<FIELD> part = sums[block].range(field * SPACING + FIELD - 1, field * SPACING);
                    partial += part;
                }
                accumulators[phase * OUT_LANES + bundle * PACK + field] += ((ap_uint<SUM>)partial) << SHIFT;
            }
        }
        if (phase + 1 == PHASES) {
            phase = 0;
            group = group + 1 == GROUPS ? 0 : group + 1;
        } else {
            ++phase;
        }
    }
    OUT outgoing;
    for (unsigned unit = 0; unit < CONFIG::n_out; ++unit) {
        #pragma HLS UNROLL
        accum value = 0;
        value.range(SUM - 1, 0) = accumulators[unit];
        outgoing[unit] = nnet::cast<scalar, result, CONFIG>(value);
    }
    output.write(outgoing);
}
}
#endif
