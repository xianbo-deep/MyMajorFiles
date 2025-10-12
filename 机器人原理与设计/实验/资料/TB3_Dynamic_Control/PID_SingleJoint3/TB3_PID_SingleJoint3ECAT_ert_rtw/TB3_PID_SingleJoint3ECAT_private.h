/*
 * File: TB3_PID_SingleJoint3ECAT_private.h
 *
 * Code generated for Simulink model 'TB3_PID_SingleJoint3ECAT'.
 *
 * Model version                  : 5.199
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Mon Apr 21 15:56:31 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_TB3_PID_SingleJoint3ECAT_private_h_
#define RTW_HEADER_TB3_PID_SingleJoint3ECAT_private_h_
#include "rtwtypes.h"
#include "TB3_PID_SingleJoint3ECAT.h"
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
extern real_T rt_atan2d_snf(real_T u0, real_T u1);
extern void TB3_PID_SingleJoint3ECA_ModeSet(real_T rtu_in);
extern void TB3_PID_SingleJoint3_StopProces(void);
extern void TB3_PID_SingleJoint3ECAT_u_Init(void);
extern void TB3_PID_SingleJoint3ECAT_u(void);
extern void TB3_PID_SingleJoint3ECAT_u_i(void);
extern void TB3_PID_SingleJo_PID_Controller(void);
extern void TB3_PID_SingleJoint3EC_u_o_Init(void);
extern void TB3_PID_SingleJoint3ECAT_u_p(void);
extern void TB3_PID_SingleJoint3EC_u_a_Init(void);
extern void TB3_PID_SingleJoint3ECAT_u_j(void);
extern void TB3_PID_SingleJoint3ECAT_u_a(void);
extern void TB3_PID_SingleJoint3ECAT_u_Term(void);

#endif                      /* RTW_HEADER_TB3_PID_SingleJoint3ECAT_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
