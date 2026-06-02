/* THIS FILE IS GENERATED.  -*- buffer-read-only: t -*- vi:set ro:
  Original: m6809.xml */

#include "osabi.h"
#include "target-descriptions.h"

const struct target_desc *tdesc_m6809;
static void
initialize_tdesc_m6809 (void)
{
  target_desc_up result = allocate_target_description ();
  set_tdesc_architecture (result.get (), bfd_scan_arch ("m6809"));

  struct tdesc_feature *feature;

  feature = tdesc_create_feature (result.get (), "org.gnu.gdb.m6809.core");
  tdesc_type_with_fields *type_with_fields;
  type_with_fields = tdesc_create_flags (feature, "cc_flags", 1);
  tdesc_add_flag (type_with_fields, 0, "C");
  tdesc_add_flag (type_with_fields, 1, "V");
  tdesc_add_flag (type_with_fields, 2, "Z");
  tdesc_add_flag (type_with_fields, 3, "N");
  tdesc_add_flag (type_with_fields, 4, "I");
  tdesc_add_flag (type_with_fields, 5, "H");
  tdesc_add_flag (type_with_fields, 6, "F");
  tdesc_add_flag (type_with_fields, 7, "E");

  tdesc_create_reg (feature, "cc", 0, 1, NULL, 8, "cc_flags");
  tdesc_create_reg (feature, "a", 1, 1, NULL, 8, "uint8");
  tdesc_create_reg (feature, "b", 2, 1, NULL, 8, "uint8");
  tdesc_create_reg (feature, "dp", 3, 1, NULL, 8, "uint8");
  tdesc_create_reg (feature, "x", 4, 1, NULL, 16, "uint16");
  tdesc_create_reg (feature, "y", 5, 1, NULL, 16, "uint16");
  tdesc_create_reg (feature, "u", 6, 1, NULL, 16, "uint16");
  tdesc_create_reg (feature, "s", 7, 1, NULL, 16, "uint16");
  tdesc_create_reg (feature, "pc", 8, 1, NULL, 16, "code_ptr");

  tdesc_m6809 = result.release ();
}
