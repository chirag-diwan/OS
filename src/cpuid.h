#ifndef CVAR_CPUID_H
#define CVAR_CPUID_H

#include "intdef.h"

typedef struct{
  u32 eax;
  u32 ebx;
  u32 ecx;
  u32 edx;
} FeatureRegs;

#define CPUID_ECX_BIT(bit) (1u << (bit))

extern u64 get_features(FeatureRegs*);

u8 get_clflush_linesize(FeatureRegs regs);

u8 is_sse3_supported(FeatureRegs regs);
u8 is_pclmulqdq_supported(FeatureRegs regs);
u8 is_dtes64_supported(FeatureRegs regs);
u8 is_monitor_supported(FeatureRegs regs);
u8 is_ds_cpl_supported(FeatureRegs regs);
u8 is_vmx_supported(FeatureRegs regs);
u8 is_smx_supported(FeatureRegs regs);
u8 is_eist_supported(FeatureRegs regs);
u8 is_tm2_supported(FeatureRegs regs);
u8 is_ssse3_supported(FeatureRegs regs);
u8 is_cnxt_id_supported(FeatureRegs regs);
u8 is_sdbg_supported(FeatureRegs regs);
u8 is_fma_supported(FeatureRegs regs);
u8 is_cmpxchg16b_supported(FeatureRegs regs);
u8 is_xtpr_update_control_supported(FeatureRegs regs);
u8 is_pdcm_supported(FeatureRegs regs);
u8 is_pcid_supported(FeatureRegs regs);
u8 is_dca_supported(FeatureRegs regs);
u8 is_sse4_1_supported(FeatureRegs regs);
u8 is_sse4_2_supported(FeatureRegs regs);
u8 is_x2apic_supported(FeatureRegs regs);
u8 is_movbe_supported(FeatureRegs regs);
u8 is_popcnt_supported(FeatureRegs regs);
u8 is_tsc_deadline_supported(FeatureRegs regs);
u8 is_aesni_supported(FeatureRegs regs);
u8 is_xsave_supported(FeatureRegs regs);
u8 is_osxsave_supported(FeatureRegs regs);
u8 is_avx_supported(FeatureRegs regs);
u8 is_f16c_supported(FeatureRegs regs);
u8 is_rdrand_supported(FeatureRegs regs);

u8 is_fpu_supported(FeatureRegs regs);
u8 is_vme_supported(FeatureRegs regs);
u8 is_de_supported(FeatureRegs regs);
u8 is_pse_supported(FeatureRegs regs);
u8 is_tsc_supported(FeatureRegs regs);
u8 is_msr_supported(FeatureRegs regs);
u8 is_pae_supported(FeatureRegs regs);
u8 is_mce_supported(FeatureRegs regs);
u8 is_cx8_supported(FeatureRegs regs);
u8 is_apic_supported(FeatureRegs regs);
u8 is_sep_supported(FeatureRegs regs);
u8 is_mtrr_supported(FeatureRegs regs);
u8 is_pge_supported(FeatureRegs regs);
u8 is_mca_supported(FeatureRegs regs);
u8 is_cmov_supported(FeatureRegs regs);
u8 is_pat_supported(FeatureRegs regs);
u8 is_pse36_supported(FeatureRegs regs);
u8 is_psn_supported(FeatureRegs regs);
u8 is_clflush_supported(FeatureRegs regs);
u8 is_ds_supported(FeatureRegs regs);
u8 is_acpi_supported(FeatureRegs regs);
u8 is_mmx_supported(FeatureRegs regs);
u8 is_fxsr_supported(FeatureRegs regs);
u8 is_sse_supported(FeatureRegs regs);
u8 is_sse2_supported(FeatureRegs regs);
u8 is_ss_supported(FeatureRegs regs);
u8 is_htt_supported(FeatureRegs regs);
u8 is_tm_supported(FeatureRegs regs);
u8 is_pbe_supported(FeatureRegs regs);

#endif
