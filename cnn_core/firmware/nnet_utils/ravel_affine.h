#ifndef RAVEL_AFFINE_H_
#define RAVEL_AFFINE_H_
struct ravel_matrix_conv2d_1 {
template<class SCALAR, class MULT>
static void apply(SCALAR *input, typename MULT::accum_t *output) {
#pragma HLS INLINE
typedef ap_int<17> code_t;
ap_int<9> x0_raw;
x0_raw.range(8, 0) = input[0].range(8, 0);
code_t x0 = x0_raw;
ap_int<9> x1_raw;
x1_raw.range(8, 0) = input[1].range(8, 0);
code_t x1 = x1_raw;
ap_int<9> x2_raw;
x2_raw.range(8, 0) = input[2].range(8, 0);
code_t x2 = x2_raw;
ap_int<9> x3_raw;
x3_raw.range(8, 0) = input[3].range(8, 0);
code_t x3 = x3_raw;
ap_int<9> x4_raw;
x4_raw.range(8, 0) = input[4].range(8, 0);
code_t x4 = x4_raw;
ap_int<9> x5_raw;
x5_raw.range(8, 0) = input[5].range(8, 0);
code_t x5 = x5_raw;
ap_int<9> x6_raw;
x6_raw.range(8, 0) = input[6].range(8, 0);
code_t x6 = x6_raw;
ap_int<9> x7_raw;
x7_raw.range(8, 0) = input[7].range(8, 0);
code_t x7 = x7_raw;
ap_int<9> x8_raw;
x8_raw.range(8, 0) = input[8].range(8, 0);
code_t x8 = x8_raw;
ap_int<9> x9_raw;
x9_raw.range(8, 0) = input[9].range(8, 0);
code_t x9 = x9_raw;
ap_int<9> x10_raw;
x10_raw.range(8, 0) = input[10].range(8, 0);
code_t x10 = x10_raw;
ap_int<9> x11_raw;
x11_raw.range(8, 0) = input[11].range(8, 0);
code_t x11 = x11_raw;
ap_int<9> x12_raw;
x12_raw.range(8, 0) = input[12].range(8, 0);
code_t x12 = x12_raw;
ap_int<9> x13_raw;
x13_raw.range(8, 0) = input[13].range(8, 0);
code_t x13 = x13_raw;
ap_int<9> x14_raw;
x14_raw.range(8, 0) = input[14].range(8, 0);
code_t x14 = x14_raw;
ap_int<9> x15_raw;
x15_raw.range(8, 0) = input[15].range(8, 0);
code_t x15 = x15_raw;
ap_int<9> x16_raw;
x16_raw.range(8, 0) = input[16].range(8, 0);
code_t x16 = x16_raw;
ap_int<9> x17_raw;
x17_raw.range(8, 0) = input[17].range(8, 0);
code_t x17 = x17_raw;
ap_int<9> x18_raw;
x18_raw.range(8, 0) = input[18].range(8, 0);
code_t x18 = x18_raw;
ap_int<9> x19_raw;
x19_raw.range(8, 0) = input[19].range(8, 0);
code_t x19 = x19_raw;
ap_int<9> x20_raw;
x20_raw.range(8, 0) = input[20].range(8, 0);
code_t x20 = x20_raw;
ap_int<9> x21_raw;
x21_raw.range(8, 0) = input[21].range(8, 0);
code_t x21 = x21_raw;
ap_int<9> x22_raw;
x22_raw.range(8, 0) = input[22].range(8, 0);
code_t x22 = x22_raw;
ap_int<9> x23_raw;
x23_raw.range(8, 0) = input[23].range(8, 0);
code_t x23 = x23_raw;
ap_int<9> x24_raw;
x24_raw.range(8, 0) = input[24].range(8, 0);
code_t x24 = x24_raw;
ap_int<9> x25_raw;
x25_raw.range(8, 0) = input[25].range(8, 0);
code_t x25 = x25_raw;
ap_int<9> x26_raw;
x26_raw.range(8, 0) = input[26].range(8, 0);
code_t x26 = x26_raw;
ap_int<9> x27_raw;
x27_raw.range(8, 0) = input[27].range(8, 0);
code_t x27 = x27_raw;
ap_int<9> x28_raw;
x28_raw.range(8, 0) = input[28].range(8, 0);
code_t x28 = x28_raw;
ap_int<9> x29_raw;
x29_raw.range(8, 0) = input[29].range(8, 0);
code_t x29 = x29_raw;
ap_int<9> x30_raw;
x30_raw.range(8, 0) = input[30].range(8, 0);
code_t x30 = x30_raw;
ap_int<9> x31_raw;
x31_raw.range(8, 0) = input[31].range(8, 0);
code_t x31 = x31_raw;
ap_int<9> x32_raw;
x32_raw.range(8, 0) = input[32].range(8, 0);
code_t x32 = x32_raw;
ap_int<9> x33_raw;
x33_raw.range(8, 0) = input[33].range(8, 0);
code_t x33 = x33_raw;
ap_int<9> x34_raw;
x34_raw.range(8, 0) = input[34].range(8, 0);
code_t x34 = x34_raw;
ap_int<9> x35_raw;
x35_raw.range(8, 0) = input[35].range(8, 0);
code_t x35 = x35_raw;
ap_int<9> x36_raw;
x36_raw.range(8, 0) = input[36].range(8, 0);
code_t x36 = x36_raw;
ap_int<9> x37_raw;
x37_raw.range(8, 0) = input[37].range(8, 0);
code_t x37 = x37_raw;
ap_int<9> x38_raw;
x38_raw.range(8, 0) = input[38].range(8, 0);
code_t x38 = x38_raw;
ap_int<9> x39_raw;
x39_raw.range(8, 0) = input[39].range(8, 0);
code_t x39 = x39_raw;
ap_int<9> x40_raw;
x40_raw.range(8, 0) = input[40].range(8, 0);
code_t x40 = x40_raw;
ap_int<9> x41_raw;
x41_raw.range(8, 0) = input[41].range(8, 0);
code_t x41 = x41_raw;
ap_int<9> x42_raw;
x42_raw.range(8, 0) = input[42].range(8, 0);
code_t x42 = x42_raw;
ap_int<9> x43_raw;
x43_raw.range(8, 0) = input[43].range(8, 0);
code_t x43 = x43_raw;
ap_int<9> x44_raw;
x44_raw.range(8, 0) = input[44].range(8, 0);
code_t x44 = x44_raw;
ap_int<9> x45_raw;
x45_raw.range(8, 0) = input[45].range(8, 0);
code_t x45 = x45_raw;
ap_int<9> x46_raw;
x46_raw.range(8, 0) = input[46].range(8, 0);
code_t x46 = x46_raw;
ap_int<9> x47_raw;
x47_raw.range(8, 0) = input[47].range(8, 0);
code_t x47 = x47_raw;
ap_int<9> x48_raw;
x48_raw.range(8, 0) = input[48].range(8, 0);
code_t x48 = x48_raw;
ap_int<9> x49_raw;
x49_raw.range(8, 0) = input[49].range(8, 0);
code_t x49 = x49_raw;
ap_int<9> x50_raw;
x50_raw.range(8, 0) = input[50].range(8, 0);
code_t x50 = x50_raw;
ap_int<9> x51_raw;
x51_raw.range(8, 0) = input[51].range(8, 0);
code_t x51 = x51_raw;
ap_int<9> x52_raw;
x52_raw.range(8, 0) = input[52].range(8, 0);
code_t x52 = x52_raw;
ap_int<9> x53_raw;
x53_raw.range(8, 0) = input[53].range(8, 0);
code_t x53 = x53_raw;
ap_int<9> x54_raw;
x54_raw.range(8, 0) = input[54].range(8, 0);
code_t x54 = x54_raw;
ap_int<9> x55_raw;
x55_raw.range(8, 0) = input[55].range(8, 0);
code_t x55 = x55_raw;
ap_int<9> x56_raw;
x56_raw.range(8, 0) = input[56].range(8, 0);
code_t x56 = x56_raw;
ap_int<9> x57_raw;
x57_raw.range(8, 0) = input[57].range(8, 0);
code_t x57 = x57_raw;
ap_int<9> x58_raw;
x58_raw.range(8, 0) = input[58].range(8, 0);
code_t x58 = x58_raw;
ap_int<9> x59_raw;
x59_raw.range(8, 0) = input[59].range(8, 0);
code_t x59 = x59_raw;
ap_int<9> x60_raw;
x60_raw.range(8, 0) = input[60].range(8, 0);
code_t x60 = x60_raw;
ap_int<9> x61_raw;
x61_raw.range(8, 0) = input[61].range(8, 0);
code_t x61 = x61_raw;
ap_int<9> x62_raw;
x62_raw.range(8, 0) = input[62].range(8, 0);
code_t x62 = x62_raw;
ap_int<9> x63_raw;
x63_raw.range(8, 0) = input[63].range(8, 0);
code_t x63 = x63_raw;
ap_int<9> x64_raw;
x64_raw.range(8, 0) = input[64].range(8, 0);
code_t x64 = x64_raw;
ap_int<9> x65_raw;
x65_raw.range(8, 0) = input[65].range(8, 0);
code_t x65 = x65_raw;
ap_int<9> x66_raw;
x66_raw.range(8, 0) = input[66].range(8, 0);
code_t x66 = x66_raw;
ap_int<9> x67_raw;
x67_raw.range(8, 0) = input[67].range(8, 0);
code_t x67 = x67_raw;
ap_int<9> x68_raw;
x68_raw.range(8, 0) = input[68].range(8, 0);
code_t x68 = x68_raw;
ap_int<9> x69_raw;
x69_raw.range(8, 0) = input[69].range(8, 0);
code_t x69 = x69_raw;
ap_int<9> x70_raw;
x70_raw.range(8, 0) = input[70].range(8, 0);
code_t x70 = x70_raw;
ap_int<9> x71_raw;
x71_raw.range(8, 0) = input[71].range(8, 0);
code_t x71 = x71_raw;
ap_int<9> x72_raw;
x72_raw.range(8, 0) = input[72].range(8, 0);
code_t x72 = x72_raw;
ap_int<9> x73_raw;
x73_raw.range(8, 0) = input[73].range(8, 0);
code_t x73 = x73_raw;
ap_int<9> x74_raw;
x74_raw.range(8, 0) = input[74].range(8, 0);
code_t x74 = x74_raw;
ap_int<9> x75_raw;
x75_raw.range(8, 0) = input[75].range(8, 0);
code_t x75 = x75_raw;
ap_int<9> x76_raw;
x76_raw.range(8, 0) = input[76].range(8, 0);
code_t x76 = x76_raw;
ap_int<9> x77_raw;
x77_raw.range(8, 0) = input[77].range(8, 0);
code_t x77 = x77_raw;
ap_int<9> x78_raw;
x78_raw.range(8, 0) = input[78].range(8, 0);
code_t x78 = x78_raw;
ap_int<9> x79_raw;
x79_raw.range(8, 0) = input[79].range(8, 0);
code_t x79 = x79_raw;
ap_int<9> x80_raw;
x80_raw.range(8, 0) = input[80].range(8, 0);
code_t x80 = x80_raw;
ap_int<9> x81_raw;
x81_raw.range(8, 0) = input[81].range(8, 0);
code_t x81 = x81_raw;
ap_int<9> x82_raw;
x82_raw.range(8, 0) = input[82].range(8, 0);
code_t x82 = x82_raw;
ap_int<9> x83_raw;
x83_raw.range(8, 0) = input[83].range(8, 0);
code_t x83 = x83_raw;
code_t shared84 = x9 + x45;
code_t shared85 = x57 + shared84;
code_t x82_shift1 = x82 << 1;
code_t shared86 = x34 + x82_shift1;
code_t shared87 = x59 - x83;
code_t x12_shift1 = x12 << 1;
code_t shared88 = x60 + x12_shift1;
code_t x73_shift2 = x73 << 2;
code_t shared89 = x61 - x73_shift2;
code_t shared90 = x13 - shared89;
code_t shared91 = x48 + shared88;
code_t shared92 = x33 + shared85;
code_t shared93 = x11 + shared87;
code_t shared94 = x23 + shared93;
code_t x70_shift1 = x70 << 1;
code_t shared95 = shared86 + x70_shift1;
code_t x74_shift1 = x74 << 1;
code_t shared96 = x2 - x74_shift1;
code_t shared96_shift1 = shared96 << 1;
code_t shared97 = x14 - shared96_shift1;
code_t shared98 = x3 - x27;
code_t shared99 = x4 + x52;
code_t shared100 = x76 - shared99;
code_t shared101 = x5 - x17;
code_t shared102 = x29 + x41;
code_t shared102_shift1 = shared102 << 1;
code_t shared103 = x77 + shared102_shift1;
code_t x49_shift1 = x49 << 1;
code_t shared104 = x37 - x49_shift1;
code_t x75_shift1 = x75 << 1;
code_t shared105 = x39 + x75_shift1;
code_t shared105_shift2 = shared105 << 2;
code_t shared106 = x63 + shared105_shift2;
code_t shared107 = x43 + x67;
code_t shared107_shift3 = shared107 << 3;
code_t shared108 = x79 - shared107_shift3;
code_t x18_shift1 = x18 << 1;
code_t shared109 = x54 - x18_shift1;
code_t x40_shift1 = x40 << 1;
code_t shared110 = x64 - x40_shift1;
code_t x8_shift1 = x8 << 1;
code_t shared111 = x68 + x8_shift1;
code_t x21_shift1 = x21 << 1;
code_t shared112 = x69 + x21_shift1;
code_t constant0 = 1536;
code_t x0_shift2 = x0 << 2;
code_t y0_f0_sum0 = constant0 - x0_shift2;
code_t x24_shift1 = x24 << 1;
code_t y0_f0_sum1 = x72 - x24_shift1;
code_t y0_f0_sum2 = x0 - x36;
code_t shared88_shift2 = shared88 << 2;
code_t y0_f0_sum3 = y0_f0_sum0 + shared88_shift2;
code_t y0_f0_sum2_shift3 = y0_f0_sum2 << 3;
code_t y0_f0_sum4 = y0_f0_sum1 - y0_f0_sum2_shift3;
code_t y0_f0_sum5 = shared91 - y0_f0_sum3;
code_t shared91_shift2 = shared91 << 2;
code_t y0_f0_sum6 = y0_f0_sum4 - shared91_shift2;
code_t y0_f0_sum6_shift2 = y0_f0_sum6 << 2;
code_t y0_f0_sum7 = y0_f0_sum6_shift2 - y0_f0_sum5;
code_t constant1 = -1536;
code_t y0_f1_sum0 = x1 - x49;
code_t y0_f1_sum1 = x73 - constant1;
code_t x13_shift4 = x13 << 4;
code_t y0_f1_sum2 = x25 + x13_shift4;
code_t x1_shift1 = x1 << 1;
code_t y0_f1_sum3 = x25 - x1_shift1;
code_t y0_f1_sum4 = y0_f1_sum0 + y0_f1_sum1;
code_t y0_f1_sum5 = shared104 - y0_f1_sum2;
code_t y0_f1_sum6 = shared104 - shared89;
code_t y0_f1_sum3_shift5 = y0_f1_sum3 << 5;
code_t y0_f1_sum7 = shared90 + y0_f1_sum3_shift5;
code_t y0_f1_sum5_shift1 = y0_f1_sum5 << 1;
code_t y0_f1_sum8 = y0_f1_sum4 + y0_f1_sum5_shift1;
code_t y0_f1_sum6_shift2 = y0_f1_sum6 << 2;
code_t y0_f1_sum9 = shared90 - y0_f1_sum6_shift2;
code_t y0_f1_sum10 = y0_f1_sum7 + y0_f1_sum8;
code_t y0_f1_sum9_shift2 = y0_f1_sum9 << 2;
code_t y0_f1_sum11 = y0_f1_sum9_shift2 - y0_f1_sum10;
code_t constant2 = -512;
code_t y0_f2_sum0 = x74 + constant2;
code_t y0_f2_sum1 = x50 + x62;
code_t y0_f2_sum2 = x26 - x62;
code_t y0_f2_sum3 = x14 - x38;
code_t x50_shift5 = x50 << 5;
code_t y0_f2_sum4 = y0_f2_sum0 + x50_shift5;
code_t y0_f2_sum2_shift3 = y0_f2_sum2 << 3;
code_t y0_f2_sum5 = y0_f2_sum1 + y0_f2_sum2_shift3;
code_t y0_f2_sum3_shift5 = y0_f2_sum3 << 5;
code_t y0_f2_sum6 = y0_f2_sum4 + y0_f2_sum3_shift5;
code_t y0_f2_sum7 = shared97 + y0_f2_sum5;
code_t shared97_shift3 = shared97 << 3;
code_t y0_f2_sum8 = y0_f2_sum6 - shared97_shift3;
code_t y0_f2_sum7_shift1 = y0_f2_sum7 << 1;
code_t y0_f2_sum9 = y0_f2_sum8 - y0_f2_sum7_shift1;
code_t constant3 = -1024;
code_t y0_f3_sum0 = x3 + x15;
code_t x27_shift1 = x27 << 1;
code_t y0_f3_sum1 = constant3 - x27_shift1;
code_t x15_shift3 = x15 << 3;
code_t y0_f3_sum2 = x75 + x15_shift3;
code_t x51_shift4 = x51 << 4;
code_t y0_f3_sum3 = y0_f3_sum0 + x51_shift4;
code_t y0_f3_sum2_shift1 = y0_f3_sum2 << 1;
code_t y0_f3_sum4 = y0_f3_sum1 - y0_f3_sum2_shift1;
code_t shared98_shift2 = shared98 << 2;
code_t y0_f3_sum5 = shared98 + shared98_shift2;
code_t y0_f3_sum6 = y0_f3_sum3 - y0_f3_sum4;
code_t y0_f3_sum5_shift2 = y0_f3_sum5 << 2;
code_t y0_f3_sum7 = shared106 + y0_f3_sum5_shift2;
code_t shared106_shift3 = shared106 << 3;
code_t y0_f3_sum8 = y0_f3_sum6 - shared106_shift3;
code_t y0_f3_sum7_shift1 = y0_f3_sum7 << 1;
code_t y0_f3_sum9 = y0_f3_sum8 + y0_f3_sum7_shift1;
code_t y0_f3_negate = -y0_f3_sum9;
code_t x4_shift2 = x4 << 2;
code_t y0_f4_sum0 = constant1 - x4_shift2;
code_t y0_f4_sum1 = x52 + x76;
code_t y0_f4_sum2 = x16 - x28;
code_t y0_f4_sum3 = shared110 + y0_f4_sum0;
code_t y0_f4_sum1_shift1 = y0_f4_sum1 << 1;
code_t y0_f4_sum4 = shared110 + y0_f4_sum1_shift1;
code_t y0_f4_sum2_shift4 = y0_f4_sum2 << 4;
code_t y0_f4_sum5 = shared100 + y0_f4_sum2_shift4;
code_t y0_f4_sum4_shift2 = y0_f4_sum4 << 2;
code_t y0_f4_sum6 = y0_f4_sum3 - y0_f4_sum4_shift2;
code_t shared100_shift5 = shared100 << 5;
code_t y0_f4_sum7 = y0_f4_sum5 - shared100_shift5;
code_t y0_f4_sum8 = y0_f4_sum6 + y0_f4_sum7;
code_t y0_f5_sum0 = x29 + x53;
code_t y0_f5_sum1 = x65 - x77;
code_t x53_shift3 = x53 << 3;
code_t y0_f5_sum2 = constant0 - x53_shift3;
code_t y0_f5_sum3 = x5 + x65;
code_t x17_shift5 = x17 << 5;
code_t y0_f5_sum4 = shared101 + x17_shift5;
code_t y0_f5_sum5 = y0_f5_sum0 + y0_f5_sum1;
code_t shared101_shift2 = shared101 << 2;
code_t y0_f5_sum6 = y0_f5_sum2 - shared101_shift2;
code_t y0_f5_sum3_shift4 = y0_f5_sum3 << 4;
code_t y0_f5_sum7 = y0_f5_sum5 - y0_f5_sum3_shift4;
code_t y0_f5_sum8 = y0_f5_sum6 - y0_f5_sum4;
code_t shared103_shift2 = shared103 << 2;
code_t y0_f5_sum9 = shared103 - shared103_shift2;
code_t y0_f5_sum10 = y0_f5_sum7 + y0_f5_sum8;
code_t y0_f5_sum9_shift2 = y0_f5_sum9 << 2;
code_t y0_f5_sum11 = y0_f5_sum10 + y0_f5_sum9_shift2;
code_t constant4 = 1024;
code_t y0_f6_sum0 = x6 - x18;
code_t x30_shift1 = x30 << 1;
code_t y0_f6_sum1 = constant4 - x30_shift1;
code_t x78_shift1 = x78 << 1;
code_t y0_f6_sum2 = x42 - x78_shift1;
code_t y0_f6_sum3 = x6 + x30;
code_t y0_f6_sum4 = x66 + x78;
code_t y0_f6_sum5 = y0_f6_sum0 - y0_f6_sum1;
code_t y0_f6_sum6 = shared109 - y0_f6_sum2;
code_t y0_f6_sum7 = y0_f6_sum3 - y0_f6_sum4;
code_t shared109_shift4 = shared109 << 4;
code_t y0_f6_sum8 = y0_f6_sum5 - shared109_shift4;
code_t y0_f6_sum7_shift3 = y0_f6_sum7 << 3;
code_t y0_f6_sum9 = y0_f6_sum6 + y0_f6_sum7_shift3;
code_t y0_f6_sum9_shift1 = y0_f6_sum9 << 1;
code_t y0_f6_sum10 = y0_f6_sum8 + y0_f6_sum9_shift1;
code_t y0_f6_negate = -y0_f6_sum10;
code_t y0_f7_sum0 = x7 - x31;
code_t y0_f7_sum1 = x43 - constant0;
code_t y0_f7_sum2 = x55 + x67;
code_t x31_shift1 = x31 << 1;
code_t y0_f7_sum3 = x19 + x31_shift1;
code_t x55_shift1 = x55 << 1;
code_t y0_f7_sum4 = x7 + x55_shift1;
code_t y0_f7_sum5 = y0_f7_sum0 + y0_f7_sum1;
code_t y0_f7_sum3_shift1 = y0_f7_sum3 << 1;
code_t y0_f7_sum6 = y0_f7_sum2 + y0_f7_sum3_shift1;
code_t y0_f7_sum4_shift4 = y0_f7_sum4 << 4;
code_t y0_f7_sum7 = shared108 + y0_f7_sum4_shift4;
code_t y0_f7_sum6_shift1 = y0_f7_sum6 << 1;
code_t y0_f7_sum8 = y0_f7_sum5 - y0_f7_sum6_shift1;
code_t shared108_shift2 = shared108 << 2;
code_t y0_f7_sum9 = y0_f7_sum8 - shared108_shift2;
code_t y0_f7_sum10 = y0_f7_sum7 + y0_f7_sum9;
code_t y0_f7_negate = -y0_f7_sum10;
code_t y0_f8_sum0 = x20 - x32;
code_t x56_shift1 = x56 << 1;
code_t y0_f8_sum1 = constant4 - x56_shift1;
code_t x32_shift1 = x32 << 1;
code_t y0_f8_sum2 = x80 - x32_shift1;
code_t y0_f8_sum3 = x20 - x44;
code_t y0_f8_sum4 = x32 - x56;
code_t y0_f8_sum5 = y0_f8_sum0 + y0_f8_sum1;
code_t y0_f8_sum6 = shared111 - y0_f8_sum2;
code_t y0_f8_sum7 = y0_f8_sum3 + shared111;
code_t y0_f8_sum4_shift4 = y0_f8_sum4 << 4;
code_t y0_f8_sum8 = y0_f8_sum5 - y0_f8_sum4_shift4;
code_t y0_f8_sum7_shift2 = y0_f8_sum7 << 2;
code_t y0_f8_sum9 = y0_f8_sum6 - y0_f8_sum7_shift2;
code_t y0_f8_sum9_shift1 = y0_f8_sum9 << 1;
code_t y0_f8_sum10 = y0_f8_sum8 - y0_f8_sum9_shift1;
code_t y0_f9_sum0 = x33 - constant0;
code_t x81_shift1 = x81 << 1;
code_t y0_f9_sum1 = shared112 - x81_shift1;
code_t shared112_shift4 = shared112 << 4;
code_t y0_f9_sum2 = y0_f9_sum0 + shared112_shift4;
code_t y0_f9_sum3 = y0_f9_sum1 - y0_f9_sum2;
code_t shared85_shift1 = shared85 << 1;
code_t y0_f9_sum4 = y0_f9_sum3 - shared85_shift1;
code_t shared92_shift2 = shared92 << 2;
code_t y0_f9_sum5 = shared92 - shared92_shift2;
code_t y0_f9_sum5_shift3 = y0_f9_sum5 << 3;
code_t y0_f9_sum6 = y0_f9_sum4 + y0_f9_sum5_shift3;
code_t y0_f10_sum0 = x22 - x70;
code_t x10_shift1 = x10 << 1;
code_t y0_f10_sum1 = constant0 + x10_shift1;
code_t y0_f10_sum2 = x46 + x58;
code_t x22_shift4 = x22 << 4;
code_t y0_f10_sum3 = y0_f10_sum0 - x22_shift4;
code_t y0_f10_sum4 = shared86 - y0_f10_sum1;
code_t y0_f10_sum2_shift1 = y0_f10_sum2 << 1;
code_t y0_f10_sum5 = y0_f10_sum3 - y0_f10_sum2_shift1;
code_t shared95_shift2 = shared95 << 2;
code_t y0_f10_sum6 = y0_f10_sum4 + shared95_shift2;
code_t shared95_shift4 = shared95 << 4;
code_t y0_f10_sum7 = y0_f10_sum5 - shared95_shift4;
code_t y0_f10_sum8 = y0_f10_sum7 - y0_f10_sum6;
code_t y0_f11_sum0 = x47 + constant1;
code_t x11_shift1 = x11 << 1;
code_t y0_f11_sum1 = x47 - x11_shift1;
code_t x47_shift1 = x47 << 1;
code_t y0_f11_sum2 = x23 - x47_shift1;
code_t x71_shift4 = x71 << 4;
code_t y0_f11_sum3 = y0_f11_sum0 + x71_shift4;
code_t y0_f11_sum4 = shared87 + y0_f11_sum1;
code_t y0_f11_sum2_shift3 = y0_f11_sum2 << 3;
code_t y0_f11_sum5 = y0_f11_sum3 - y0_f11_sum2_shift3;
code_t y0_f11_sum4_shift2 = y0_f11_sum4 << 2;
code_t y0_f11_sum6 = shared94 + y0_f11_sum4_shift2;
code_t shared94_shift5 = shared94 << 5;
code_t y0_f11_sum7 = y0_f11_sum5 + shared94_shift5;
code_t y0_f11_sum8 = y0_f11_sum7 - y0_f11_sum6;
output[0].range(16, 0) = y0_f0_sum7.range(16, 0);
output[1].range(16, 0) = y0_f1_sum11.range(16, 0);
output[2].range(16, 0) = y0_f2_sum9.range(16, 0);
output[3].range(16, 0) = y0_f3_negate.range(16, 0);
output[4].range(16, 0) = y0_f4_sum8.range(16, 0);
output[5].range(16, 0) = y0_f5_sum11.range(16, 0);
output[6].range(16, 0) = y0_f6_negate.range(16, 0);
output[7].range(16, 0) = y0_f7_negate.range(16, 0);
output[8].range(16, 0) = y0_f8_sum10.range(16, 0);
output[9].range(16, 0) = y0_f9_sum6.range(16, 0);
output[10].range(16, 0) = y0_f10_sum8.range(16, 0);
output[11].range(16, 0) = y0_f11_sum8.range(16, 0);
}
};
struct ravel_matrix_conv2d_2 {
template<class SCALAR, class MULT>
static void apply(SCALAR *input, typename MULT::accum_t *output) {
#pragma HLS INLINE
typedef ap_int<16> code_t;
ap_int<8> x0_raw;
x0_raw.range(7, 0) = input[0].range(7, 0);
code_t x0 = x0_raw;
ap_int<8> x1_raw;
x1_raw.range(7, 0) = input[1].range(7, 0);
code_t x1 = x1_raw;
ap_int<8> x2_raw;
x2_raw.range(7, 0) = input[2].range(7, 0);
code_t x2 = x2_raw;
ap_int<8> x3_raw;
x3_raw.range(7, 0) = input[3].range(7, 0);
code_t x3 = x3_raw;
ap_int<8> x4_raw;
x4_raw.range(7, 0) = input[4].range(7, 0);
code_t x4 = x4_raw;
ap_int<8> x5_raw;
x5_raw.range(7, 0) = input[5].range(7, 0);
code_t x5 = x5_raw;
ap_int<8> x6_raw;
x6_raw.range(7, 0) = input[6].range(7, 0);
code_t x6 = x6_raw;
ap_int<8> x7_raw;
x7_raw.range(7, 0) = input[7].range(7, 0);
code_t x7 = x7_raw;
ap_int<8> x8_raw;
x8_raw.range(7, 0) = input[8].range(7, 0);
code_t x8 = x8_raw;
ap_int<8> x9_raw;
x9_raw.range(7, 0) = input[9].range(7, 0);
code_t x9 = x9_raw;
ap_int<8> x10_raw;
x10_raw.range(7, 0) = input[10].range(7, 0);
code_t x10 = x10_raw;
ap_int<8> x11_raw;
x11_raw.range(7, 0) = input[11].range(7, 0);
code_t x11 = x11_raw;
code_t shared12 = x0 - x3;
code_t x8_shift1 = x8 << 1;
code_t shared13 = x4 - x8_shift1;
code_t shared14 = x5 + x7;
code_t x2_shift1 = x2 << 1;
code_t shared15 = x6 + x2_shift1;
code_t shared16 = x9 + x10;
code_t shared17 = x4 + x8;
code_t shared18 = x1 - x7;
code_t shared19 = x3 + x11;
code_t shared20 = x1 - x11;
code_t x5_shift2 = x5 << 2;
code_t shared21 = x2 - x5_shift2;
code_t shared22 = x0 + shared13;
code_t shared23 = x6 + shared16;
code_t x9_shift2 = x9 << 2;
code_t shared24 = x1 - x9_shift2;
code_t x10_shift1 = x10 << 1;
code_t shared25 = x2 - x10_shift1;
code_t x6_shift1 = x6 << 1;
code_t shared26 = x3 + x6_shift1;
code_t x7_shift1 = x7 << 1;
code_t shared27 = x10 + x7_shift1;
code_t shared28 = x10 - shared22;
code_t shared12_shift2 = shared12 << 2;
code_t shared29 = x0 - shared12_shift2;
code_t x5_shift1 = x5 << 1;
code_t shared30 = x1 + x5_shift1;
code_t shared31 = x2 + x6;
code_t x0_shift1 = x0 << 1;
code_t shared32 = x3 + x0_shift1;
code_t shared33 = x4 - x8;
code_t shared34 = x9 + x5_shift1;
code_t x4_shift2 = x4 << 2;
code_t shared35 = shared15 - x4_shift2;
code_t shared29_shift2 = shared29 << 2;
code_t shared36 = x2 + shared29_shift2;
code_t x8_shift2 = x8 << 2;
code_t shared37 = shared36 - x8_shift2;
code_t shared38 = x5 - shared27;
code_t shared39 = x7 + shared13;
code_t shared40 = x8 - shared15;
code_t shared13_shift1 = shared13 << 1;
code_t shared41 = x10 - shared13_shift1;
code_t shared42 = shared12 + shared13_shift1;
code_t shared25_shift1 = shared25 << 1;
code_t shared43 = shared14 + shared25_shift1;
code_t shared44 = shared15 + shared18;
code_t shared34_shift2 = shared34 << 2;
code_t shared45 = shared19 + shared34_shift2;
code_t shared17_shift1 = shared17 << 1;
code_t shared46 = shared21 + shared17_shift1;
code_t shared47 = shared14 + shared23;
code_t shared18_shift1 = shared18 << 1;
code_t shared48 = shared35 - shared18_shift1;
code_t shared27_shift2 = shared27 << 2;
code_t shared49 = shared28 + shared27_shift2;
code_t shared14_shift1 = shared14 << 1;
code_t shared50 = x1 - shared14_shift1;
code_t shared50_shift1 = shared50 << 1;
code_t shared51 = x7 - shared50_shift1;
code_t shared12_shift1 = shared12 << 1;
code_t shared52 = x6 + shared12_shift1;
code_t shared53 = x11 + shared14;
code_t shared54 = x11 + shared17_shift1;
code_t shared12_shift3 = shared12 << 3;
code_t shared55 = shared32 + shared12_shift3;
code_t shared20_shift4 = shared20 << 4;
code_t shared56 = shared51 - shared20_shift4;
code_t x2_shift3 = x2 << 3;
code_t shared57 = x2 + x2_shift3;
code_t x7_shift3 = x7 << 3;
code_t shared58 = x4 - x7_shift3;
code_t shared59 = x5 + x11;
code_t x11_shift2 = x11 << 2;
code_t shared60 = x7 + x11_shift2;
code_t x1_shift2 = x1 << 2;
code_t shared61 = x9 - x1_shift2;
code_t shared62 = x11 - x11_shift2;
code_t x10_shift3 = x10 << 3;
code_t shared63 = shared24 - x10_shift3;
code_t x2_shift4 = x2 << 4;
code_t shared64 = shared26 + x2_shift4;
code_t constant0 = -1024;
code_t x9_shift1 = x9 << 1;
code_t y0_f0_sum0 = constant0 - x9_shift1;
code_t x3_shift1 = x3 << 1;
code_t y0_f0_sum1 = x2 - x3_shift1;
code_t x6_shift4 = x6 << 4;
code_t y0_f0_sum2 = shared59 + x6_shift4;
code_t y0_f0_sum3 = shared15 - y0_f0_sum0;
code_t y0_f0_sum1_shift3 = y0_f0_sum1 << 3;
code_t y0_f0_sum4 = shared22 + y0_f0_sum1_shift3;
code_t y0_f0_sum5 = y0_f0_sum2 + y0_f0_sum3;
code_t y0_f0_sum6 = shared39 - shared45;
code_t shared38_shift3 = shared38 << 3;
code_t y0_f0_sum7 = y0_f0_sum4 - shared38_shift3;
code_t y0_f0_sum6_shift2 = y0_f0_sum6 << 2;
code_t y0_f0_sum8 = y0_f0_sum5 - y0_f0_sum6_shift2;
code_t y0_f0_sum9 = y0_f0_sum7 + y0_f0_sum8;
code_t y0_f0_negate = -y0_f0_sum9;
code_t constant1 = -128;
code_t y0_f1_sum0 = constant1 - x10_shift3;
code_t y0_f1_sum1 = x3 - x5;
code_t x9_shift4 = x9 << 4;
code_t y0_f1_sum2 = shared19 + x9_shift4;
code_t y0_f1_sum3 = shared24 - shared58;
code_t shared26_shift2 = shared26 << 2;
code_t y0_f1_sum4 = y0_f1_sum0 - shared26_shift2;
code_t y0_f1_sum1_shift4 = y0_f1_sum1 << 4;
code_t y0_f1_sum5 = shared38 + y0_f1_sum1_shift4;
code_t y0_f1_sum6 = y0_f1_sum2 + y0_f1_sum3;
code_t shared40_shift1 = shared40 << 1;
code_t y0_f1_sum7 = y0_f1_sum4 + shared40_shift1;
code_t shared54_shift2 = shared54 << 2;
code_t y0_f1_sum8 = y0_f1_sum5 + shared54_shift2;
code_t y0_f1_sum9 = y0_f1_sum6 - y0_f1_sum7;
code_t y0_f1_sum10 = y0_f1_sum8 - y0_f1_sum9;
code_t constant2 = -640;
code_t y0_f2_sum0 = constant2 - x7_shift3;
code_t y0_f2_sum1 = y0_f2_sum0 + x2_shift4;
code_t shared20_shift2 = shared20 << 2;
code_t y0_f2_sum2 = shared20 + shared20_shift2;
code_t y0_f2_sum3 = shared46 + shared63;
code_t shared55_shift1 = shared55 << 1;
code_t y0_f2_sum4 = y0_f2_sum1 + shared55_shift1;
code_t y0_f2_sum5 = shared46 + y0_f2_sum2;
code_t y0_f2_sum6 = shared47 - y0_f2_sum3;
code_t y0_f2_sum5_shift2 = y0_f2_sum5 << 2;
code_t y0_f2_sum7 = y0_f2_sum4 - y0_f2_sum5_shift2;
code_t y0_f2_sum8 = y0_f2_sum7 - y0_f2_sum6;
code_t shared31_shift3 = shared31 << 3;
code_t y0_f3_sum0 = constant2 - shared31_shift3;
code_t shared16_shift1 = shared16 << 1;
code_t y0_f3_sum1 = shared30 + shared16_shift1;
code_t y0_f3_sum2 = shared44 - shared41;
code_t shared29_shift1 = shared29 << 1;
code_t y0_f3_sum3 = y0_f3_sum0 - shared29_shift1;
code_t y0_f3_sum4 = shared53 + shared41;
code_t y0_f3_sum1_shift3 = y0_f3_sum1 << 3;
code_t y0_f3_sum5 = y0_f3_sum2 - y0_f3_sum1_shift3;
code_t y0_f3_sum4_shift2 = y0_f3_sum4 << 2;
code_t y0_f3_sum6 = y0_f3_sum3 + y0_f3_sum4_shift2;
code_t y0_f3_sum7 = y0_f3_sum5 + y0_f3_sum6;
code_t constant3 = -256;
code_t y0_f4_sum0 = x0 + constant3;
code_t x4_shift1 = x4 << 1;
code_t y0_f4_sum1 = x6 + x4_shift1;
code_t x7_shift5 = x7 << 5;
code_t y0_f4_sum2 = shared17 + x7_shift5;
code_t y0_f4_sum3 = shared30 - y0_f4_sum0;
code_t y0_f4_sum4 = shared25 + shared61;
code_t y0_f4_sum5 = shared12 + y0_f4_sum1;
code_t y0_f4_sum6 = shared23 - y0_f4_sum3;
code_t shared54_shift1 = shared54 << 1;
code_t y0_f4_sum7 = y0_f4_sum2 - shared54_shift1;
code_t y0_f4_sum5_shift1 = y0_f4_sum5 << 1;
code_t y0_f4_sum8 = y0_f4_sum4 + y0_f4_sum5_shift1;
code_t shared43_shift3 = shared43 << 3;
code_t y0_f4_sum9 = y0_f4_sum6 + shared43_shift3;
code_t y0_f4_sum8_shift2 = y0_f4_sum8 << 2;
code_t y0_f4_sum10 = y0_f4_sum7 + y0_f4_sum8_shift2;
code_t y0_f4_sum11 = y0_f4_sum9 - y0_f4_sum10;
code_t constant4 = -768;
code_t x8_shift3 = x8 << 3;
code_t y0_f5_sum0 = constant4 - x8_shift3;
code_t y0_f5_sum1 = shared33 - shared26;
code_t y0_f5_sum2 = shared57 + y0_f5_sum0;
code_t shared32_shift2 = shared32 << 2;
code_t y0_f5_sum3 = y0_f5_sum1 + shared32_shift2;
code_t y0_f5_sum4 = y0_f5_sum2 + y0_f5_sum3;
code_t shared47_shift4 = shared47 << 4;
code_t y0_f5_sum5 = shared56 - shared47_shift4;
code_t y0_f5_sum6 = y0_f5_sum4 + y0_f5_sum5;
code_t constant5 = -384;
code_t y0_f6_sum0 = x5 - x9;
code_t y0_f6_sum1 = constant5 - x4_shift1;
code_t x4_shift4 = x4 << 4;
code_t y0_f6_sum2 = y0_f6_sum0 - x4_shift4;
code_t shared62_shift1 = shared62 << 1;
code_t y0_f6_sum3 = y0_f6_sum1 - shared62_shift1;
code_t y0_f6_sum4 = shared21 + shared18_shift1;
code_t y0_f6_sum5 = shared64 + y0_f6_sum2;
code_t y0_f6_sum4_shift2 = y0_f6_sum4 << 2;
code_t y0_f6_sum6 = y0_f6_sum3 + y0_f6_sum4_shift2;
code_t shared23_shift3 = shared23 << 3;
code_t y0_f6_sum7 = y0_f6_sum5 - shared23_shift3;
code_t y0_f6_sum8 = y0_f6_sum6 - y0_f6_sum7;
code_t y0_f6_sum9 = shared37 + y0_f6_sum8;
code_t constant6 = -1280;
code_t x7_shift2 = x7 << 2;
code_t y0_f7_sum0 = constant6 + x7_shift2;
code_t y0_f7_sum1 = x9 - x8_shift1;
code_t y0_f7_sum2 = shared16 + shared33;
code_t shared19_shift2 = shared19 << 2;
code_t y0_f7_sum3 = y0_f7_sum0 + shared19_shift2;
code_t y0_f7_sum1_shift3 = y0_f7_sum1 << 3;
code_t y0_f7_sum4 = shared53 + y0_f7_sum1_shift3;
code_t y0_f7_sum5 = y0_f7_sum2 - y0_f7_sum3;
code_t y0_f7_sum6 = y0_f7_sum4 - y0_f7_sum5;
code_t shared48_shift3 = shared48 << 3;
code_t y0_f7_sum7 = shared37 - shared48_shift3;
code_t y0_f7_sum8 = y0_f7_sum6 + y0_f7_sum7;
code_t constant7 = 512;
code_t y0_f8_sum0 = x11 + constant7;
code_t y0_f8_sum1 = x5 + x8_shift1;
code_t y0_f8_sum2 = shared25 + y0_f8_sum0;
code_t y0_f8_sum3 = shared12 + shared15;
code_t y0_f8_sum1_shift2 = y0_f8_sum1 << 2;
code_t y0_f8_sum4 = shared24 - y0_f8_sum1_shift2;
code_t y0_f8_sum5 = shared39 + y0_f8_sum2;
code_t y0_f8_sum6 = y0_f8_sum3 + y0_f8_sum4;
code_t y0_f8_sum6_shift1 = y0_f8_sum6 << 1;
code_t y0_f8_sum7 = y0_f8_sum5 - y0_f8_sum6_shift1;
code_t y0_f9_sum0 = constant3 + x3_shift1;
code_t y0_f9_sum1 = x3 - x10;
code_t y0_f9_sum2 = shared16 + shared62;
code_t y0_f9_sum3 = y0_f9_sum0 + shared57;
code_t shared17_shift2 = shared17 << 2;
code_t y0_f9_sum4 = shared33 - shared17_shift2;
code_t y0_f9_sum5 = y0_f9_sum1 + shared34;
code_t y0_f9_sum6 = y0_f9_sum2 - y0_f9_sum3;
code_t y0_f9_sum5_shift2 = y0_f9_sum5 << 2;
code_t y0_f9_sum7 = y0_f9_sum4 + y0_f9_sum5_shift2;
code_t y0_f9_sum7_shift1 = y0_f9_sum7 << 1;
code_t y0_f9_sum8 = y0_f9_sum6 - y0_f9_sum7_shift1;
code_t y0_f9_sum9 = shared56 + y0_f9_sum8;
code_t y0_f9_negate = -y0_f9_sum9;
code_t constant8 = 256;
code_t y0_f10_sum0 = constant8 - x9_shift1;
code_t y0_f10_sum1 = x10 + x8_shift2;
code_t y0_f10_sum2 = shared59 + y0_f10_sum0;
code_t y0_f10_sum1_shift1 = y0_f10_sum1 << 1;
code_t y0_f10_sum3 = shared60 - y0_f10_sum1_shift1;
code_t y0_f10_sum4 = shared40 + shared31_shift3;
code_t y0_f10_sum5 = shared42 + y0_f10_sum2;
code_t y0_f10_sum3_shift1 = y0_f10_sum3 << 1;
code_t y0_f10_sum6 = y0_f10_sum4 - y0_f10_sum3_shift1;
code_t y0_f10_sum7 = y0_f10_sum5 + y0_f10_sum6;
code_t constant9 = -512;
code_t y0_f11_sum0 = x9 + constant9;
code_t y0_f11_sum1 = shared30 - y0_f11_sum0;
code_t shared16_shift2 = shared16 << 2;
code_t y0_f11_sum2 = shared35 + shared16_shift2;
code_t y0_f11_sum3 = y0_f11_sum1 + shared55_shift1;
code_t y0_f11_sum4 = shared28 - y0_f11_sum2;
code_t y0_f11_sum5 = y0_f11_sum3 + shared48_shift3;
code_t y0_f11_sum6 = y0_f11_sum4 + y0_f11_sum5;
code_t y0_f11_negate = -y0_f11_sum6;
code_t x11_shift1 = x11 << 1;
code_t y0_f12_sum0 = constant1 + x11_shift1;
code_t y0_f12_sum1 = shared14 - y0_f12_sum0;
code_t shared19_shift3 = shared19 << 3;
code_t y0_f12_sum2 = shared21 + shared19_shift3;
code_t y0_f12_sum3 = y0_f12_sum1 + shared63;
code_t y0_f12_sum4 = shared42 + y0_f12_sum2;
code_t shared44_shift2 = shared44 << 2;
code_t y0_f12_sum5 = y0_f12_sum3 - shared44_shift2;
code_t y0_f12_sum4_shift1 = y0_f12_sum4 << 1;
code_t y0_f12_sum6 = y0_f12_sum5 + y0_f12_sum4_shift1;
code_t y0_f12_negate = -y0_f12_sum6;
code_t y0_f13_sum0 = constant2 - x8_shift1;
code_t y0_f13_sum1 = shared21 - shared60;
code_t shared61_shift1 = shared61 << 1;
code_t y0_f13_sum2 = y0_f13_sum0 - shared61_shift1;
code_t y0_f13_sum3 = y0_f13_sum1 - shared64;
code_t shared52_shift3 = shared52 << 3;
code_t y0_f13_sum4 = y0_f13_sum2 - shared52_shift3;
code_t y0_f13_sum5 = y0_f13_sum3 - y0_f13_sum4;
code_t shared49_shift2 = shared49 << 2;
code_t y0_f13_sum6 = y0_f13_sum5 + shared49_shift2;
code_t y0_f13_negate = -y0_f13_sum6;
code_t constant10 = 384;
code_t y0_f14_sum0 = x0 + x8;
code_t y0_f14_sum1 = constant10 + x5_shift2;
code_t x6_shift2 = x6 << 2;
code_t y0_f14_sum2 = y0_f14_sum0 + x6_shift2;
code_t shared19_shift1 = shared19 << 1;
code_t y0_f14_sum3 = y0_f14_sum1 - shared19_shift1;
code_t y0_f14_sum4 = shared58 - shared18_shift1;
code_t shared17_shift3 = shared17 << 3;
code_t y0_f14_sum5 = y0_f14_sum2 - shared17_shift3;
code_t y0_f14_sum6 = shared43 - y0_f14_sum3;
code_t y0_f14_sum4_shift1 = y0_f14_sum4 << 1;
code_t y0_f14_sum7 = y0_f14_sum5 - y0_f14_sum4_shift1;
code_t y0_f14_sum8 = y0_f14_sum7 - y0_f14_sum6;
code_t y0_f15_sum0 = constant9 + x8_shift3;
code_t x10_shift4 = x10 << 4;
code_t y0_f15_sum1 = shared31 + x10_shift4;
code_t y0_f15_sum2 = y0_f15_sum0 - shared20_shift4;
code_t y0_f15_sum3 = shared45 + y0_f15_sum1;
code_t shared52_shift2 = shared52 << 2;
code_t y0_f15_sum4 = y0_f15_sum2 + shared52_shift2;
code_t y0_f15_sum5 = y0_f15_sum3 - y0_f15_sum4;
code_t y0_f15_sum6 = shared49 - y0_f15_sum5;
output[0].range(15, 0) = y0_f0_negate.range(15, 0);
output[1].range(15, 0) = y0_f1_sum10.range(15, 0);
output[2].range(15, 0) = y0_f2_sum8.range(15, 0);
output[3].range(15, 0) = y0_f3_sum7.range(15, 0);
output[4].range(15, 0) = y0_f4_sum11.range(15, 0);
output[5].range(15, 0) = y0_f5_sum6.range(15, 0);
output[6].range(15, 0) = y0_f6_sum9.range(15, 0);
output[7].range(15, 0) = y0_f7_sum8.range(15, 0);
output[8].range(15, 0) = y0_f8_sum7.range(15, 0);
output[9].range(15, 0) = y0_f9_negate.range(15, 0);
output[10].range(15, 0) = y0_f10_sum7.range(15, 0);
output[11].range(15, 0) = y0_f11_negate.range(15, 0);
output[12].range(15, 0) = y0_f12_negate.range(15, 0);
output[13].range(15, 0) = y0_f13_negate.range(15, 0);
output[14].range(15, 0) = y0_f14_sum8.range(15, 0);
output[15].range(15, 0) = y0_f15_sum6.range(15, 0);
}
};

