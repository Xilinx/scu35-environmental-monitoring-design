# Script to check IP versions in Vivado 2025.2
# Run with: vivado -mode batch -source check_ip_versions.tcl

puts "=============================================="
puts "IP Version Check for Vivado 2025.2"
puts "=============================================="

# Create temporary in-memory project to access IP catalog
create_project -in_memory -part xcsu35p-sbvb625-2-e

puts "Part: xcsu35p-sbvb625-2-e"
puts "Vivado version: [version -short]"

# List of IPs used in the design (from pl_design.tcl)
set design_ips {
    {xilinx.com:ip:axi_gpio           2.0}
    {xilinx.com:ip:axi_intc           4.1}
    {xilinx.com:ip:mdm_riscv          1.0}
    {xilinx.com:ip:clk_wiz            6.0}
    {xilinx.com:ip:proc_sys_reset     5.0}
    {xilinx.com:ip:axi_uartlite       2.0}
    {xilinx.com:ip:microblaze_riscv   1.0}
    {xilinx.com:ip:ila                6.2}
    {xilinx.com:ip:smartconnect       1.0}
    {xilinx.com:ip:axi_quad_spi       3.2}
    {xilinx.com:ip:lmb_v10            3.0}
    {xilinx.com:ip:lmb_bram_if_cntlr  4.0}
    {xilinx.com:ip:blk_mem_gen        8.4}
}

# Digilent IPs (from custom ip_repo)
set digilent_ips {
    {digilentinc.com:IP:PmodHYGRO     1.0}
    {digilentinc.com:IP:PmodRTCC      1.0}
    {digilentinc.com:IP:PmodTC1       1.0}
    {digilentinc.com:IP:PmodALS       1.0}
}

puts "\n--- Xilinx IP Catalog Versions ---\n"
puts [format "%-40s %-15s %-15s %s" "IP Name" "Design Ver" "Latest Ver" "Status"]
puts [string repeat "-" 85]

foreach ip_entry $design_ips {
    set ip_vlnv [lindex $ip_entry 0]
    set design_ver [lindex $ip_entry 1]
    
    # Extract vendor:library:name pattern
    set parts [split $ip_vlnv ":"]
    set vendor [lindex $parts 0]
    set library [lindex $parts 1]
    set name [lindex $parts 2]
    
    # Query for all versions of this IP
    set search_pattern "${vendor}:${library}:${name}:*"
    set found_ips [get_ipdefs -filter "VLNV =~ $search_pattern" -quiet]
    
    if {[llength $found_ips] > 0} {
        # Get the latest version (last in sorted list)
        set latest_ip [lindex $found_ips end]
        set latest_ver [get_property VERSION [get_ipdefs $latest_ip]]
        
        if {$latest_ver != $design_ver} {
            set status "UPDATE AVAILABLE"
        } else {
            set status "OK"
        }
        puts [format "%-40s %-15s %-15s %s" $name $design_ver $latest_ver $status]
    } else {
        puts [format "%-40s %-15s %-15s %s" $name $design_ver "NOT FOUND" "CHECK"]
    }
}

puts "\n--- Digilent Custom IPs (from ip_repo) ---\n"
puts "Note: These are custom IPs and must be loaded from ip_repo directory"
foreach ip_entry $digilent_ips {
    set ip_vlnv [lindex $ip_entry 0]
    set design_ver [lindex $ip_entry 1]
    puts "  $ip_vlnv:$design_ver"
}

puts "\n=============================================="
puts "Script complete"
puts "=============================================="
