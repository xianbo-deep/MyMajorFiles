/*
 * File: TB3_ZeroForceDrag_Teaching_private.h
 *
 * Code generated for Simulink model 'TB3_ZeroForceDrag_Teaching'.
 *
 * Model version                  : 5.235
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Sat Apr 12 10:34:38 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_TB3_ZeroForceDrag_Teaching_private_h_
#define RTW_HEADER_TB3_ZeroForceDrag_Teaching_private_h_
#include "rtwtypes.h"
#include "TB3_ZeroForceDrag_Teaching.h"
#ifndef UCHAR_MAX
#include <limits.h>
#endif

#if ( UCHAR_MAX != (0xFFU) ) || ( SCHAR_MAX != (0x7F) )
#error Code was generated for compiler with different sized uchar/char. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( USHRT_MAX != (0xFFFFU) ) || ( SHRT_MAX != (0x7FFF) )
#error Code was generated for compiler with different sized ushort/short. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( UINT_MAX != (0xFFFFFFFFU) ) || ( INT_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized uint/int. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

/* Skipping ulong/long check: insufficient preprocessor integer range. */

/* Skipping ulong_long/long_long check: insufficient preprocessor integer range. */

/* Imported (extern) states */
extern uint32_T SJposition[120000];    /* '<Root>/Ê¾½Ìµã' */

#ifdef __cplusplus

extern "C" {

#endif

  extern void sjdata_store_Start_wrapper(void);
  extern void sjdata_store_Outputs_wrapper(const uint32_T *TRJ1,
    const uint16_T *NUM1,
    const real_T *GUIcomd,
    uint16_T *EnflagOKnumber);
  extern void sjdata_store_Terminate_wrapper(void);

#ifdef __cplusplus

}
#endif

extern real_T rt_atan2d_snf(real_T u0, real_T u1);
extern void TB3_ZeroForceDrag_Teach_ModeSet(real_T rtu_in);
extern void TB3_ZeroForceDrag_Te_StopProces(void);
extern void TB3_ZeroForceDrag_GotoPlay_Init(real_T *rty_Out,
  B_GotoPlay_TB3_ZeroForceDrag__T *localB, const ConstB_GotoPlay_TB3_ZeroForce_T
  *localC, DW_GotoPlay_TB3_ZeroForceDrag_T *localDW);
extern void TB3_ZeroForceDrag_Teac_GotoPlay(real_T rtu_in, real_T *rty_Out,
  B_GotoPlay_TB3_ZeroForceDrag__T *localB, const ConstB_GotoPlay_TB3_ZeroForce_T
  *localC, DW_GotoPlay_TB3_ZeroForceDrag_T *localDW);
extern void TB3_ZeroForceDrag_Teachi_u_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u(void);
extern void TB3_ZeroForceDrag_Teaching_u_l(void);
extern void TB3_ZeroForceDrag_Tea_u_ca_Init(void);
extern void TB3_ZeroForceDrag_Teaching_u_cl(void);
extern void TB3_ZeroForceDrag_Teaching_u_m(void);
extern void TB3_ZeroForceDrag_Teachi_u_Term(void);

#endif                    /* RTW_HEADER_TB3_ZeroForceDrag_Teaching_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
