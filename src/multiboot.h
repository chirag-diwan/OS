#ifndef CVAR_MULTIBOOT_H
#define CVAR_MULTIBOOT_H

#include "intdef.h"

typedef struct __attribute__ ((packed)){
  char signature[4];	// must be "VESA" to indicate valid VBE support
  u16 version;			// VBE version; high byte is major version, low byte is minor version
  u32 oem;			// segment:offset pointer to OEM
  u32 capabilities;		// bitfield that describes card capabilities
  u32 video_modes;		// segment:offset pointer to list of supported video modes
  u16 video_memory;		// amount of video memory in 64KB blocks
  u16 software_rev;		// software revision
  u32 vendor;			// segment:offset to card vendor string
  u32 product_name;		// segment:offset to card model name
  u32 product_rev;		// segment:offset pointer to product revision
  char reserved[222];		// reserved for future expansion
  char oem_data[256];		// OEM BIOSes store their strings in this area
} vbe_info_structure;

typedef struct __attribute__((packed)){
  u32 flags;            // Flags indicating which fields are valid
  u32 mem_lower;        // Amount of lower memory (below 1 MB) in KB
  u32 mem_upper;        // Amount of upper memory (above 1 MB) in KB
  u32 boot_device;      // Boot device (BIOS disk device)
  u32 cmdline;          // Pointer to the command line string
  u32 mods_count;       // Number of modules loaded
  u32 mods_addr;        // Pointer to the first module structure
  u32 syms[4];          // Symbol table information (deprecated)
  u32 mmap_length;      // Size of the memory map
  u32 mmap_addr;        // Pointer to the memory map
  u32 drives_length;    // Size of the BIOS drive information
  u32 drives_addr;      // Pointer to the BIOS drive information
  u32 config_table;     // Pointer to the ROM configuration table
  u32 boot_loader_name; // Pointer to the bootloader name string
  u32 apm_table;        // Pointer to the APM (Advanced Power Management) table
  u32 vbe_control_info; // VBE (VESA BIOS Extensions) control information
  u32 vbe_mode_info;    // VBE mode information
  u16 vbe_mode;         // VBE mode number
  u16 vbe_interface_seg; // VBE interface segment
  u16 vbe_interface_off; // VBE interface offset
  u16 vbe_interface_len; // VBE interface length
  u64 framebuffer_addr;
  u32 framebuffer_pitch;
  u32 framebuffer_width;
  u32 framebuffer_height;
  u8  framebuffer_bpp;
  u8  framebuffer_type;
}multiboot_info;

#define	TYPE_AVAILABLE_RAM    1
#define	TYPE_RESERVED         2
#define	TYPE_ACPI_RECLAIMABLE 3
#define	TYPE_ACPI_NVS         4
#define	TYPE_BAD_RAM          5

typedef struct __attribute__ ((packed)){
  u32	size;
  u64	base_addr;
  u64	length;
  u32	type;
} multiboot_mmap_struct;

multiboot_mmap_struct* get_memory_maps(multiboot_info* mb_info);
void get_available_memory_map(multiboot_info* info , u64* base_out , u64* size_out);

#endif
