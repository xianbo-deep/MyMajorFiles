/*
 * File: Compensate.c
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

#include "Compensate.h"

/* Include model header file for global data */
#include "TB3_ZeroForceDrag_Teaching.h"
#include "TB3_ZeroForceDrag_Teaching_private.h"

/* Output and update for atomic system: '<S84>/Joint1' */
void TB3_ZeroForceDrag_Teachi_Joint1(void)
{
  real_T rtb_Product16;
  real_T rtb_Switch_f;

  /* Gain: '<S90>/Gain3' incorporates:
   *  DataStoreRead: '<S90>/组号1——数据1'
   */
  rtb_Switch_f = 0.0001 * Jdata[0];

  /* Switch: '<S90>/Switch' incorporates:
   *  Constant: '<S90>/Constant2'
   */
  if (!(rtb_Switch_f != 0.0)) {
    rtb_Switch_f = 0.0001;
  }

  /* End of Switch: '<S90>/Switch' */

  /* Gain: '<S90>/Gain2' incorporates:
   *  DataStoreRead: '<S90>/组号1——数据2'
   */
  rtb_Product16 = 0.0001 * Jdata[1];

  /* Switch: '<S90>/Switch1' incorporates:
   *  Constant: '<S90>/Constant3'
   */
  if (!(rtb_Product16 != 0.0)) {
    rtb_Product16 = 0.0001;
  }

  /* End of Switch: '<S90>/Switch1' */

  /* Product: '<S90>/Product16' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   */
  rtb_Product16 *= TB3_ZeroForceDrag_Teaching_DW.dq[0];

  /* Sum: '<S90>/Add10' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   *  Gain: '<S90>/Gain1'
   *  Product: '<S90>/Product15'
   *  Trigonometry: '<S90>/Tanh5'
   */
  TB3_ZeroForceDrag_Teaching_B.Add10 = tanh(20.0 *
    TB3_ZeroForceDrag_Teaching_DW.dq[0]) * rtb_Switch_f + rtb_Product16;
}

/* Output and update for atomic system: '<S84>/Joint2' */
void TB3_ZeroForceDrag_Teachi_Joint2(void)
{
  real_T rtb_Gain9_f;
  real_T rtb_Product5;
  real_T rtb_Product6;
  real_T rtb_Product7;

  /* Gain: '<S91>/Gain4' incorporates:
   *  DataStoreRead: '<S91>/Data Store Read3'
   */
  rtb_Gain9_f = 0.0001 * Jdata[9];

  /* Switch: '<S91>/Switch3' incorporates:
   *  Constant: '<S91>/Constant4'
   */
  if (!(rtb_Gain9_f != 0.0)) {
    rtb_Gain9_f = 0.01;
  }

  /* End of Switch: '<S91>/Switch3' */

  /* Gain: '<S91>/Gain1' incorporates:
   *  DataStoreRead: '<S91>/Data Store Read2'
   */
  rtb_Product6 = 0.0001 * Jdata[8];

  /* Switch: '<S91>/Switch2' incorporates:
   *  Constant: '<S91>/Constant5'
   */
  if (!(rtb_Product6 != 0.0)) {
    rtb_Product6 = -0.04;
  }

  /* End of Switch: '<S91>/Switch2' */

  /* Product: '<S91>/Product7' incorporates:
   *  DataStoreRead: '<S45>/q1'
   *  Trigonometry: '<S91>/Sin2'
   */
  rtb_Product7 = sin(TB3_ZeroForceDrag_Teaching_DW.q[1]) * rtb_Product6;

  /* Gain: '<S91>/Gain3' incorporates:
   *  DataStoreRead: '<S91>/Data Store Read4'
   */
  rtb_Product6 = 0.0001 * Jdata[6];

  /* Switch: '<S91>/Switch1' incorporates:
   *  Constant: '<S91>/Constant8'
   */
  if (!(rtb_Product6 != 0.0)) {
    rtb_Product6 = 0.0001;
  }

  /* End of Switch: '<S91>/Switch1' */

  /* Product: '<S91>/Product5' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   *  Gain: '<S91>/Gain9'
   *  Trigonometry: '<S91>/Tanh'
   */
  rtb_Product5 = tanh(20.0 * TB3_ZeroForceDrag_Teaching_DW.dq[1]) * rtb_Product6;

  /* Gain: '<S91>/Gain2' incorporates:
   *  DataStoreRead: '<S91>/Data Store Read7'
   */
  rtb_Product6 = 5.0E-5 * Jdata[7];

  /* Switch: '<S91>/Switch' incorporates:
   *  Constant: '<S91>/Constant9'
   */
  if (!(rtb_Product6 != 0.0)) {
    rtb_Product6 = 5.0E-5;
  }

  /* End of Switch: '<S91>/Switch' */

  /* Product: '<S91>/Product6' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   */
  rtb_Product6 *= TB3_ZeroForceDrag_Teaching_DW.dq[1];

  /* Sum: '<S91>/Add7' incorporates:
   *  DataStoreRead: '<S45>/q1'
   *  Product: '<S91>/Product14'
   *  Sum: '<S91>/Add'
   *  Sum: '<S91>/Add3'
   *  Sum: '<S91>/Add6'
   *  Trigonometry: '<S91>/Sin4'
   */
  TB3_ZeroForceDrag_Teaching_B.Add7 = (sin(TB3_ZeroForceDrag_Teaching_DW.q[1] +
    TB3_ZeroForceDrag_Teaching_DW.q[2]) * rtb_Gain9_f + rtb_Product7) +
    (rtb_Product5 + rtb_Product6);
}