namespace ravel {
template<class IN, class OUT, class CONFIG, unsigned POSITIONS, class ARITHMETIC>
void scheduled_affine_conv(hls::stream<IN>& input, hls::stream<OUT>& output) {
    typedef typename IN::value_type scalar;
    typedef convolution_output<CONFIG, typename OUT::value_type> written;
    typedef typename CONFIG::mult_config MULT;
    static scalar history[CONFIG::filt_height][CONFIG::in_width][CONFIG::n_chan];
    #pragma HLS ARRAY_PARTITION variable=history complete dim=0
    unsigned row=0, column=0, phase=0;
AffineWords:
    for (unsigned word=0; word<CONFIG::in_height*CONFIG::in_width/POSITIONS; ++word) {
        #pragma HLS PIPELINE II=1
        IN incoming=input.read();
        scalar window[POSITIONS][CONFIG::filt_height*CONFIG::n_chan];
        #pragma HLS ARRAY_PARTITION variable=window complete dim=0
        for(unsigned position=0; position<POSITIONS; ++position) {
            #pragma HLS UNROLL
            for(unsigned tap=0; tap<CONFIG::filt_height; ++tap) {
                #pragma HLS UNROLL
                for(unsigned channel=0; channel<CONFIG::n_chan; ++channel) {
                    #pragma HLS UNROLL
                    window[position][tap*CONFIG::n_chan+channel] =
                        tap+1==CONFIG::filt_height ? incoming[position*CONFIG::n_chan+channel]
                        : history[tap+1][column+position][channel];
                    history[tap][column+position][channel]=window[position][tap*CONFIG::n_chan+channel];
                }
            }
        }
        if(row+1>=CONFIG::filt_height && phase==0) {
            OUT outgoing;
            #pragma HLS ARRAY_PARTITION variable=outgoing complete dim=0
            for(unsigned position=0; position<POSITIONS; ++position) {
                #pragma HLS UNROLL
                typename MULT::accum_t sums[MULT::n_out];
                #pragma HLS ARRAY_PARTITION variable=sums complete dim=0
                ARITHMETIC::template apply<scalar, MULT>(window[position], sums);
                for(unsigned f=0; f<MULT::n_out; ++f) {
                    #pragma HLS UNROLL
                    outgoing[position*CONFIG::n_filt+f]=written::finish(nnet::cast<scalar, typename written::type, MULT>(sums[f]));
                }
            }
            output.write(outgoing);
        }
        column+=POSITIONS;
        if(column==CONFIG::in_width) {
            column=0;
            ++row;
            if(row>=CONFIG::filt_height)
                phase=phase+1==CONFIG::stride_height ? 0 : phase+1;
        }
    }
}
// A fixed number of position engines processes one accepted word in phases.
// The external word width and order are independent of arithmetic reuse.
template<class IN, class OUT, class CONFIG, unsigned POSITIONS, class ARITHMETIC, unsigned REUSE>
void shared_conv(hls::stream<IN>& input, hls::stream<OUT>& output) {
    static_assert(POSITIONS % REUSE == 0, "Reuse must divide position lanes");
    typedef typename IN::value_type scalar;
    typedef convolution_output<CONFIG, typename OUT::value_type> written;
    typedef typename CONFIG::mult_config MULT;
    const unsigned ENGINES = POSITIONS / REUSE;
    const unsigned STEPS = (CONFIG::in_height + CONFIG::out_height * (REUSE - 1)) * CONFIG::in_width / POSITIONS;
    static scalar history[CONFIG::filt_height][CONFIG::in_width][CONFIG::n_chan];
    scalar window[POSITIONS][CONFIG::filt_height*CONFIG::n_chan];
    OUT outgoing;
    #pragma HLS ARRAY_PARTITION variable=history complete dim=0
    #pragma HLS ARRAY_PARTITION variable=window complete dim=0
    #pragma HLS ARRAY_PARTITION variable=outgoing complete dim=0
    unsigned row=0, column=0, phase=0, reuse_phase=0;
ReusePhases:
    for (unsigned step=0; step<STEPS; ++step) {
        #pragma HLS PIPELINE II=1
        bool ready = row+1>=CONFIG::filt_height && phase==0;
        if (reuse_phase==0) {
            IN incoming=input.read();
            for(unsigned position=0; position<POSITIONS; ++position) {
                #pragma HLS UNROLL
                for(unsigned tap=0; tap<CONFIG::filt_height; ++tap) {
                    #pragma HLS UNROLL
                    for(unsigned channel=0; channel<CONFIG::n_chan; ++channel) {
                        #pragma HLS UNROLL
                        window[position][tap*CONFIG::n_chan+channel] =
                            tap+1==CONFIG::filt_height ? incoming[position*CONFIG::n_chan+channel]
                            : history[tap+1][column+position][channel];
                        history[tap][column+position][channel]=window[position][tap*CONFIG::n_chan+channel];
                    }
                }
            }
        }
        if(ready) {
            for(unsigned engine=0; engine<ENGINES; ++engine) {
                #pragma HLS UNROLL
                typename MULT::accum_t sums[MULT::n_out];
                #pragma HLS ARRAY_PARTITION variable=sums complete dim=0
                unsigned position=reuse_phase*ENGINES+engine;
                ARITHMETIC::template apply<scalar, MULT>(window[position], sums);
                for(unsigned f=0; f<MULT::n_out; ++f) {
                    #pragma HLS UNROLL
                    outgoing[position*CONFIG::n_filt+f]=written::finish(nnet::cast<scalar, typename written::type, MULT>(sums[f]));
                }
            }
            if(reuse_phase+1==REUSE) output.write(outgoing);
        }
        if(!ready || reuse_phase+1==REUSE) {
            reuse_phase=0;
            column+=POSITIONS;
            if(column==CONFIG::in_width) {
                column=0;
                ++row;
                if(row>=CONFIG::filt_height)
                    phase=phase+1==CONFIG::stride_height ? 0 : phase+1;
            }
        } else ++reuse_phase;
    }
}

// A strided convolution completes a window on some of its rows only. Its
// engines finish the positions of that window in the rows that follow: phase p
// reads the kept history p rows later, so no window has to be stored.
template<class IN, class OUT, class CONFIG, unsigned POSITIONS, class ARITHMETIC, unsigned REUSE>
void interleaved_conv(hls::stream<IN>& input, hls::stream<OUT>& output) {
    static_assert(POSITIONS % REUSE == 0 && REUSE > 1 && REUSE <= CONFIG::stride_height, "The phases of a window end before the next one");
    typedef typename IN::value_type scalar;
    typedef convolution_output<CONFIG, typename OUT::value_type> written;
    typedef typename CONFIG::mult_config MULT;
    const unsigned ENGINES = POSITIONS / REUSE;
    const unsigned KERNEL = CONFIG::filt_height;
    const unsigned WORDS = CONFIG::in_width / POSITIONS;
    const unsigned FOLLOWING = CONFIG::in_height - ((CONFIG::out_height - 1) * CONFIG::stride_height + KERNEL);
    const unsigned ROWS = CONFIG::in_height + (REUSE - 1 > FOLLOWING ? REUSE - 1 - FOLLOWING : 0);
    // The last accepted rows, oldest first.
    static scalar history[KERNEL + REUSE - 2][CONFIG::in_width][CONFIG::n_chan];
    typename OUT::value_type finished[WORDS][POSITIONS * CONFIG::n_filt];
    #pragma HLS ARRAY_PARTITION variable=history complete dim=0
    #pragma HLS ARRAY_PARTITION variable=finished complete dim=0
    unsigned row = 0, word = 0, stride = 0, phase = REUSE;
InterleavedRows:
    for (unsigned step = 0; step < ROWS * WORDS; ++step) {
        #pragma HLS PIPELINE II=1
        if (word == 0) {
            const bool complete = row + 1 >= KERNEL && stride == 0;
            if (complete) phase = 0;
            else if (phase < REUSE) ++phase;
            if (row + 1 >= KERNEL) stride = stride + 1 == CONFIG::stride_height ? 0 : stride + 1;
        }
        IN incoming;
        #pragma HLS ARRAY_PARTITION variable=incoming complete dim=0
        if (row < CONFIG::in_height) incoming = input.read();
        const unsigned column = word * POSITIONS;
        scalar window[ENGINES][KERNEL * CONFIG::n_chan];
        #pragma HLS ARRAY_PARTITION variable=window complete dim=0
        for (unsigned engine = 0; engine < ENGINES; ++engine) {
            #pragma HLS UNROLL
            for (unsigned tap = 0; tap < KERNEL; ++tap) {
                #pragma HLS UNROLL
                for (unsigned channel = 0; channel < CONFIG::n_chan; ++channel) {
                    #pragma HLS UNROLL
                    scalar selected = 0;
                    for (unsigned turn = 0; turn < REUSE; ++turn) {
                        #pragma HLS UNROLL
                        const unsigned position = turn * ENGINES + engine;
                        const unsigned age = REUSE - 1 - turn + tap;
                        const scalar value = age == KERNEL + REUSE - 2 ? incoming[position * CONFIG::n_chan + channel]
                            : history[age == KERNEL + REUSE - 2 ? 0 : age][column + position][channel];
                        if (turn == 0 || phase == turn) selected = value;
                    }
                    window[engine][tap * CONFIG::n_chan + channel] = selected;
                }
            }
        }
        OUT outgoing;
        #pragma HLS ARRAY_PARTITION variable=outgoing complete dim=0
        for (unsigned lane = 0; lane < POSITIONS * CONFIG::n_filt; ++lane) {
            #pragma HLS UNROLL
            outgoing[lane] = finished[word][lane];
        }
        for (unsigned engine = 0; engine < ENGINES; ++engine) {
            #pragma HLS UNROLL
            typename MULT::accum_t sums[MULT::n_out];
            #pragma HLS ARRAY_PARTITION variable=sums complete dim=0
            ARITHMETIC::template apply<scalar, MULT>(window[engine], sums);
            for (unsigned f = 0; f < MULT::n_out; ++f) {
                #pragma HLS UNROLL
                const typename OUT::value_type value = written::finish(nnet::cast<scalar, typename written::type, MULT>(sums[f]));
                for (unsigned turn = 0; turn < REUSE; ++turn) {
                    #pragma HLS UNROLL
                    const unsigned lane = (turn * ENGINES + engine) * CONFIG::n_filt + f;
                    if (turn + 1 == REUSE) outgoing[lane] = value;
                    else if (phase == turn) finished[word][lane] = value;
                }
            }
        }
        for (unsigned position = 0; position < POSITIONS; ++position) {
            #pragma HLS UNROLL
            for (unsigned channel = 0; channel < CONFIG::n_chan; ++channel) {
                #pragma HLS UNROLL
                for (unsigned age = 0; age + 1 < KERNEL + REUSE - 2; ++age) {
                    #pragma HLS UNROLL
                    history[age][column + position][channel] = history[age + 1][column + position][channel];
                }
                history[KERNEL + REUSE - 3][column + position][channel] = incoming[position * CONFIG::n_chan + channel];
            }
        }
        if (phase + 1 == REUSE) output.write(outgoing);
        if (word + 1 == WORDS) {
            word = 0;
            ++row;
        } else ++word;
    }
}

}

#endif
