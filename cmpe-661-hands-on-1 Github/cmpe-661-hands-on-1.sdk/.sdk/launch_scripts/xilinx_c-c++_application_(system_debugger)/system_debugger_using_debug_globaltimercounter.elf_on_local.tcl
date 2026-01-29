connect -url tcp:127.0.0.1:3121
source C:/School/CMPE-661/cmpe-661-hands-on-1/cmpe-661-hands-on-1.sdk/design_1_wrapper_hw_platform_0/ps7_init.tcl
targets -set -nocase -filter {name =~"APU*" && jtag_cable_name =~ "Digilent Zybo Z7 210351BD23C2A"} -index 0
loadhw -hw C:/School/CMPE-661/cmpe-661-hands-on-1/cmpe-661-hands-on-1.sdk/design_1_wrapper_hw_platform_0/system.hdf -mem-ranges [list {0x40000000 0xbfffffff}]
configparams force-mem-access 1
targets -set -nocase -filter {name =~"APU*" && jtag_cable_name =~ "Digilent Zybo Z7 210351BD23C2A"} -index 0
stop
ps7_init
ps7_post_config
targets -set -nocase -filter {name =~ "ARM*#0" && jtag_cable_name =~ "Digilent Zybo Z7 210351BD23C2A"} -index 0
rst -processor
targets -set -nocase -filter {name =~ "ARM*#0" && jtag_cable_name =~ "Digilent Zybo Z7 210351BD23C2A"} -index 0
dow C:/School/CMPE-661/cmpe-661-hands-on-1/cmpe-661-hands-on-1.sdk/globalTimerCounter/Debug/globalTimerCounter.elf
configparams force-mem-access 0
targets -set -nocase -filter {name =~ "ARM*#0" && jtag_cable_name =~ "Digilent Zybo Z7 210351BD23C2A"} -index 0
con