/* Output and update for atomic system: '<S84>/Joint3' */
void TB3_ZeroForceDrag_Teachi_Joint3(void)
{
  real_T rtb_Gain4_b;
  real_T rtb_Product8;
  real_T rtb_Product9;

  /* Gain: '<S92>/Gain1' incorporates:
   *  DataStoreRead: '<S92>/Data Store Read5'
   */
  rtb_Gain4_b = 0.0001 * Jdata[14];

  /* Switch: '<S92>/Switch2' incorporates:
   *  Constant: '<S92>/Constant3'
   */
  if (!(rtb_Gain4_b != 0.0)) {
    rtb_Gain4_b = 0.001;
  }

  /* End of Switch: '<S92>/Switch2' */

  /* Gain: '<S92>/Gain3' incorporates:
   *  DataStoreRead: '<S92>/Data Store Read8'
   */
  rtb_Product9 = 1.0E-5 * Jdata[12];

  /* Switch: '<S92>/Switch1' incorporates:
   *  Constant: '<S92>/Constant4'
   */
  if (!(rtb_Product9 != 0.0)) {
    rtb_Product9 = 5.0E-5;
  }

  /* End of Switch: '<S92>/Switch1' */

  /* Product: '<S92>/Product8' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   *  Gain: '<S92>/Gain4'
   *  Trigonometry: '<S92>/Tanh1'
   */
  rtb_Product8 = tanh(20.0 * TB3_ZeroForceDrag_Teaching_DW.dq[2]) * rtb_Product9;

  /* Gain: '<S92>/Gain2' incorporates:
   *  DataStoreRead: '<S92>/Data Store Read1'
   */
  rtb_Product9 = 1.0E-5 * Jdata[13];

  /* Switch: '<S92>/Switch3' incorporates:
   *  Constant: '<S92>/Constant5'
   */
  if (!(rtb_Product9 != 0.0)) {
    rtb_Product9 = 5.0E-5;
  }

  /* End of Switch: '<S92>/Switch3' */

  /* Product: '<S92>/Product9' incorporates:
   *  DataStoreRead: '<S45>/dq1'
   */
  rtb_Product9 *= TB3_ZeroForceDrag_Teaching_DW.dq[2];

  /* Sum: '<S92>/Add13' incorporates:
   *  DataStoreRead: '<S45>/q1'
   *  Product: '<S92>/Product10'
   *  Sum: '<S92>/Add4'
   *  Sum: '<S92>/Add8'
   *  Trigonometry: '<S92>/Sin1'
   */
  TB3_ZeroForceDrag_Teaching_B.Add13 = sin(TB3_ZeroForceDrag_Teaching_DW.q[1] +
    TB3_ZeroForceDrag_Teaching_DW.q[2]) * rtb_Gain4_b + (rtb_Product8 +
    rtb_Product9);
}

/* Output and update for atomic system: '<S45>/Compensate1' */
void Compensate(void)
{
  /* Outputs for Atomic SubSystem: '<S84>/Joint1' */
  TB3_ZeroForceDrag_Teachi_Joint1();

  /* End of Outputs for SubSystem: '<S84>/Joint1' */

  /* Outputs for Atomic SubSystem: '<S84>/Joint2' */
  TB3_ZeroForceDrag_Teachi_Joint2();

  /* End of Outputs for SubSystem: '<S84>/Joint2' */

  /* Outputs for Atomic SubSystem: '<S84>/Joint3' */
  TB3_ZeroForceDrag_Teachi_Joint3();

  /* End of Outputs for SubSystem: '<S84>/Joint3' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
