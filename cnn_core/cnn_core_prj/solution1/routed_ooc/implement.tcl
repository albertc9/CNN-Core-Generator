set_param general.maxThreads 8
set rtl ../impl/verilog
foreach f [glob $rtl/*.dat] { file copy -force $f . }
read_verilog [glob $rtl/*.v]
synth_design -mode out_of_context -top cnn_core -part xcku5p-ffvb676-2-e
create_clock -period 5.000 [get_ports ap_clk]
opt_design
place_design
phys_opt_design
route_design
report_route_status -file route_status.rpt
report_timing_summary -file timing.rpt
report_utilization -file utilization.rpt
report_utilization -hierarchical -file utilization_hierarchical.rpt
write_checkpoint -force routed.dcp
exit
