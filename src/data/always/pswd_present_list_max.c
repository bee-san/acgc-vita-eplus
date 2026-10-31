#include "types.h"

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_present_list_max[0x4];
#else
u8 pswd_present_list_max[] = {
#include "assets/forestd/pswd_present_list_max/pswd_present_list_max.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_present_list[0x44C];
#else
u8 pswd_present_list[] = {
#include "assets/forestd/pswd_present_list_max/pswd_present_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_old_famicom_list_max[0x4];
#else
u8 pswd_old_famicom_list_max[] = {
#include "assets/forestd/pswd_present_list_max/pswd_old_famicom_list_max.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_old_famicom_list[0x26];
#else
u8 pswd_old_famicom_list[] = {
#include "assets/forestd/pswd_present_list_max/pswd_old_famicom_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_famicom_list_max[0x4];
#else
u8 pswd_famicom_list_max[] = {
#include "assets/forestd/pswd_present_list_max/pswd_famicom_list_max.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */

/* EPLUS_RUNTIME_ARRAY_BEGIN */
#ifdef TARGET_PC
extern u8 pswd_famicom_list[0x1E];
#else
u8 pswd_famicom_list[] = {
#include "assets/forestd/pswd_present_list_max/pswd_famicom_list.inc"
};
#endif
/* EPLUS_RUNTIME_ARRAY_END */
