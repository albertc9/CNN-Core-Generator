
wire kernel_monitor_reset;
wire kernel_monitor_clock;
wire kernel_monitor_report;
assign kernel_monitor_reset = ~ap_rst_n;
assign kernel_monitor_clock = ap_clk;
assign kernel_monitor_report = 1'b0;
wire [1:0] axis_block_sigs;
wire [10:0] inst_idle_sigs;
wire [7:0] inst_block_sigs;
wire kernel_block;

assign axis_block_sigs[0] = ~convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.waveform_TDATA_blk_n;
assign axis_block_sigs[1] = ~dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.layer17_out_TDATA_blk_n;

assign inst_idle_sigs[0] = convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.ap_idle;
assign inst_block_sigs[0] = (convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.ap_done & ~convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.ap_continue) | ~convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.waveform_quantized_blk_n;
assign inst_idle_sigs[1] = phara_pool_aligned_hybrid_p8_scheduled_cl_U0.ap_idle;
assign inst_block_sigs[1] = (phara_pool_aligned_hybrid_p8_scheduled_cl_U0.ap_done & ~phara_pool_aligned_hybrid_p8_scheduled_cl_U0.ap_continue) | ~phara_pool_aligned_hybrid_p8_scheduled_cl_U0.waveform_quantized_blk_n | ~phara_pool_aligned_hybrid_p8_scheduled_cl_U0.layer5_out_x4_blk_n;
assign inst_idle_sigs[2] = interleaved_conv_array_array_config7_4u_ravel_matrix_conv2d_1_2u_U0.ap_idle;
assign inst_block_sigs[2] = (interleaved_conv_array_array_config7_4u_ravel_matrix_conv2d_1_2u_U0.ap_done & ~interleaved_conv_array_array_config7_4u_ravel_matrix_conv2d_1_2u_U0.ap_continue) | ~interleaved_conv_array_array_config7_4u_ravel_matrix_conv2d_1_2u_U0.layer5_out_x4_blk_n | ~interleaved_conv_array_array_config7_4u_ravel_matrix_conv2d_1_2u_U0.layer7_out_blk_n;
assign inst_idle_sigs[3] = shared_conv_array_array_config19_4u_ravel_matrix_conv2d_2_2u_U0.ap_idle;
assign inst_block_sigs[3] = (shared_conv_array_array_config19_4u_ravel_matrix_conv2d_2_2u_U0.ap_done & ~shared_conv_array_array_config19_4u_ravel_matrix_conv2d_2_2u_U0.ap_continue) | ~shared_conv_array_array_config19_4u_ravel_matrix_conv2d_2_2u_U0.layer7_out_blk_n | ~shared_conv_array_array_config19_4u_ravel_matrix_conv2d_2_2u_U0.layer9_out_blk_n;
assign inst_idle_sigs[4] = finished_pool_array_ap_fixed_4_1_0_2_0_64u_config11_4u_U0.ap_idle;
assign inst_block_sigs[4] = (finished_pool_array_ap_fixed_4_1_0_2_0_64u_config11_4u_U0.ap_done & ~finished_pool_array_ap_fixed_4_1_0_2_0_64u_config11_4u_U0.ap_continue) | ~finished_pool_array_ap_fixed_4_1_0_2_0_64u_config11_4u_U0.layer9_out_blk_n | ~finished_pool_array_ap_fixed_4_1_0_2_0_64u_config11_4u_U0.layer11_out_blk_n;
assign inst_idle_sigs[5] = dense_matrix_short_stream_array_array_config14_w14_ravel_matrix_form_U0.ap_idle;
assign inst_block_sigs[5] = (dense_matrix_short_stream_array_array_config14_w14_ravel_matrix_form_U0.ap_done & ~dense_matrix_short_stream_array_array_config14_w14_ravel_matrix_form_U0.ap_continue) | ~dense_matrix_short_stream_array_array_config14_w14_ravel_matrix_form_U0.grp_dense_matrix_short_stream_Pipeline_DenseMatrix_fu_175.layer11_out_blk_n | ~dense_matrix_short_stream_array_array_config14_w14_ravel_matrix_form_U0.layer14_out_blk_n;
assign inst_idle_sigs[6] = relu_array_ap_fixed_32u_array_ap_fixed_11_6_0_2_0_32u_relu_config15_U0.ap_idle;
assign inst_block_sigs[6] = (relu_array_ap_fixed_32u_array_ap_fixed_11_6_0_2_0_32u_relu_config15_U0.ap_done & ~relu_array_ap_fixed_32u_array_ap_fixed_11_6_0_2_0_32u_relu_config15_U0.ap_continue) | ~relu_array_ap_fixed_32u_array_ap_fixed_11_6_0_2_0_32u_relu_config15_U0.layer14_out_blk_n | ~relu_array_ap_fixed_32u_array_ap_fixed_11_6_0_2_0_32u_relu_config15_U0.layer15_out_blk_n;
assign inst_idle_sigs[7] = dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.ap_idle;
assign inst_block_sigs[7] = (dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.ap_done & ~dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.ap_continue) | ~dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.layer15_out_blk_n;

assign inst_idle_sigs[8] = 1'b0;
assign inst_idle_sigs[9] = convert_input_array_ap_fixed_32u_array_ap_fixed_10_4_0_2_0_32u_32u_U0.ap_idle;
assign inst_idle_sigs[10] = dense_array_ap_fixed_32u_array_ap_fixed_12_8_0_0_0_1u_config17_U0.ap_idle;

cnn_core_hls_deadlock_idx0_monitor cnn_core_hls_deadlock_idx0_monitor_U (
    .clock(kernel_monitor_clock),
    .reset(kernel_monitor_reset),
    .axis_block_sigs(axis_block_sigs),
    .inst_idle_sigs(inst_idle_sigs),
    .inst_block_sigs(inst_block_sigs),
    .block(kernel_block)
);


always @ (kernel_block or kernel_monitor_reset) begin
    if (kernel_block == 1'b1 && kernel_monitor_reset == 1'b0) begin
        find_kernel_block = 1'b1;
    end
    else begin
        find_kernel_block = 1'b0;
    end
end
