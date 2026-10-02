#include "cpuid.h"

u8 get_clflush_linesize(FeatureRegs regs){
  u8 line_size = (regs.ebx >> 8) & (u32)0xff;
  return line_size;
}

u8 is_sse3_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(0)) != 0;
}

u8 is_pclmulqdq_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(1)) != 0;
}

u8 is_dtes64_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(2)) != 0;
}

u8 is_monitor_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(3)) != 0;
}

u8 is_ds_cpl_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(4)) != 0;
}

u8 is_vmx_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(5)) != 0;
}

u8 is_smx_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(6)) != 0;
}

u8 is_eist_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(7)) != 0;
}

u8 is_tm2_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(8)) != 0;
}

u8 is_ssse3_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(9)) != 0;
}

u8 is_cnxt_id_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(10)) != 0;
}

u8 is_sdbg_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(11)) != 0;
}

u8 is_fma_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(12)) != 0;
}

u8 is_cmpxchg16b_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(13)) != 0;
}

u8 is_xtpr_update_control_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(14)) != 0;
}

u8 is_pdcm_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(15)) != 0;
}

u8 is_pcid_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(17)) != 0;
}

u8 is_dca_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(18)) != 0;
}

u8 is_sse4_1_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(19)) != 0;
}

u8 is_sse4_2_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(20)) != 0;
}

u8 is_x2apic_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(21)) != 0;
}

u8 is_movbe_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(22)) != 0;
}

u8 is_popcnt_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(23)) != 0;
}

u8 is_tsc_deadline_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(24)) != 0;
}

u8 is_aesni_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(25)) != 0;
}

u8 is_xsave_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(26)) != 0;
}

u8 is_osxsave_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(27)) != 0;
}

u8 is_avx_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(28)) != 0;
}

u8 is_f16c_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(29)) != 0;
}

u8 is_rdrand_supported(FeatureRegs regs)
{
  return (regs.ecx & CPUID_ECX_BIT(30)) != 0;
}

//

u8 is_fpu_supported(FeatureRegs regs)
{
    return (regs.edx >> 0) & 1;
}

u8 is_vme_supported(FeatureRegs regs)
{
    return (regs.edx >> 1) & 1;
}

u8 is_de_supported(FeatureRegs regs)
{
    return (regs.edx >> 2) & 1;
}

u8 is_pse_supported(FeatureRegs regs)
{
    return (regs.edx >> 3) & 1;
}

u8 is_tsc_supported(FeatureRegs regs)
{
    return (regs.edx >> 4) & 1;
}

u8 is_msr_supported(FeatureRegs regs)
{
    return (regs.edx >> 5) & 1;
}

u8 is_pae_supported(FeatureRegs regs)
{
    return (regs.edx >> 6) & 1;
}

u8 is_mce_supported(FeatureRegs regs)
{
    return (regs.edx >> 7) & 1;
}

u8 is_cx8_supported(FeatureRegs regs)
{
    return (regs.edx >> 8) & 1;
}

u8 is_apic_supported(FeatureRegs regs)
{
    return (regs.edx >> 9) & 1;
}

/* Bit 10 is reserved */

u8 is_sep_supported(FeatureRegs regs)
{
    return (regs.edx >> 11) & 1;
}

u8 is_mtrr_supported(FeatureRegs regs)
{
    return (regs.edx >> 12) & 1;
}

u8 is_pge_supported(FeatureRegs regs)
{
    return (regs.edx >> 13) & 1;
}

u8 is_mca_supported(FeatureRegs regs)
{
    return (regs.edx >> 14) & 1;
}

u8 is_cmov_supported(FeatureRegs regs)
{
    return (regs.edx >> 15) & 1;
}

u8 is_pat_supported(FeatureRegs regs)
{
    return (regs.edx >> 16) & 1;
}

u8 is_pse36_supported(FeatureRegs regs)
{
    return (regs.edx >> 17) & 1;
}

u8 is_psn_supported(FeatureRegs regs)
{
    return (regs.edx >> 18) & 1;
}

u8 is_clflush_supported(FeatureRegs regs)
{
    return (regs.edx >> 19) & 1;
}

/* Bit 20 is reserved */

u8 is_ds_supported(FeatureRegs regs)
{
    return (regs.edx >> 21) & 1;
}

u8 is_acpi_supported(FeatureRegs regs)
{
    return (regs.edx >> 22) & 1;
}

u8 is_mmx_supported(FeatureRegs regs)
{
    return (regs.edx >> 23) & 1;
}

u8 is_fxsr_supported(FeatureRegs regs)
{
    return (regs.edx >> 24) & 1;
}

u8 is_sse_supported(FeatureRegs regs)
{
    return (regs.edx >> 25) & 1;
}

u8 is_sse2_supported(FeatureRegs regs)
{
    return (regs.edx >> 26) & 1;
}

u8 is_ss_supported(FeatureRegs regs)
{
    return (regs.edx >> 27) & 1;
}

u8 is_htt_supported(FeatureRegs regs)
{
    return (regs.edx >> 28) & 1;
}

u8 is_tm_supported(FeatureRegs regs)
{
    return (regs.edx >> 29) & 1;
}

/* Bit 30 is reserved */

u8 is_pbe_supported(FeatureRegs regs)
{
    return (regs.edx >> 31) & 1;
}

