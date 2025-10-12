/*
 * File: TB3_ZeroForceDrag_Teaching.c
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

#include "TB3_ZeroForceDrag_Teaching.h"
#include "TB3_ZeroForceDrag_Teaching_private.h"

/* Named constants for Chart: '<S4>/Chart' */
#define TB3_ZeroForc_IN_NO_ACTIVE_CHILD ((uint8_T)0U)
#define TB3_ZeroForceDrag_IN_RunForward ((uint8_T)6U)
#define TB3_ZeroForceDrag_IN_RunInverse ((uint8_T)7U)
#define TB3_ZeroForceDrag_Te_IN_Dynamic ((uint8_T)1U)
#define TB3_ZeroForceDrag_Te_IN_GoToPos ((uint8_T)2U)
#define TB3_ZeroForceDrag_Tea_IN_Start1 ((uint8_T)9U)
#define TB3_ZeroForceDrag_Tea_IN_Start2 ((uint8_T)10U)
#define TB3_ZeroForceDrag_Tea_IN_Start3 ((uint8_T)11U)
#define TB3_ZeroForceDrag_Teac_IN_Start ((uint8_T)8U)
#define TB3_ZeroForceDrag_Teac_IN_Stop1 ((uint8_T)13U)
#define TB3_ZeroForceDrag_Teac_IN_Stop2 ((uint8_T)14U)
#define TB3_ZeroForceDrag_Teac_IN_Stop3 ((uint8_T)15U)
#define TB3_ZeroForceDrag_Teach_IN_Idle ((uint8_T)3U)
#define TB3_ZeroForceDrag_Teach_IN_Init ((uint8_T)4U)
#define TB3_ZeroForceDrag_Teach_IN_Stop ((uint8_T)12U)
#define TB3_ZeroForceDrag__IN_PlayDoing ((uint8_T)5U)

/* user code (top of source file) */
/* System '<Root>' */
sem_t *sem_slave_send;                 //定义信号量
sem_t *sem_slave_recv;
int shmid[2];                          //共享内存id
void *shmaddr[2];                      //共享内存映射地址。
ShmQueue *shared[2];
ShmContext shm_send;                   //共享内存结构体
ShmContext shm_recv;                   //共享内存结构体
ShmInfo_Joint *shm_joint_send = NULL;
ShmInfo_Joint *shm_joint_recv = NULL;
ShmInfo_IO *shm_io_send = NULL;
ShmInfo_IO *shm_io_recv = NULL;

//RobotConfig g_robot_config = {0};
/*创建共享内存*/
void *init_shm(int *shmid, const char *pathname, int size, int flag) //pathname=SHM_PATH_A
{
  void *shmaddr = NULL;
  key_t key = ftok(pathname, flag);
  if (-1 == key) {
    perror("shm_key ftok fail\n");
    return NULL;
  }

  *shmid = shmget((key_t) key, size, 0666 | IPC_CREAT);
  if (0 > *shmid) {
    return NULL;
  }

  *shmid = shmget((key_t) key, size, IPC_CREAT | IPC_EXCL | 0664);
  if (-1 == *shmid) {
    if (errno == EEXIST) {
      *shmid = shmget((key_t) key, size, 0664);
    } else {
      perror("shmget fail \n");
      return NULL;
    }
  }

  shmaddr = shmat(*shmid, NULL, 0);
  if (NULL == shmaddr) {
    perror("shmat fail \n");
    return NULL;
  }

  return shmaddr;
}

/*删除共享内存*/
int del_shm(void *shm)
{
  int rv;

  //删除本进程与共享内存的映射
  rv = shmdt(shm);
  if (rv == -1) {
    return rv;
  }

  return 0;
}

int destory_shm(int shmid)
{
  if (shmctl(shmid, IPC_RMID, NULL) < 0) {
    perror("shmctl fail! \n");
    return -1;
  }

  return 0;
}

int shm_write(const ShmContext *shm_send, ShmQueue *shared, sem_t *sem) //shm_index=0 sem=sem_slave_recv
{
  if (shared->count < SHM_Q_SIZE - 1) {
    shared->shmBuf[(shared->index + shared->count + 1) % SHM_Q_SIZE] = *shm_send;
    shared->count += 1;
  }

  sem_post(sem);
}

int shm_read(ShmContext *shm_recv, ShmQueue *shared, sem_t *sem) //shm_index=1 sem=sem_slave_send
{
  sem_wait(sem);
  if (shared->count > 0) {
    *shm_recv = shared->shmBuf[shared->index];
    shared->index = (shared->index + 1) % SHM_Q_SIZE;
    shared->count -= 1;
  }

  return 0;
}

float hex2float(unsigned long hex)
{
  unsigned char pMem[4] = { 0 };

  pMem[3] = hex >> 24;
  pMem[2] = hex >> 16;
  pMem[1] = hex >> 8;
  pMem[0] = hex;
  float a = *(float *) (pMem);
  return a;
}

/* Exported block states */
real_T TorqueJointSensor[6];           /* '<Root>/Data Store Memory9' */
real_T Send_GUIdata[21];               /* '<Root>/Data Store Memory1' */
real_T GUIcomd;                        /* '<Root>/Data Store Memory19' */
real_T JointAbsPos[14];                /* '<Root>/Data Store Memory2' */
real_T JointVeloc[14];                 /* '<Root>/Data Store Memory3' */
real_T JointTorque[14];                /* '<Root>/Data Store Memory4' */
real_T PosXYZ[14];                     /* '<Root>/Data Store Memory5' */
real_T Jdata[42];                      /* '<Root>/Data Store Memory6' */
real32_T SixAxisForceSensor[6];        /* '<Root>/Data Store Memory8' */
uint32_T zero[24];                     /* '<Root>/Data Store Memory11' */
uint32_T Ethercomd[15];                /* '<Root>/Data Store Memory20' */
uint32_T Etherfeed[12];                /* '<Root>/Data Store Memory21' */
uint32_T Gripper[4];                   /* '<Root>/Data Store Memory7' */
uint16_T ShiJiaostep;                  /* '<Root>/示教' */
uint16_T ShiJiaoNumPoints;             /* '<Root>/示教个数' */

/* Block signals (default storage) */
B_TB3_ZeroForceDrag_Teaching_T TB3_ZeroForceDrag_Teaching_B;

/* Block states (default storage) */
DW_TB3_ZeroForceDrag_Teaching_T TB3_ZeroForceDrag_Teaching_DW;

/* Real-time model */
static RT_MODEL_TB3_ZeroForceDrag_Te_T TB3_ZeroForceDrag_Teaching_M_;
RT_MODEL_TB3_ZeroForceDrag_Te_T *const TB3_ZeroForceDrag_Teaching_M =
  &TB3_ZeroForceDrag_Teaching_M_;

/* System initialize for atomic system: '<Root>/上位机通信1' */
void TB3_ZeroForceDrag_Teachi_u_Init(void)
{
  /* SystemInitialize for Enabled SubSystem: '<S2>/  1' */

  /* Start for S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
  cs_udp_init((&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPSend_DSTATE[0]),
              "192.168.1.99", 26000U, "192.168.1.2", 25250U);

  /* End of SystemInitialize for SubSystem: '<S2>/  1' */

  /* SystemInitialize for Enabled SubSystem: '<S2>/Subsystem2' */

  /* Start for S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
  cs_udp_init((&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPRecv1_DSTATE[0]),
              "192.168.1.99", 26000U, "192.168.1.2", 25250U);

  /* End of SystemInitialize for SubSystem: '<S2>/Subsystem2' */
}

/* Output and update for atomic system: '<Root>/上位机通信1' */
void TB3_ZeroForceDrag_Teaching_u(void)
{
  real_T tmp;
  int32_T i;
  uint32_T rtb_Add_c;
  uint32_T rtb_Add_d2;
  uint32_T rtb_Add_g;
  uint32_T rtb_Add_k;
  uint32_T rtb_Add_l;
  uint32_T rtb_Add_mk;
  uint32_T rtb_Add_nf;
  uint32_T rtb_Add_o;

  /* Outputs for Enabled SubSystem: '<S2>/  1' incorporates:
   *  EnablePort: '<S6>/Enable'
   */
  /* Switch: '<S2>/Switch' incorporates:
   *  UnitDelay: '<S8>/Output'
   */
  if (TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE <= 0) {
    /* DataStoreWrite: '<S10>/Data Store Write3' incorporates:
     *  DataStoreRead: '<S10>/Data Store Read'
     *  DataTypeConversion: '<S10>/Data Type Conversion2'
     *  Gain: '<S10>/Gain9'
     */
    Send_GUIdata[18] = -(real_T)Etherfeed[1];
    Send_GUIdata[19] = -(real_T)Etherfeed[5];
    Send_GUIdata[20] = Etherfeed[9];

    /* DataStoreWrite: '<S11>/1-3、关节角度 4-6、关节速度 7-9、关节力矩' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read1'
     */
    memcpy(&Send_GUIdata[0], &TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[0],
           9U * sizeof(real_T));

    /* Sum: '<S6>/Sum of Elements1' */
    rtb_Add_c = 0U;

    /* SignalConversion generated from: '<S6>/CSCommUDPSend' incorporates:
     *  Constant: '<S6>/Constant7'
     */
    TB3_ZeroForceDrag_Teaching_B.TmpSignalConversionAtCSCommUDPS[0] = 90U;
    for (i = 0; i < 21; i++) {
      /* DataTypeConversion: '<S6>/Data Type Conversion6' incorporates:
       *  DataStoreRead: '<S6>/Data Store Read2'
       */
      tmp = floor(Send_GUIdata[i]);
      if (rtIsNaN(tmp) || rtIsInf(tmp)) {
        tmp = 0.0;
      } else {
        tmp = fmod(tmp, 4.294967296E+9);
      }

      /* DataTypeConversion: '<S6>/Data Type Conversion7' incorporates:
       *  DataTypeConversion: '<S6>/Data Type Conversion6'
       */
      rtb_Add_l = (uint32_T)(tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)
        (uint32_T)tmp);

      /* Sum: '<S6>/Sum of Elements1' */
      rtb_Add_c += rtb_Add_l;

      /* SignalConversion generated from: '<S6>/CSCommUDPSend' */
      TB3_ZeroForceDrag_Teaching_B.TmpSignalConversionAtCSCommUDPS[i + 1] =
        rtb_Add_l;
    }

    /* SignalConversion generated from: '<S6>/CSCommUDPSend' incorporates:
     *  Constant: '<S6>/Constant7'
     *  Sum: '<S6>/Add7'
     *  Sum: '<S6>/Sum of Elements1'
     */
    TB3_ZeroForceDrag_Teaching_B.TmpSignalConversionAtCSCommUDPS[22] = rtb_Add_c
      + 90U;

    /* S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
    if (cs_udp_send_to((&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPSend_DSTATE[0]),
                       &TB3_ZeroForceDrag_Teaching_B.TmpSignalConversionAtCSCommUDPS
                       [0], 92) < 0) {
      printf("send faield !!!!\r\n");
      return;
    }
  }

  /* End of Switch: '<S2>/Switch' */
  /* End of Outputs for SubSystem: '<S2>/  1' */

  /* Outputs for Enabled SubSystem: '<S2>/Subsystem2' incorporates:
   *  EnablePort: '<S7>/Enable'
   */
  /* Switch: '<S2>/Switch1' incorporates:
   *  Constant: '<S12>/Constant'
   *  RelationalOperator: '<S12>/Compare'
   *  UnitDelay: '<S9>/Output'
   */
  if (TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE_g <= 0) {
    /* S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
    *(&TB3_ZeroForceDrag_Teaching_B.CSCommUDPRecv1_o2) = cs_udp_recv_from
      ((&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPRecv1_DSTATE[0]),
       &TB3_ZeroForceDrag_Teaching_B.CSCommUDPRecv1_o1[0], 32);

    /* Outputs for Enabled SubSystem: '<S7>/Subsystem1' incorporates:
     *  EnablePort: '<S13>/Enable1'
     */
    if (TB3_ZeroForceDrag_Teaching_B.CSCommUDPRecv1_o2 == 32) {
      /* Outputs for Atomic SubSystem: '<S13>/Enabled Subsystem' */
      /* DataTypeConversion: '<S16>/Data Type Conversion1' */
      for (i = 0; i < 32; i++) {
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[i] = (uint8_T)
          TB3_ZeroForceDrag_Teaching_B.CSCommUDPRecv1_o1[i];
      }

      /* End of DataTypeConversion: '<S16>/Data Type Conversion1' */

      /* Sum: '<S17>/Add' incorporates:
       *  ArithShift: '<S17>/Shift Arithmetic'
       *  ArithShift: '<S17>/Shift Arithmetic1'
       *  ArithShift: '<S17>/Shift Arithmetic2'
       *  DataTypeConversion: '<S17>/Data Type Conversion1'
       *  DataTypeConversion: '<S17>/Data Type Conversion2'
       *  DataTypeConversion: '<S17>/Data Type Conversion3'
       */
      rtb_Add_c = ((((uint32_T)
                     TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[1] << 8)
                    + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[0]) +
                   ((uint32_T)
                    TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[2] << 16))
        + ((uint32_T)TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[3] <<
           24);

      /* Sum: '<S18>/Add' incorporates:
       *  ArithShift: '<S18>/Shift Arithmetic'
       *  ArithShift: '<S18>/Shift Arithmetic1'
       *  ArithShift: '<S18>/Shift Arithmetic2'
       *  DataTypeConversion: '<S18>/Data Type Conversion1'
       *  DataTypeConversion: '<S18>/Data Type Conversion2'
       *  DataTypeConversion: '<S18>/Data Type Conversion3'
       */
      rtb_Add_l = ((((uint32_T)
                     TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[5] << 8)
                    + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[4]) +
                   ((uint32_T)
                    TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[6] << 16))
        + ((uint32_T)TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[7] <<
           24);

      /* Sum: '<S19>/Add' incorporates:
       *  ArithShift: '<S19>/Shift Arithmetic'
       *  ArithShift: '<S19>/Shift Arithmetic1'
       *  ArithShift: '<S19>/Shift Arithmetic2'
       *  DataTypeConversion: '<S19>/Data Type Conversion1'
       *  DataTypeConversion: '<S19>/Data Type Conversion2'
       *  DataTypeConversion: '<S19>/Data Type Conversion3'
       */
      rtb_Add_mk = ((((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[9] <<
                      8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[8])
                    + ((uint32_T)
                       TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[10] <<
                       16)) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[11] << 24);

      /* Sum: '<S20>/Add' incorporates:
       *  ArithShift: '<S20>/Shift Arithmetic'
       *  ArithShift: '<S20>/Shift Arithmetic1'
       *  ArithShift: '<S20>/Shift Arithmetic2'
       *  DataTypeConversion: '<S20>/Data Type Conversion1'
       *  DataTypeConversion: '<S20>/Data Type Conversion2'
       *  DataTypeConversion: '<S20>/Data Type Conversion3'
       */
      rtb_Add_d2 = ((((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[13] <<
                      8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo
                     [12]) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[14] << 16)) +
        ((uint32_T)TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[15] << 24);

      /* Sum: '<S21>/Add' incorporates:
       *  ArithShift: '<S21>/Shift Arithmetic'
       *  ArithShift: '<S21>/Shift Arithmetic1'
       *  ArithShift: '<S21>/Shift Arithmetic2'
       *  DataTypeConversion: '<S21>/Data Type Conversion1'
       *  DataTypeConversion: '<S21>/Data Type Conversion2'
       *  DataTypeConversion: '<S21>/Data Type Conversion3'
       */
      rtb_Add_g = ((((uint32_T)
                     TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[17] <<
                     8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[16])
                   + ((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[18] <<
                      16)) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[19] << 24);

      /* Sum: '<S22>/Add' incorporates:
       *  ArithShift: '<S22>/Shift Arithmetic'
       *  ArithShift: '<S22>/Shift Arithmetic1'
       *  ArithShift: '<S22>/Shift Arithmetic2'
       *  DataTypeConversion: '<S22>/Data Type Conversion1'
       *  DataTypeConversion: '<S22>/Data Type Conversion2'
       *  DataTypeConversion: '<S22>/Data Type Conversion3'
       */
      rtb_Add_o = ((((uint32_T)
                     TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[21] <<
                     8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[20])
                   + ((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[22] <<
                      16)) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[23] << 24);

      /* Sum: '<S23>/Add' incorporates:
       *  ArithShift: '<S23>/Shift Arithmetic'
       *  ArithShift: '<S23>/Shift Arithmetic1'
       *  ArithShift: '<S23>/Shift Arithmetic2'
       *  DataTypeConversion: '<S23>/Data Type Conversion1'
       *  DataTypeConversion: '<S23>/Data Type Conversion2'
       *  DataTypeConversion: '<S23>/Data Type Conversion3'
       */
      rtb_Add_k = ((((uint32_T)
                     TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[25] <<
                     8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[24])
                   + ((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[26] <<
                      16)) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[27] << 24);

      /* Sum: '<S24>/Add' incorporates:
       *  ArithShift: '<S24>/Shift Arithmetic'
       *  ArithShift: '<S24>/Shift Arithmetic1'
       *  ArithShift: '<S24>/Shift Arithmetic2'
       *  DataTypeConversion: '<S24>/Data Type Conversion1'
       *  DataTypeConversion: '<S24>/Data Type Conversion2'
       *  DataTypeConversion: '<S24>/Data Type Conversion3'
       */
      rtb_Add_nf = ((((uint32_T)
                      TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[29] <<
                      8) + TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo
                     [28]) + ((uint32_T)
        TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[30] << 16)) +
        ((uint32_T)TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_fo[31] << 24);

      /* RelationalOperator: '<S14>/Relational Operator' incorporates:
       *  Sum: '<S14>/Add'
       */
      TB3_ZeroForceDrag_Teaching_DW.PTX = ((((((rtb_Add_c + rtb_Add_l) +
        rtb_Add_mk) + rtb_Add_d2) + rtb_Add_g) + rtb_Add_o) + rtb_Add_k ==
        rtb_Add_nf);

      /* Outputs for Enabled SubSystem: '<S13>/Subsystem' incorporates:
       *  EnablePort: '<S15>/Enable'
       */
      /* Switch: '<S14>/Switch' incorporates:
       *  Constant: '<S14>/Constant'
       */
      if (TB3_ZeroForceDrag_Teaching_DW.PTX) {
        TB3_ZeroForceDrag_Teaching_B.Switch[0] = rtb_Add_c;
        TB3_ZeroForceDrag_Teaching_B.Switch[1] = rtb_Add_l;
        TB3_ZeroForceDrag_Teaching_B.Switch[2] = rtb_Add_mk;
        TB3_ZeroForceDrag_Teaching_B.Switch[3] = rtb_Add_d2;
        TB3_ZeroForceDrag_Teaching_B.Switch[4] = rtb_Add_g;
        TB3_ZeroForceDrag_Teaching_B.Switch[5] = rtb_Add_o;
        TB3_ZeroForceDrag_Teaching_B.Switch[6] = rtb_Add_k;
        TB3_ZeroForceDrag_Teaching_B.Switch[7] = rtb_Add_nf;

        /* MATLAB Function: '<S15>/GUIcmdProces' incorporates:
         *  DataStoreWrite: '<S15>/Data Store Write3'
         */
        if ((TB3_ZeroForceDrag_Teaching_B.Switch[0] == 128.0) &&
            (TB3_ZeroForceDrag_Teaching_B.Switch[1] == 1.0) &&
            (TB3_ZeroForceDrag_Teaching_B.Switch[2] == 0.0)) {
          GUIcomd = 2.0;
        } else if ((TB3_ZeroForceDrag_Teaching_B.Switch[0] == 128.0) &&
                   (TB3_ZeroForceDrag_Teaching_B.Switch[1] == 1.0) &&
                   (TB3_ZeroForceDrag_Teaching_B.Switch[2] == 1.0)) {
          GUIcomd = 1.0;
        } else if ((TB3_ZeroForceDrag_Teaching_B.Switch[0] == 85.0) &&
                   (TB3_ZeroForceDrag_Teaching_B.Switch[1] == 1.0)) {
          GUIcomd = 13.0;
        } else if ((TB3_ZeroForceDrag_Teaching_B.Switch[0] == 85.0) &&
                   (TB3_ZeroForceDrag_Teaching_B.Switch[1] == 0.0)) {
          GUIcomd = 14.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 1.0) {
          GUIcomd = 3.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 2.0) {
          GUIcomd = 4.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 3.0) {
          GUIcomd = 12.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 129.0) {
          GUIcomd = 5.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 130.0) {
          GUIcomd = 6.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 102.0) {
          GUIcomd = 7.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 103.0) {
          GUIcomd = 8.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 104.0) {
          GUIcomd = 9.0;
        } else if (TB3_ZeroForceDrag_Teaching_B.Switch[0] == 105.0) {
          GUIcomd = 10.0;
        } else {
          GUIcomd = 11.0;
        }

        /* End of MATLAB Function: '<S15>/GUIcmdProces' */

        /* SwitchCase: '<S15>/Switch Case' incorporates:
         *  Constant: '<S31>/Constant'
         *  DataStoreWrite: '<S15>/Data Store Write3'
         *  DataTypeConversion: '<S26>/Data Type Conversion1'
         *  RelationalOperator: '<S31>/Compare'
         */
        if (GUIcomd < 0.0) {
          tmp = ceil(GUIcomd);
        } else {
          tmp = floor(GUIcomd);
        }

        if (rtIsNaN(tmp) || rtIsInf(tmp)) {
          tmp = 0.0;
        } else {
          tmp = fmod(tmp, 4.294967296E+9);
        }

        switch (tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)(uint32_T)tmp) {
         case 3:
          /* Outputs for IfAction SubSystem: '<S15>/Zhengjie' incorporates:
           *  ActionPort: '<S28>/Action Port'
           */
          /* DataTypeConversion: '<S28>/Data Type Conversion1' */
          for (i = 0; i < 8; i++) {
            TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l[i] = (int32_T)
              (uint32_T)TB3_ZeroForceDrag_Teaching_B.Switch[i];
          }

          /* End of DataTypeConversion: '<S28>/Data Type Conversion1' */

          /* DataStoreWrite: '<S28>/Data Store Write1' incorporates:
           *  DataTypeConversion: '<S28>/Data Type Conversion2'
           *  Gain: '<S28>/Gain'
           *  Gain: '<S28>/Gain1'
           *  Gain: '<S28>/Gain2'
           */
          JointAbsPos[0] = -(0.0006866455078125 * (real_T)
                             TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l
                             [1]);
          JointAbsPos[2] = -(0.0006866455078125 * (real_T)
                             TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l
                             [2]);
          JointAbsPos[4] = -(0.0006866455078125 * (real_T)
                             -TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l[
                             3]);
          JointAbsPos[6] = -(0.0006866455078125 * (real_T)
                             TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l
                             [4]);
          JointAbsPos[8] = -(0.0006866455078125 * (real_T)
                             TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l
                             [5]);
          JointAbsPos[10] = -(0.0006866455078125 * (real_T)
                              TB3_ZeroForceDrag_Teaching_B.DataTypeConversion1_l[
                              6]);

          /* End of Outputs for SubSystem: '<S15>/Zhengjie' */
          break;

         case 4:
          /* Outputs for IfAction SubSystem: '<S15>/Nijie' incorporates:
           *  ActionPort: '<S27>/Action Port'
           */
          /* DataTypeConversion: '<S27>/Data Type Conversion2' incorporates:
           *  DataTypeConversion: '<S27>/Data Type Conversion1'
           */
          for (i = 0; i < 8; i++) {
            /* DataTypeConversion: '<S27>/Data Type Conversion1' */
            tmp = fmod(TB3_ZeroForceDrag_Teaching_B.Switch[i], 4.294967296E+9);
            TB3_ZeroForceDrag_Teaching_B.Switch[i] = tmp < 0.0 ? -(int32_T)
              (uint32_T)-tmp : (int32_T)(uint32_T)tmp;
          }

          /* End of DataTypeConversion: '<S27>/Data Type Conversion2' */

          /* DataStoreWrite: '<S27>/Data Store Write' incorporates:
           *  Gain: '<S27>/Gain1'
           *  Gain: '<S27>/Gain2'
           *  Gain: '<S27>/Gain3'
           *  Gain: '<S27>/Gain4'
           *  Gain: '<S27>/Gain5'
           *  Gain: '<S27>/Gain6'
           */
          PosXYZ[0] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[1];
          PosXYZ[2] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[2];
          PosXYZ[4] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[3];
          PosXYZ[6] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[4];
          PosXYZ[8] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[5];
          PosXYZ[10] = 0.001 * TB3_ZeroForceDrag_Teaching_B.Switch[6];

          /* End of Outputs for SubSystem: '<S15>/Nijie' */
          break;

         case 11:
          /* Outputs for IfAction SubSystem: '<S15>/Jdata' incorporates:
           *  ActionPort: '<S26>/Action Port'
           */
          /* Outputs for Enabled SubSystem: '<S26>/Subsystem' incorporates:
           *  EnablePort: '<S32>/Enable'
           */
          if ((uint8_T)(int32_T)fmod((uint32_T)
               TB3_ZeroForceDrag_Teaching_B.Switch[0], 256.0) == 136) {
            /* SwitchCase: '<S32>/Switch Case' incorporates:
             *  ArithShift: '<S26>/Shift Arithmetic1'
             *  DataTypeConversion: '<S26>/Data Type Conversion2'
             */
            switch ((int16_T)(int32_T)floor(ldexp
                     (TB3_ZeroForceDrag_Teaching_B.Switch[0], -16))) {
             case 1:
              /* Outputs for IfAction SubSystem: '<S32>/Joint1' incorporates:
               *  ActionPort: '<S33>/Action Port'
               */
              /* DataStoreWrite: '<S33>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S33>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint1' */
              break;

             case 2:
              /* Outputs for IfAction SubSystem: '<S32>/Joint2' incorporates:
               *  ActionPort: '<S34>/Action Port'
               */
              /* DataStoreWrite: '<S34>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 6] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S34>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint2' */
              break;

             case 3:
              /* Outputs for IfAction SubSystem: '<S32>/Joint3' incorporates:
               *  ActionPort: '<S35>/Action Port'
               */
              /* DataStoreWrite: '<S35>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 12] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S35>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint3' */
              break;

             case 4:
              /* Outputs for IfAction SubSystem: '<S32>/Joint4' incorporates:
               *  ActionPort: '<S36>/Action Port'
               */
              /* DataStoreWrite: '<S36>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 18] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S36>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint4' */
              break;

             case 5:
              /* Outputs for IfAction SubSystem: '<S32>/Joint5' incorporates:
               *  ActionPort: '<S37>/Action Port'
               */
              /* DataStoreWrite: '<S37>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 24] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S37>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint5' */
              break;

             case 6:
              /* Outputs for IfAction SubSystem: '<S32>/Joint6' incorporates:
               *  ActionPort: '<S38>/Action Port'
               */
              /* DataStoreWrite: '<S38>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 30] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S38>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint6' */
              break;

             case 7:
              /* Outputs for IfAction SubSystem: '<S32>/Joint7' incorporates:
               *  ActionPort: '<S39>/Action Port'
               */
              /* DataStoreWrite: '<S39>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i + 36] = (int32_T)(uint32_T)
                  TB3_ZeroForceDrag_Teaching_B.Switch[i + 1];
              }

              /* End of DataStoreWrite: '<S39>/Data Store Write2' */
              /* End of Outputs for SubSystem: '<S32>/Joint7' */
              break;
            }

            /* End of SwitchCase: '<S32>/Switch Case' */
          }

          /* End of Outputs for SubSystem: '<S26>/Subsystem' */
          /* End of Outputs for SubSystem: '<S15>/Jdata' */
          break;
        }

        /* End of SwitchCase: '<S15>/Switch Case' */

        /* SwitchCase: '<S15>/Switch Case1' incorporates:
         *  DataStoreWrite: '<S15>/Data Store Write3'
         */
        if (GUIcomd < 0.0) {
          tmp = ceil(GUIcomd);
        } else {
          tmp = floor(GUIcomd);
        }

        if (rtIsNaN(tmp) || rtIsInf(tmp)) {
          tmp = 0.0;
        } else {
          tmp = fmod(tmp, 4.294967296E+9);
        }

        switch (tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)(uint32_T)tmp) {
         case 13:
          /* Outputs for IfAction SubSystem: '<S15>/夹爪打开' incorporates:
           *  ActionPort: '<S29>/Action Port'
           */
          /* DataStoreWrite: '<S29>/Data Store Write' incorporates:
           *  Constant: '<S29>/Constant'
           */
          Gripper[0] = 1U;

          /* End of Outputs for SubSystem: '<S15>/夹爪打开' */
          break;

         case 14:
          /* Outputs for IfAction SubSystem: '<S15>/夹爪闭合' incorporates:
           *  ActionPort: '<S30>/Action Port'
           */
          /* DataStoreWrite: '<S30>/Data Store Write' incorporates:
           *  Constant: '<S30>/Constant'
           */
          Gripper[0] = 2U;

          /* End of Outputs for SubSystem: '<S15>/夹爪闭合' */
          break;
        }

        /* End of SwitchCase: '<S15>/Switch Case1' */
      } else {
        memset(&TB3_ZeroForceDrag_Teaching_B.Switch[0], 0, sizeof(real_T) << 3U);
      }

      /* End of Switch: '<S14>/Switch' */
      /* End of Outputs for SubSystem: '<S13>/Subsystem' */
      /* End of Outputs for SubSystem: '<S13>/Enabled Subsystem' */
    }

    /* End of Outputs for SubSystem: '<S7>/Subsystem1' */
  }

  /* End of Switch: '<S2>/Switch1' */
  /* End of Outputs for SubSystem: '<S2>/Subsystem2' */

  /* Switch: '<S41>/FixPt Switch' incorporates:
   *  Constant: '<S40>/FixPt Constant'
   *  Sum: '<S40>/FixPt Sum1'
   *  UnitDelay: '<S8>/Output'
   */
  if ((uint8_T)(TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE + 1U) > 99) {
    /* Update for UnitDelay: '<S8>/Output' incorporates:
     *  Constant: '<S41>/Constant'
     */
    TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE = 0U;
  } else {
    /* Update for UnitDelay: '<S8>/Output' */
    TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE++;
  }

  /* End of Switch: '<S41>/FixPt Switch' */

  /* Switch: '<S43>/FixPt Switch' incorporates:
   *  Constant: '<S42>/FixPt Constant'
   *  Sum: '<S42>/FixPt Sum1'
   *  UnitDelay: '<S9>/Output'
   */
  if ((uint8_T)(TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE_g + 1U) > 49) {
    /* Update for UnitDelay: '<S9>/Output' incorporates:
     *  Constant: '<S43>/Constant'
     */
    TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE_g = 0U;
  } else {
    /* Update for UnitDelay: '<S9>/Output' */
    TB3_ZeroForceDrag_Teaching_DW.Output_DSTATE_g++;
  }

  /* End of Switch: '<S43>/FixPt Switch' */
}

/* Termination for atomic system: '<Root>/上位机通信1' */
void TB3_ZeroForceDrag_Teachi_u_Term(void)
{
  /* Terminate for Enabled SubSystem: '<S2>/  1' */

  /* Terminate for S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
  cs_udp_uninit(*((void **)(&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPSend_DSTATE
    [0])));

  /* End of Terminate for SubSystem: '<S2>/  1' */

  /* Terminate for Enabled SubSystem: '<S2>/Subsystem2' */

  /* Terminate for S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
  cs_udp_uninit(*((void **)
                  (&TB3_ZeroForceDrag_Teaching_DW.CSCommUDPRecv1_DSTATE[0])));

  /* End of Terminate for SubSystem: '<S2>/Subsystem2' */
}

/* Output and update for atomic system: '<Root>/发送关节控制命令1' */
void TB3_ZeroForceDrag_Teaching_u_l(void)
{
  /* user code (Output function Body) */

  /* System '<Root>/发送关节控制命令1' */
  static uint32 sendppcount = 0;
  for (sendppcount = 0; sendppcount < 3 && shm_joint_send; sendppcount++) {
    shm_joint_send[sendppcount].pdo_val.ctrl_word = Ethercomd[sendppcount * 5 +
      0];
    shm_joint_send[sendppcount].pdo_val.target_pos = Ethercomd[sendppcount * 5 +
      1];
    shm_joint_send[sendppcount].pdo_val.target_vel = Ethercomd[sendppcount * 5 +
      2];
    shm_joint_send[sendppcount].pdo_val.target_torq = Ethercomd[sendppcount * 5
      + 3];
    shm_joint_send[sendppcount].model_type = Ethercomd[sendppcount * 5 + 4];
  }

  for (sendppcount = 0; sendppcount < 1 && shm_io_send; sendppcount++) {
    shm_io_send[sendppcount].digit_out = Gripper[sendppcount * 2];
  }

  shm_write(&shm_send, shared[1], sem_slave_send);
}

/* Output and update for function-call system: '<S44>/ModeSet' */
void TB3_ZeroForceDrag_Teach_ModeSet(real_T rtu_in)
{
  real_T tmp;

  /* SwitchCase: '<S49>/Switch Case' */
  if (rtu_in < 0.0) {
    tmp = ceil(rtu_in);
  } else {
    tmp = floor(rtu_in);
  }

  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 4.294967296E+9);
  }

  switch (tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)(uint32_T)tmp) {
   case 1:
    /* Outputs for IfAction SubSystem: '<S49>/PPmode' incorporates:
     *  ActionPort: '<S67>/Action Port'
     */
    /* DataStoreWrite: '<S67>/Data Store Write' incorporates:
     *  Constant: '<S67>/PP'
     */
    Ethercomd[4] = 1U;
    Ethercomd[9] = 1U;
    Ethercomd[14] = 1U;

    /* End of Outputs for SubSystem: '<S49>/PPmode' */
    break;

   case 3:
    /* Outputs for IfAction SubSystem: '<S49>/PVmode' incorporates:
     *  ActionPort: '<S69>/Action Port'
     */
    /* DataStoreWrite: '<S69>/Data Store Write' incorporates:
     *  Constant: '<S69>/PP'
     */
    Ethercomd[4] = 3U;
    Ethercomd[9] = 3U;
    Ethercomd[14] = 3U;

    /* End of Outputs for SubSystem: '<S49>/PVmode' */
    break;

   case 4:
    /* Outputs for IfAction SubSystem: '<S49>/PTmode' incorporates:
     *  ActionPort: '<S68>/Action Port'
     */
    /* DataStoreWrite: '<S68>/Data Store Write' incorporates:
     *  Constant: '<S68>/PP'
     */
    Ethercomd[4] = 4U;
    Ethercomd[9] = 4U;
    Ethercomd[14] = 4U;

    /* End of Outputs for SubSystem: '<S49>/PTmode' */
    break;

   case 8:
    /* Outputs for IfAction SubSystem: '<S49>/CSPmode' incorporates:
     *  ActionPort: '<S64>/Action Port'
     */
    /* DataStoreWrite: '<S64>/Data Store Write' incorporates:
     *  Constant: '<S64>/PP'
     */
    Ethercomd[4] = 8U;
    Ethercomd[9] = 8U;
    Ethercomd[14] = 8U;

    /* End of Outputs for SubSystem: '<S49>/CSPmode' */
    break;

   case 9:
    /* Outputs for IfAction SubSystem: '<S49>/CSVmode' incorporates:
     *  ActionPort: '<S66>/Action Port'
     */
    /* DataStoreWrite: '<S66>/Data Store Write' incorporates:
     *  Constant: '<S66>/PP'
     */
    Ethercomd[4] = 9U;
    Ethercomd[9] = 9U;
    Ethercomd[14] = 9U;

    /* End of Outputs for SubSystem: '<S49>/CSVmode' */
    break;

   case 10:
    /* Outputs for IfAction SubSystem: '<S49>/CSTmode' incorporates:
     *  ActionPort: '<S65>/Action Port'
     */
    /* DataStoreWrite: '<S65>/Data Store Write' incorporates:
     *  Constant: '<S65>/PP'
     */
    Ethercomd[4] = 10U;
    Ethercomd[9] = 10U;
    Ethercomd[14] = 10U;

    /* End of Outputs for SubSystem: '<S49>/CSTmode' */
    break;
  }

  /* End of SwitchCase: '<S49>/Switch Case' */
}

/* Output and update for function-call system: '<S44>/StopProces' */
void TB3_ZeroForceDrag_Te_StopProces(void)
{
  /* DataStoreWrite: '<S53>/Data Store Write1' incorporates:
   *  Constant: '<S53>/Constant1'
   */
  Ethercomd[3] = 0U;

  /* DataStoreWrite: '<S53>/Data Store Write6' incorporates:
   *  Constant: '<S53>/Constant6'
   */
  Ethercomd[0] = 6U;

  /* DataStoreWrite: '<S53>/Data Store Write1' incorporates:
   *  Constant: '<S53>/Constant1'
   */
  Ethercomd[8] = 0U;

  /* DataStoreWrite: '<S53>/Data Store Write6' incorporates:
   *  Constant: '<S53>/Constant6'
   */
  Ethercomd[5] = 6U;

  /* DataStoreWrite: '<S53>/Data Store Write1' incorporates:
   *  Constant: '<S53>/Constant1'
   */
  Ethercomd[13] = 0U;

  /* DataStoreWrite: '<S53>/Data Store Write6' incorporates:
   *  Constant: '<S53>/Constant6'
   */
  Ethercomd[10] = 6U;
}

/* System initialize for function-call system: '<S44>/GotoPlay' */
void TB3_ZeroForceDrag_GotoPlay_Init(real_T *rty_Out,
  B_GotoPlay_TB3_ZeroForceDrag__T *localB, const ConstB_GotoPlay_TB3_ZeroForce_T
  *localC, DW_GotoPlay_TB3_ZeroForceDrag_T *localDW)
{
  /* SystemInitialize for IfAction SubSystem: '<S48>/Playing' */
  /* SystemInitialize for Enabled SubSystem: '<S56>/轨迹跟踪点发送' */
  /* SystemInitialize for MATLAB Function: '<S60>/MATLAB Function' */
  localDW->data_temp = 0U;

  /* SystemInitialize for Enabled SubSystem: '<S60>/Enabled Subsystem' */
  /* SystemInitialize for SignalConversion generated from: '<S62>/Out1' */
  localB->OutportBufferForOut1 = localC->Constant3;

  /* End of SystemInitialize for SubSystem: '<S60>/Enabled Subsystem' */
  /* End of SystemInitialize for SubSystem: '<S56>/轨迹跟踪点发送' */
  /* End of SystemInitialize for SubSystem: '<S48>/Playing' */

  /* SystemInitialize for Merge: '<S48>/Merge' */
  *rty_Out = 0.0;
}

/* Output and update for function-call system: '<S44>/GotoPlay' */
void TB3_ZeroForceDrag_Teac_GotoPlay(real_T rtu_in, real_T *rty_Out,
  B_GotoPlay_TB3_ZeroForceDrag__T *localB, const ConstB_GotoPlay_TB3_ZeroForce_T
  *localC, DW_GotoPlay_TB3_ZeroForceDrag_T *localDW)
{
  real_T tmp_0;
  uint64_T tmp;
  uint64_T tmp_1;
  int32_T rtb_stepFlag;
  uint32_T qY;
  uint32_T qY_0;
  uint32_T qY_1;
  uint32_T qY_2;

  /* SwitchCase: '<S48>/Switch Case' incorporates:
   *  Constant: '<S57>/Constant'
   *  Constant: '<S61>/Constant'
   *  DataStoreRead: '<S55>/Data Store Read1'
   *  DataStoreRead: '<S56>/Data Store Read1'
   *  DataTypeConversion: '<S60>/Data Type Conversion'
   *  RelationalOperator: '<S57>/Compare'
   *  RelationalOperator: '<S61>/Compare'
   */
  if (rtu_in < 0.0) {
    tmp_0 = ceil(rtu_in);
  } else {
    tmp_0 = floor(rtu_in);
  }

  if (rtIsNaN(tmp_0) || rtIsInf(tmp_0)) {
    tmp_0 = 0.0;
  } else {
    tmp_0 = fmod(tmp_0, 4.294967296E+9);
  }

  switch (tmp_0 < 0.0 ? -(int32_T)(uint32_T)-tmp_0 : (int32_T)(uint32_T)tmp_0) {
   case 1:
    /* Outputs for IfAction SubSystem: '<S48>/GotoPos1' incorporates:
     *  ActionPort: '<S55>/Action Port'
     */
    /* DataStoreWrite: '<S55>/Data Store Write1' incorporates:
     *  Constant: '<S55>/Constant'
     */
    localDW->enTRAJpoints = 1U;

    /* SignalConversion generated from: '<S55>/Out1' incorporates:
     *  Constant: '<S55>/Constant2'
     */
    *rty_Out = 1.0;

    /* DataStoreWrite: '<S55>/Data Store Write6' incorporates:
     *  Constant: '<S55>/Constant1'
     */
    localDW->Reset = 1U;

    /* Outputs for Enabled SubSystem: '<S55>/Enabled Subsystem12' incorporates:
     *  EnablePort: '<S58>/Enable'
     */
    if (ShiJiaostep == 1) {
      /* DataStoreWrite: '<S58>/Data Store Write8' incorporates:
       *  Constant: '<S58>/Constant'
       */
      Ethercomd[0] = 31U;

      /* DataStoreWrite: '<S58>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S58>/Data Store Read'
       *  DataTypeConversion: '<S58>/Data Type Conversion13'
       */
      Ethercomd[1] = SJposition[0];

      /* DataStoreWrite: '<S58>/Data Store Write8' incorporates:
       *  Constant: '<S58>/Constant'
       */
      Ethercomd[5] = 31U;

      /* DataStoreWrite: '<S58>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S58>/Data Store Read'
       *  DataTypeConversion: '<S58>/Data Type Conversion13'
       */
      Ethercomd[6] = SJposition[1];

      /* DataStoreWrite: '<S58>/Data Store Write8' incorporates:
       *  Constant: '<S58>/Constant'
       */
      Ethercomd[10] = 31U;

      /* DataStoreWrite: '<S58>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S58>/Data Store Read'
       *  DataTypeConversion: '<S58>/Data Type Conversion13'
       */
      Ethercomd[11] = SJposition[2];

      /* DataStoreWrite: '<S58>/Data Store Write' incorporates:
       *  Constant: '<S58>/Constant2'
       */
      ShiJiaostep = 2U;
    } else {
      /* Outputs for Enabled SubSystem: '<S55>/Enabled Subsystem13' incorporates:
       *  EnablePort: '<S59>/Enable'
       */
      /* DataStoreWrite: '<S59>/Data Store Write7' incorporates:
       *  Constant: '<S59>/Constant2'
       */
      Ethercomd[0] = 15U;
      Ethercomd[5] = 15U;
      Ethercomd[10] = 15U;

      /* End of Outputs for SubSystem: '<S55>/Enabled Subsystem13' */
    }

    /* End of Outputs for SubSystem: '<S55>/Enabled Subsystem12' */
    /* End of Outputs for SubSystem: '<S48>/GotoPos1' */
    break;

   case 2:
    /* Outputs for IfAction SubSystem: '<S48>/Playing' incorporates:
     *  ActionPort: '<S56>/Action Port'
     */
    /* Outputs for Enabled SubSystem: '<S56>/轨迹跟踪点发送' incorporates:
     *  EnablePort: '<S60>/Enable'
     */
    if (localDW->enTRAJpoints > 0) {
      /* MATLAB Function: '<S60>/MATLAB Function' incorporates:
       *  DataStoreRead: '<S60>/Data Store Read'
       *  DataStoreRead: '<S60>/Data Store Read2'
       *  DataTypeConversion: '<S60>/Data Type Conversion2'
       */
      rtb_stepFlag = 0;
      if (localDW->Reset == 1) {
        localDW->data_temp = 0U;
      }

      tmp_1 = localDW->data_temp * 6UL;
      tmp = tmp_1;
      if (tmp_1 > 4294967295UL) {
        tmp = 4294967295UL;
      }

      qY_2 = (uint32_T)tmp + /*MW:OvSatOk*/ 1U;
      if ((uint32_T)tmp + 1U < (uint32_T)tmp) {
        qY_2 = MAX_uint32_T;
      }

      tmp = tmp_1;
      if (tmp_1 > 4294967295UL) {
        tmp = 4294967295UL;
      }

      qY_1 = (uint32_T)tmp + /*MW:OvSatOk*/ 2U;
      if ((uint32_T)tmp + 2U < (uint32_T)tmp) {
        qY_1 = MAX_uint32_T;
      }

      if (tmp_1 > 4294967295UL) {
        tmp_1 = 4294967295UL;
      }

      qY_0 = (uint32_T)tmp_1 + /*MW:OvSatOk*/ 3U;
      if ((uint32_T)tmp_1 + 3U < (uint32_T)tmp_1) {
        qY_0 = MAX_uint32_T;
      }

      qY = localDW->data_temp + /*MW:OvSatOk*/ 1U;
      if (localDW->data_temp + 1U < localDW->data_temp) {
        qY = MAX_uint32_T;
      }

      localDW->data_temp = qY;
      if (localDW->data_temp == ShiJiaoNumPoints) {
        localDW->data_temp = 0U;
        rtb_stepFlag = 1;
      }

      /* DataStoreWrite: '<S60>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S60>/Data Store Read1'
       *  MATLAB Function: '<S60>/MATLAB Function'
       */
      Ethercomd[1] = SJposition[(int32_T)qY_2 - 1];

      /* DataStoreWrite: '<S60>/Data Store Write8' incorporates:
       *  Constant: '<S60>/Constant'
       */
      Ethercomd[0] = 31U;

      /* DataStoreWrite: '<S60>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S60>/Data Store Read1'
       *  MATLAB Function: '<S60>/MATLAB Function'
       */
      Ethercomd[6] = SJposition[(int32_T)qY_1 - 1];

      /* DataStoreWrite: '<S60>/Data Store Write8' incorporates:
       *  Constant: '<S60>/Constant'
       */
      Ethercomd[5] = 31U;

      /* DataStoreWrite: '<S60>/Data Store Write5' incorporates:
       *  DataStoreRead: '<S60>/Data Store Read1'
       *  MATLAB Function: '<S60>/MATLAB Function'
       */
      Ethercomd[11] = SJposition[(int32_T)qY_0 - 1];

      /* DataStoreWrite: '<S60>/Data Store Write8' incorporates:
       *  Constant: '<S60>/Constant'
       */
      Ethercomd[10] = 31U;

      /* Outputs for Enabled SubSystem: '<S60>/Enabled Subsystem' incorporates:
       *  EnablePort: '<S62>/Enable'
       */
      if (rtb_stepFlag == 1) {
        /* DataStoreWrite: '<S62>/Data Store Write2' incorporates:
         *  Constant: '<S62>/Constant2'
         */
        localDW->enTRAJpoints = 0U;

        /* SignalConversion generated from: '<S62>/Out1' */
        localB->OutportBufferForOut1 = localC->Constant3;

        /* DataStoreWrite: '<S62>/Data Store Write3' incorporates:
         *  Constant: '<S62>/Constant4'
         */
        ShiJiaostep = 1U;
      }

      /* End of Outputs for SubSystem: '<S60>/Enabled Subsystem' */

      /* DataStoreWrite: '<S60>/Data Store Write6' incorporates:
       *  Constant: '<S60>/Constant1'
       *  Constant: '<S61>/Constant'
       *  DataTypeConversion: '<S60>/Data Type Conversion'
       *  RelationalOperator: '<S61>/Compare'
       */
      localDW->Reset = 0U;
    }

    /* End of Outputs for SubSystem: '<S56>/轨迹跟踪点发送' */

    /* SignalConversion generated from: '<S56>/Out1' incorporates:
     *  Constant: '<S61>/Constant'
     *  DataStoreRead: '<S56>/Data Store Read1'
     *  DataTypeConversion: '<S60>/Data Type Conversion'
     *  RelationalOperator: '<S61>/Compare'
     */
    *rty_Out = localB->OutportBufferForOut1;

    /* End of Outputs for SubSystem: '<S48>/Playing' */
    break;
  }

  /* End of SwitchCase: '<S48>/Switch Case' */
}

/* System initialize for atomic system: '<Root>/控制逻辑与算法1' */
void TB3_ZeroForceDrag_Tea_u_ca_Init(void)
{
  TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;
  TB3_ZeroForceDrag_Teaching_DW.is_active_c1_TB3_ZeroForceDrag_ = 0U;
  TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
    TB3_ZeroForc_IN_NO_ACTIVE_CHILD;

  /* SystemInitialize for Chart: '<S4>/Chart' incorporates:
   *  SubSystem: '<S44>/GotoPlay'
   */
  TB3_ZeroForceDrag_GotoPlay_Init(&TB3_ZeroForceDrag_Teaching_B.Merge_h,
    &TB3_ZeroForceDrag_Teaching_B.GotoPlay,
    &TB3_ZeroForceDrag_Teachi_ConstB.GotoPlay,
    &TB3_ZeroForceDrag_Teaching_DW.GotoPlay);

  /* SystemInitialize for Enabled SubSystem: '<S4>/Enabled Subsystem1' */
  /* SystemInitialize for Atomic SubSystem: '<S45>/GetAngleVelocity1' */
  GetAngleVelocity_Init();

  /* End of SystemInitialize for SubSystem: '<S45>/GetAngleVelocity1' */
  /* End of SystemInitialize for SubSystem: '<S4>/Enabled Subsystem1' */
}

/* Output and update for atomic system: '<Root>/控制逻辑与算法1' */
void TB3_ZeroForceDrag_Teaching_u_cl(void)
{
  /* Chart: '<S4>/Chart' incorporates:
   *  DataStoreRead: '<S4>/Data Store Read1'
   *  DataStoreRead: '<S50>/Data Store Read'
   *  DataStoreRead: '<S51>/Data Store Read'
   *  Logic: '<S51>/NOT1'
   *  RelationalOperator: '<S70>/Compare'
   *  RelationalOperator: '<S73>/Compare'
   *  SignalConversion generated from: '<S47>/Out'
   */
  if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 < 16383U) {
    TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1++;
  }

  if (TB3_ZeroForceDrag_Teaching_DW.is_active_c1_TB3_ZeroForceDrag_ == 0U) {
    TB3_ZeroForceDrag_Teaching_DW.is_active_c1_TB3_ZeroForceDrag_ = 1U;
    TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
      TB3_ZeroForceDrag_Teach_IN_Init;
    TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;
  } else {
    switch (TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin) {
     case TB3_ZeroForceDrag_Te_IN_Dynamic:
      if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_B.out = 0.0;
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/DynamicCal' */
        TB3_ZeroForceDrag_Teaching_B.out =
          TB3_ZeroForceDrag_Teachi_ConstB.Constant;

        /* End of Outputs for SubSystem: '<S44>/DynamicCal' */
      }
      break;

     case TB3_ZeroForceDrag_Te_IN_GoToPos:
      if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if ((GUIcomd == 9.0) && (TB3_ZeroForceDrag_Teaching_DW.Gostate ==
                  1.0)) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teac_IN_Stop2;
        TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/GotoPlay' */
        TB3_ZeroForceDrag_Teac_GotoPlay(1.0,
          &TB3_ZeroForceDrag_Teaching_B.Merge_h,
          &TB3_ZeroForceDrag_Teaching_B.GotoPlay,
          &TB3_ZeroForceDrag_Teachi_ConstB.GotoPlay,
          &TB3_ZeroForceDrag_Teaching_DW.GotoPlay);

        /* End of Outputs for SubSystem: '<S44>/GotoPlay' */
        TB3_ZeroForceDrag_Teaching_DW.Gostate =
          TB3_ZeroForceDrag_Teaching_B.Merge_h;
      }
      break;

     case TB3_ZeroForceDrag_Teach_IN_Idle:
      if (GUIcomd == 1.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teac_IN_Start;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S52>/Data Store Write' incorporates:
         *  Constant: '<S52>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      }
      break;

     case TB3_ZeroForceDrag_Teach_IN_Init:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 1000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Idle;

        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_ZeroForceDrag_Teach_ModeSet(1.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     case TB3_ZeroForceDrag__IN_PlayDoing:
      if ((GUIcomd == 5.0) && (TB3_ZeroForceDrag_Teaching_DW.Gostate == 2.0)) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teac_IN_Stop3;
        TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/GotoPlay' */
        TB3_ZeroForceDrag_Teac_GotoPlay(2.0,
          &TB3_ZeroForceDrag_Teaching_B.Merge_h,
          &TB3_ZeroForceDrag_Teaching_B.GotoPlay,
          &TB3_ZeroForceDrag_Teachi_ConstB.GotoPlay,
          &TB3_ZeroForceDrag_Teaching_DW.GotoPlay);

        /* End of Outputs for SubSystem: '<S44>/GotoPlay' */
        TB3_ZeroForceDrag_Teaching_DW.Gostate =
          TB3_ZeroForceDrag_Teaching_B.Merge_h;
      }
      break;

     case TB3_ZeroForceDrag_IN_RunForward:
      if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 4.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_IN_RunInverse;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/RunForwardProces' */
        /* Outputs for Enabled SubSystem: '<S50>/Enabled Subsystem12' incorporates:
         *  EnablePort: '<S71>/Enable'
         */
        if (TB3_ZeroForceDrag_Teaching_DW.PTX) {
          /* DataStoreWrite: '<S71>/Data Store Write8' incorporates:
           *  Constant: '<S71>/Constant'
           */
          Ethercomd[0] = 31U;

          /* DataTypeConversion: '<S71>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  Gain: '<S71>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            JointAbsPos[0]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S71>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  DataTypeConversion: '<S71>/Data Type Conversion13'
           *  DataTypeConversion: '<S71>/Data Type Conversion14'
           */
          Ethercomd[1] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S71>/Data Store Write8' incorporates:
           *  Constant: '<S71>/Constant'
           */
          Ethercomd[5] = 31U;

          /* DataTypeConversion: '<S71>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  Gain: '<S71>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            JointAbsPos[2]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S71>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  DataTypeConversion: '<S71>/Data Type Conversion13'
           *  DataTypeConversion: '<S71>/Data Type Conversion14'
           */
          Ethercomd[6] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S71>/Data Store Write8' incorporates:
           *  Constant: '<S71>/Constant'
           */
          Ethercomd[10] = 31U;

          /* DataTypeConversion: '<S71>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  Gain: '<S71>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            JointAbsPos[4]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S71>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S71>/Data Store Read6'
           *  DataTypeConversion: '<S71>/Data Type Conversion13'
           *  DataTypeConversion: '<S71>/Data Type Conversion14'
           */
          Ethercomd[11] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S71>/消息状态' incorporates:
           *  Constant: '<S71>/Constant1'
           */
          TB3_ZeroForceDrag_Teaching_DW.PTX = false;
        } else {
          /* Outputs for Enabled SubSystem: '<S50>/Enabled Subsystem13' incorporates:
           *  EnablePort: '<S72>/Enable'
           */
          /* DataStoreWrite: '<S72>/Data Store Write7' incorporates:
           *  Constant: '<S72>/Constant2'
           */
          Ethercomd[0] = 15U;
          Ethercomd[5] = 15U;
          Ethercomd[10] = 15U;

          /* End of Outputs for SubSystem: '<S50>/Enabled Subsystem13' */
        }

        /* End of Outputs for SubSystem: '<S50>/Enabled Subsystem12' */
        /* End of Outputs for SubSystem: '<S44>/RunForwardProces' */
      }
      break;

     case TB3_ZeroForceDrag_IN_RunInverse:
      if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 3.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_IN_RunForward;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/RunInverseProces' */
        /* Outputs for Enabled SubSystem: '<S51>/Enabled Subsystem1' incorporates:
         *  EnablePort: '<S74>/Enable'
         */
        if (!TB3_ZeroForceDrag_Teaching_DW.PTX) {
          /* DataStoreWrite: '<S74>/Data Store Write7' incorporates:
           *  Constant: '<S74>/Constant'
           */
          Ethercomd[0] = 15U;
          Ethercomd[5] = 15U;
          Ethercomd[10] = 15U;
        } else {
          /* Outputs for Enabled SubSystem: '<S51>/Subsystem1' incorporates:
           *  EnablePort: '<S75>/Enable'
           */
          /* DataStoreRead: '<S77>/Data Store Read1' */
          for (TB3_ZeroForceDrag_Teaching_B.i = 0;
               TB3_ZeroForceDrag_Teaching_B.i < 6;
               TB3_ZeroForceDrag_Teaching_B.i++) {
            TB3_ZeroForceDrag_Teaching_B.DataStoreRead1_h[TB3_ZeroForceDrag_Teaching_B.i]
              = PosXYZ[TB3_ZeroForceDrag_Teaching_B.i << 1];
          }

          /* End of DataStoreRead: '<S77>/Data Store Read1' */

          /* Outputs for Atomic SubSystem: '<S77>/六自由度逆解（解析解）' */
          InverseSolverMDH();

          /* End of Outputs for SubSystem: '<S77>/六自由度逆解（解析解）' */

          /* DataStoreWrite: '<S77>/Data Store Write' incorporates:
           *  Gain: '<S77>/Gain'
           */
          JointAbsPos[0] = InverseSolverMDH_B.Selector1[0];
          JointAbsPos[2] = InverseSolverMDH_B.Selector1[1];
          JointAbsPos[4] = -InverseSolverMDH_B.Selector1[2];

          /* Outputs for Enabled SubSystem: '<S75>/Subsystem' incorporates:
           *  EnablePort: '<S76>/Enable'
           */
          /* DataStoreWrite: '<S76>/Data Store Write8' incorporates:
           *  Constant: '<S76>/Constant2'
           */
          Ethercomd[0] = 31U;

          /* DataTypeConversion: '<S76>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  Gain: '<S76>/Gain'
           *  Gain: '<S76>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            -JointAbsPos[0]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S76>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  DataTypeConversion: '<S76>/Data Type Conversion13'
           *  DataTypeConversion: '<S76>/Data Type Conversion14'
           */
          Ethercomd[1] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S76>/Data Store Write8' incorporates:
           *  Constant: '<S76>/Constant2'
           */
          Ethercomd[5] = 31U;

          /* DataTypeConversion: '<S76>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  Gain: '<S76>/Gain'
           *  Gain: '<S76>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            -JointAbsPos[2]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S76>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  DataTypeConversion: '<S76>/Data Type Conversion13'
           *  DataTypeConversion: '<S76>/Data Type Conversion14'
           */
          Ethercomd[6] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S76>/Data Store Write8' incorporates:
           *  Constant: '<S76>/Constant2'
           */
          Ethercomd[10] = 31U;

          /* DataTypeConversion: '<S76>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  Gain: '<S76>/Gain'
           *  Gain: '<S76>/Gain1'
           */
          TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor(1456.3555555555556 *
            -JointAbsPos[4]);
          if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm) || rtIsInf
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
          } else {
            TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
              (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S76>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S76>/Data Store Read6'
           *  DataTypeConversion: '<S76>/Data Type Conversion13'
           *  DataTypeConversion: '<S76>/Data Type Conversion14'
           */
          Ethercomd[11] = (uint32_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
            -(int32_T)(uint32_T)-TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)
            (uint32_T)TB3_ZeroForceDrag_Teaching_B.Gain_jm);

          /* DataStoreWrite: '<S76>/消息状态' incorporates:
           *  Constant: '<S76>/Constant1'
           */
          TB3_ZeroForceDrag_Teaching_DW.PTX = false;

          /* End of Outputs for SubSystem: '<S75>/Subsystem' */
          /* End of Outputs for SubSystem: '<S51>/Subsystem1' */
        }

        /* End of Outputs for SubSystem: '<S51>/Enabled Subsystem1' */
        /* End of Outputs for SubSystem: '<S44>/RunInverseProces' */
      }
      break;

     case TB3_ZeroForceDrag_Teac_IN_Start:
      if (GUIcomd == 5.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Te_IN_GoToPos;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
        TB3_ZeroForceDrag_Teaching_DW.Gostate = 0.0;
      } else if (GUIcomd == 2.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teach_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        TB3_ZeroForceDrag_Te_StopProces();

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 3.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_IN_RunForward;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else if (GUIcomd == 4.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_IN_RunInverse;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        if (GUIcomd == 11.0) {
          TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
            TB3_ZeroForceDrag_Teac_IN_Stop1;
          TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

          /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
          TB3_ZeroForceDrag_Te_StopProces();

          /* End of Outputs for SubSystem: '<S44>/StopProces' */
        }
      }
      break;

     case TB3_ZeroForceDrag_Tea_IN_Start1:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 9000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Te_IN_Dynamic;

        /* Outputs for Function Call SubSystem: '<S44>/Teaching_Step' */
        /* DataStoreWrite: '<S54>/Data Store Write' incorporates:
         *  Constant: '<S54>/Constant2'
         */
        ShiJiaoNumPoints = 0U;

        /* DataStoreWrite: '<S54>/Data Store Write2' incorporates:
         *  Constant: '<S54>/Constant3'
         */
        ShiJiaostep = 0U;

        /* End of Outputs for SubSystem: '<S44>/Teaching_Step' */
      }
      break;

     case TB3_ZeroForceDrag_Tea_IN_Start2:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 9000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag__IN_PlayDoing;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
        TB3_ZeroForceDrag_Teaching_DW.Gostate = 0.0;
      }
      break;

     case TB3_ZeroForceDrag_Tea_IN_Start3:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 9000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Te_IN_GoToPos;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S46>/Data Store Write8' incorporates:
         *  Constant: '<S46>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
        TB3_ZeroForceDrag_Teaching_DW.Gostate = 0.0;
      }
      break;

     case TB3_ZeroForceDrag_Teach_IN_Stop:
      if (GUIcomd == 1.0) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Teac_IN_Start;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S52>/Data Store Write' incorporates:
         *  Constant: '<S52>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_ZeroForceDrag_Teach_ModeSet(1.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     case TB3_ZeroForceDrag_Teac_IN_Stop1:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 2000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Tea_IN_Start1;
        TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S52>/Data Store Write' incorporates:
         *  Constant: '<S52>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_ZeroForceDrag_Teach_ModeSet(10.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     case TB3_ZeroForceDrag_Teac_IN_Stop2:
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 2000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Tea_IN_Start2;
        TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S52>/Data Store Write' incorporates:
         *  Constant: '<S52>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_ZeroForceDrag_Teach_ModeSet(8.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     default:
      /* case IN_Stop3: */
      if (TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 >= 2000U) {
        TB3_ZeroForceDrag_Teaching_DW.is_c1_TB3_ZeroForceDrag_Teachin =
          TB3_ZeroForceDrag_Tea_IN_Start3;
        TB3_ZeroForceDrag_Teaching_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S52>/Data Store Write' incorporates:
         *  Constant: '<S52>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_ZeroForceDrag_Teach_ModeSet(8.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;
    }
  }

  /* End of Chart: '<S4>/Chart' */

  /* Outputs for Enabled SubSystem: '<S4>/Enabled Subsystem1' incorporates:
   *  EnablePort: '<S45>/Enable'
   */
  if (TB3_ZeroForceDrag_Teaching_B.out > 0.0) {
    /* Outputs for Atomic SubSystem: '<S45>/GetAngleVelocity1' */
    GetAngleVelocity();

    /* End of Outputs for SubSystem: '<S45>/GetAngleVelocity1' */

    /* DataStoreWrite: '<S45>/各关节角度' */
    TB3_ZeroForceDrag_Teaching_DW.q[0] = TB3_ZeroForceDrag_Teaching_B.Add7;
    TB3_ZeroForceDrag_Teaching_DW.q[1] = TB3_ZeroForceDrag_Teaching_B.Add13;
    TB3_ZeroForceDrag_Teaching_DW.q[2] = TB3_ZeroForceDrag_Teaching_B.Add10;

    /* DataStoreWrite: '<S45>/各关节速度' */
    TB3_ZeroForceDrag_Teaching_DW.dq[0] = TB3_ZeroForceDrag_Teaching_B.Sum[0];
    TB3_ZeroForceDrag_Teaching_DW.dq[1] = TB3_ZeroForceDrag_Teaching_B.Sum[1];
    TB3_ZeroForceDrag_Teaching_DW.dq[2] = TB3_ZeroForceDrag_Teaching_B.Sum[2];

    /* Outputs for Atomic SubSystem: '<S45>/Compensate1' */
    Compensate();

    /* End of Outputs for SubSystem: '<S45>/Compensate1' */

    /* Saturate: '<S89>/限幅' */
    if (TB3_ZeroForceDrag_Teaching_B.Add13 > 0.42) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.42;
    } else if (TB3_ZeroForceDrag_Teaching_B.Add13 < -0.42) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = -0.42;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = TB3_ZeroForceDrag_Teaching_B.Add13;
    }

    /* End of Saturate: '<S89>/限幅' */

    /* Gain: '<S89>/Gain' */
    TB3_ZeroForceDrag_Teaching_B.Gain_f = -7462.686567164179 *
      TB3_ZeroForceDrag_Teaching_B.Gain_jm;

    /* Saturate: '<S88>/限幅' */
    if (TB3_ZeroForceDrag_Teaching_B.Add7 > 0.706) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.706;
    } else if (TB3_ZeroForceDrag_Teaching_B.Add7 < -0.706) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = -0.706;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = TB3_ZeroForceDrag_Teaching_B.Add7;
    }

    /* End of Saturate: '<S88>/限幅' */

    /* Gain: '<S88>/Gain' */
    TB3_ZeroForceDrag_Teaching_B.Gain_fu = 2000.0 *
      TB3_ZeroForceDrag_Teaching_B.Gain_jm;

    /* Saturate: '<S87>/限幅' */
    if (TB3_ZeroForceDrag_Teaching_B.Add10 > 0.706) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.706;
    } else if (TB3_ZeroForceDrag_Teaching_B.Add10 < -0.706) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = -0.706;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = TB3_ZeroForceDrag_Teaching_B.Add10;
    }

    /* End of Saturate: '<S87>/限幅' */

    /* Gain: '<S87>/Gain' */
    TB3_ZeroForceDrag_Teaching_B.Gain_jm *= 2000.0;

    /* DataStoreWrite: '<S87>/上位机监控窗口——参数3' incorporates:
     *  Gain: '<S87>/Gain1'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[6] = 101.0 *
      TB3_ZeroForceDrag_Teaching_B.Gain_jm;

    /* DataStoreWrite: '<S88>/上位机监控窗口——参数3' incorporates:
     *  Gain: '<S88>/Gain1'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[7] = 101.0 *
      TB3_ZeroForceDrag_Teaching_B.Gain_fu;

    /* DataStoreWrite: '<S89>/上位机监控窗口——参数3' incorporates:
     *  Gain: '<S89>/Gain1'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[8] = 101.0 *
      TB3_ZeroForceDrag_Teaching_B.Gain_f;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数1' incorporates:
     *  DataStoreRead: '<S45>/dq1'
     *  Gain: '<S45>/Gain1'
     *  Gain: '<S45>/Gain3'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[3] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.dq[0] * -1000.0;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数3' incorporates:
     *  DataStoreRead: '<S45>/q1'
     *  Gain: '<S45>/Gain'
     *  Gain: '<S45>/Gain2'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[0] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.q[0] * -1000.0;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数1' incorporates:
     *  DataStoreRead: '<S45>/dq1'
     *  Gain: '<S45>/Gain1'
     *  Gain: '<S45>/Gain3'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[4] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.dq[1] * -1000.0;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数3' incorporates:
     *  DataStoreRead: '<S45>/q1'
     *  Gain: '<S45>/Gain'
     *  Gain: '<S45>/Gain2'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[1] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.q[1] * -1000.0;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数1' incorporates:
     *  DataStoreRead: '<S45>/dq1'
     *  Gain: '<S45>/Gain1'
     *  Gain: '<S45>/Gain3'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[5] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.dq[2] * -1000.0;

    /* DataStoreWrite: '<S45>/上位机监控窗口1~3——参数3' incorporates:
     *  DataStoreRead: '<S45>/q1'
     *  Gain: '<S45>/Gain'
     *  Gain: '<S45>/Gain2'
     */
    TB3_ZeroForceDrag_Teaching_DW.SendGUI_params[2] = 57.295779513082323 *
      TB3_ZeroForceDrag_Teaching_DW.q[2] * -1000.0;

    /* DataTypeConversion: '<S87>/Data Type Conversion2' */
    TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor
      (TB3_ZeroForceDrag_Teaching_B.Gain_jm);
    if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
        (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 65536.0);
    }

    /* DataStoreWrite: '<S87>/Data Store Write2' incorporates:
     *  DataTypeConversion: '<S87>/Data Type Conversion2'
     *  DataTypeConversion: '<S87>/Data Type Conversion3'
     */
    Ethercomd[3] = (uint16_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
      (int32_T)(int16_T)-(int16_T)(uint16_T)
      -TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)(int16_T)(uint16_T)
      TB3_ZeroForceDrag_Teaching_B.Gain_jm);

    /* DataTypeConversion: '<S88>/Data Type Conversion2' */
    TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor
      (TB3_ZeroForceDrag_Teaching_B.Gain_fu);
    if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
        (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 65536.0);
    }

    /* DataStoreWrite: '<S88>/Data Store Write2' incorporates:
     *  DataTypeConversion: '<S88>/Data Type Conversion2'
     *  DataTypeConversion: '<S88>/Data Type Conversion3'
     */
    Ethercomd[8] = (uint16_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
      (int32_T)(int16_T)-(int16_T)(uint16_T)
      -TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)(int16_T)(uint16_T)
      TB3_ZeroForceDrag_Teaching_B.Gain_jm);

    /* DataTypeConversion: '<S89>/Data Type Conversion2' */
    TB3_ZeroForceDrag_Teaching_B.Gain_jm = floor
      (TB3_ZeroForceDrag_Teaching_B.Gain_f);
    if (rtIsNaN(TB3_ZeroForceDrag_Teaching_B.Gain_jm)) {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = 0.0;
    } else {
      TB3_ZeroForceDrag_Teaching_B.Gain_jm = fmod
        (TB3_ZeroForceDrag_Teaching_B.Gain_jm, 65536.0);
    }

    /* DataStoreWrite: '<S89>/Data Store Write2' incorporates:
     *  DataTypeConversion: '<S89>/Data Type Conversion2'
     *  DataTypeConversion: '<S89>/Data Type Conversion3'
     */
    Ethercomd[13] = (uint16_T)(TB3_ZeroForceDrag_Teaching_B.Gain_jm < 0.0 ?
      (int32_T)(int16_T)-(int16_T)(uint16_T)
      -TB3_ZeroForceDrag_Teaching_B.Gain_jm : (int32_T)(int16_T)(uint16_T)
      TB3_ZeroForceDrag_Teaching_B.Gain_jm);

    /* Outputs for Enabled SubSystem: '<S45>/Enabled Subsystem' incorporates:
     *  EnablePort: '<S85>/Enable'
     */
    /* Logic: '<S45>/AND' incorporates:
     *  Constant: '<S81>/Constant'
     *  Constant: '<S82>/Constant'
     *  Constant: '<S83>/Constant'
     *  DataStoreRead: '<S45>/Data Store Read'
     *  DataStoreRead: '<S45>/Data Store Read1'
     *  Logic: '<S45>/OR'
     *  RelationalOperator: '<S81>/Compare'
     *  RelationalOperator: '<S82>/Compare'
     *  RelationalOperator: '<S83>/Compare'
     */
    if (((GUIcomd == 7.0) || (GUIcomd == 8.0)) && (ShiJiaostep == 0)) {
      /* DataStoreWrite: '<S85>/Data Store Write' incorporates:
       *  DataStoreRead: '<S85>/Data Store Read'
       */
      zero[1] = Etherfeed[1];
      zero[5] = Etherfeed[5];
      zero[9] = Etherfeed[9];
      for (TB3_ZeroForceDrag_Teaching_B.i = 0; TB3_ZeroForceDrag_Teaching_B.i <
           6; TB3_ZeroForceDrag_Teaching_B.i++) {
        /* DataStoreRead: '<S85>/Data Store Read2' */
        TB3_ZeroForceDrag_Teaching_B.DataStoreRead2[TB3_ZeroForceDrag_Teaching_B.i]
          = zero[(TB3_ZeroForceDrag_Teaching_B.i << 2) + 1];
      }

      /* DataStoreRead: '<S85>/Data Store Read1' */
      TB3_ZeroForceDrag_Teaching_B.DataStoreRead1 = GUIcomd;

      /* S-Function (sjdata_store): '<S85>/PTP' incorporates:
       *  Constant: '<S85>/Constant'
       */
      sjdata_store_Outputs_wrapper(&TB3_ZeroForceDrag_Teaching_B.DataStoreRead2
        [0], &TB3_ZeroForceDrag_Teachi_ConstP.Constant_Value_e,
        &TB3_ZeroForceDrag_Teaching_B.DataStoreRead1,
        &TB3_ZeroForceDrag_Teaching_B.PTP);

      /* Outputs for Enabled SubSystem: '<S85>/Subsystem' incorporates:
       *  EnablePort: '<S93>/Enable'
       */
      if (TB3_ZeroForceDrag_Teaching_B.PTP > 0) {
        /* DataStoreWrite: '<S93>/Data Store Write1' incorporates:
         *  Constant: '<S93>/Constant1'
         */
        ShiJiaostep = 1U;

        /* DataStoreWrite: '<S93>/Data Store Write' */
        ShiJiaoNumPoints = TB3_ZeroForceDrag_Teaching_B.PTP;
      }

      /* End of Outputs for SubSystem: '<S85>/Subsystem' */
    }

    /* End of Logic: '<S45>/AND' */
    /* End of Outputs for SubSystem: '<S45>/Enabled Subsystem' */
  }

  /* End of Outputs for SubSystem: '<S4>/Enabled Subsystem1' */
}

/* Output and update for atomic system: '<Root>/获取关节反馈数据' */
void TB3_ZeroForceDrag_Teaching_u_m(void)
{
  /* user code (Output function Body) */

  /* System '<Root>/获取关节反馈数据' */
  shm_read(&shm_recv, shared[0], sem_slave_recv);
  static uint32 msgppcount = 0;
  for (msgppcount = 0; msgppcount < 3 && shm_joint_recv; msgppcount++) {
    Etherfeed[msgppcount * 4 + 0] = shm_joint_recv[msgppcount].
      pdo_val.status_word;
    Etherfeed[msgppcount * 4 + 1] = shm_joint_recv[msgppcount].
      pdo_val.actual_pos;
    Etherfeed[msgppcount * 4 + 2] = shm_joint_recv[msgppcount].
      pdo_val.actual_vel;
    Etherfeed[msgppcount * 4 + 3] = shm_joint_recv[msgppcount].
      pdo_val.actual_torq;

    // printf("[%d]pos:%d\n",msgppcount,shm_joint_recv[msgppcount].pdo_val.actual_pos);
  }

  /* DataStoreWrite: '<S5>/Data Store Write6' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read'
   *  DataTypeConversion: '<S5>/Data Type Conversion13'
   *  DataTypeConversion: '<S5>/Data Type Conversion3'
   *  Gain: '<S5>/Gain18'
   *  Gain: '<S5>/Gain9'
   */
  JointAbsPos[1] = 0.0006866455078125 * (real_T)(int32_T)Etherfeed[1];

  /* DataStoreWrite: '<S5>/Data Store Write7' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read2'
   *  DataTypeConversion: '<S5>/Data Type Conversion14'
   *  DataTypeConversion: '<S5>/Data Type Conversion4'
   *  Gain: '<S5>/Gain1'
   *  Gain: '<S5>/Gain10'
   */
  JointVeloc[1] = 0.0006866455078125 * (real_T)(int32_T)Etherfeed[2];

  /* DataStoreWrite: '<S5>/Data Store Write6' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read'
   *  DataTypeConversion: '<S5>/Data Type Conversion13'
   *  DataTypeConversion: '<S5>/Data Type Conversion3'
   *  Gain: '<S5>/Gain18'
   *  Gain: '<S5>/Gain9'
   */
  JointAbsPos[3] = 0.0006866455078125 * (real_T)(int32_T)Etherfeed[5];

  /* DataStoreWrite: '<S5>/Data Store Write7' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read2'
   *  DataTypeConversion: '<S5>/Data Type Conversion14'
   *  DataTypeConversion: '<S5>/Data Type Conversion4'
   *  Gain: '<S5>/Gain1'
   *  Gain: '<S5>/Gain10'
   */
  JointVeloc[3] = 0.0006866455078125 * (real_T)(int32_T)Etherfeed[6];

  /* DataStoreWrite: '<S5>/Data Store Write6' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read'
   *  DataTypeConversion: '<S5>/Data Type Conversion13'
   *  DataTypeConversion: '<S5>/Data Type Conversion3'
   *  Gain: '<S5>/Gain18'
   *  Gain: '<S5>/Gain9'
   */
  JointAbsPos[5] = -(0.0006866455078125 * (real_T)(int32_T)Etherfeed[9]);

  /* DataStoreWrite: '<S5>/Data Store Write7' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read2'
   *  DataTypeConversion: '<S5>/Data Type Conversion14'
   *  DataTypeConversion: '<S5>/Data Type Conversion4'
   *  Gain: '<S5>/Gain1'
   *  Gain: '<S5>/Gain10'
   */
  JointVeloc[5] = -(0.0006866455078125 * (real_T)(int32_T)Etherfeed[10]);

  /* DataStoreWrite: '<S5>/Data Store Write1' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read1'
   *  DataTypeConversion: '<S5>/Data Type Conversion1'
   *  DataTypeConversion: '<S5>/Data Type Conversion2'
   *  Gain: '<S5>/Gain2'
   */
  JointTorque[1] = 0.051005 * (real_T)(int16_T)Etherfeed[3];
  JointTorque[3] = 0.051005 * (real_T)(int16_T)Etherfeed[7];

  /* DataStoreWrite: '<S5>/Data Store Write2' incorporates:
   *  DataStoreRead: '<S5>/Data Store Read7'
   *  DataTypeConversion: '<S5>/Data Type Conversion11'
   *  DataTypeConversion: '<S5>/Data Type Conversion12'
   *  Gain: '<S5>/Gain3'
   */
  JointTorque[5] = -0.013534000000000001 * (real_T)(int16_T)Etherfeed[11];
}

/* Model step function */
void TB3_ZeroForceDrag_Teaching_step(void)
{
  /* Outputs for Atomic SubSystem: '<Root>/上位机通信1' */
  TB3_ZeroForceDrag_Teaching_u();

  /* End of Outputs for SubSystem: '<Root>/上位机通信1' */

  /* Outputs for Atomic SubSystem: '<Root>/控制逻辑与算法1' */
  TB3_ZeroForceDrag_Teaching_u_cl();

  /* End of Outputs for SubSystem: '<Root>/控制逻辑与算法1' */

  /* Outputs for Atomic SubSystem: '<Root>/获取关节反馈数据' */
  TB3_ZeroForceDrag_Teaching_u_m();

  /* End of Outputs for SubSystem: '<Root>/获取关节反馈数据' */

  /* Outputs for Atomic SubSystem: '<Root>/发送关节控制命令1' */
  TB3_ZeroForceDrag_Teaching_u_l();

  /* End of Outputs for SubSystem: '<Root>/发送关节控制命令1' */
}

/* Model initialize function */
void TB3_ZeroForceDrag_Teaching_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize error status */
  rtmSetErrorStatus(TB3_ZeroForceDrag_Teaching_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &TB3_ZeroForceDrag_Teaching_B), 0,
                sizeof(B_TB3_ZeroForceDrag_Teaching_T));

  /* states (dwork) */
  (void) memset((void *)&TB3_ZeroForceDrag_Teaching_DW, 0,
                sizeof(DW_TB3_ZeroForceDrag_Teaching_T));

  /* exported global states */
  (void) memset(&TorqueJointSensor, 0,
                6U*sizeof(real_T));
  (void) memset(&Send_GUIdata, 0,
                21U*sizeof(real_T));
  GUIcomd = 0.0;
  (void) memset(&JointAbsPos, 0,
                14U*sizeof(real_T));
  (void) memset(&JointVeloc, 0,
                14U*sizeof(real_T));
  (void) memset(&JointTorque, 0,
                14U*sizeof(real_T));
  (void) memset(&PosXYZ, 0,
                14U*sizeof(real_T));
  (void) memset(&Jdata, 0,
                42U*sizeof(real_T));
  (void) memset(&SixAxisForceSensor, 0,
                6U*sizeof(real32_T));
  (void) memset(&zero, 0,
                24U*sizeof(uint32_T));
  (void) memset(&Ethercomd, 0,
                15U*sizeof(uint32_T));
  (void) memset(&Etherfeed, 0,
                12U*sizeof(uint32_T));
  (void) memset(&Gripper, 0,
                4U*sizeof(uint32_T));
  ShiJiaostep = 0U;
  ShiJiaoNumPoints = 0U;

  /* Initialize subsystem data */
  InverseSolverMDH_initialize();

  /* user code (Initialize function Body) */

  /* System '<Root>' */
  shmaddr[0] = init_shm(&shmid[0],SHM_PATH_A,sizeof(ShmQueue), SHM_FLAG_A);
  shmaddr[1] = init_shm(&shmid[1],SHM_PATH_B,sizeof(ShmQueue), SHM_FLAG_B);
  shared[0] = (ShmQueue *)shmaddr[0];
  shared[1] = (ShmQueue *)shmaddr[1];
  sem_slave_send = sem_open("sem_master_recv", O_CREAT, 0666, 0);
  sem_slave_recv = sem_open("sem_master_send", O_CREAT, 0666, 0);
  int shm_offset = 0;

  //load_robot_config(&g_robot_config);
  //if (JOINTS_NUM) {
  shm_joint_send = shm_send.cache + shm_offset;
  shm_joint_recv = shm_recv.cache + shm_offset;
  shm_offset += 3 * sizeof(ShmInfo_Joint);

  //}
  //if (GRIP_NUM) {
  shm_io_send = shm_send.cache + shm_offset;
  shm_io_recv = shm_recv.cache + shm_offset;
  shm_offset += 1 * sizeof(ShmInfo_IO);

  //}

  /* SystemInitialize for Atomic SubSystem: '<Root>/上位机通信1' */
  TB3_ZeroForceDrag_Teachi_u_Init();

  /* End of SystemInitialize for SubSystem: '<Root>/上位机通信1' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/控制逻辑与算法1' */
  TB3_ZeroForceDrag_Tea_u_ca_Init();

  /* End of SystemInitialize for SubSystem: '<Root>/控制逻辑与算法1' */
}

/* Model terminate function */
void TB3_ZeroForceDrag_Teaching_terminate(void)
{
  /* user code (Terminate function Body) */

  /* System '<Root>' */
  if (shmaddr[0] != NULL) {
    if (shmdt(shmaddr[0]) < 0) {
      perror("shmdt ralay fail\n");
    }
  }

  if (shmaddr[1] != NULL) {
    if (shmdt(shmaddr[1]) < 0) {
      perror("shmdt ralay fail\n");
    }
  }

  if (sem_slave_send != NULL) {
    sem_close(sem_slave_send);
    sem_unlink("sem_master_recv");
  }

  if (sem_slave_recv != NULL) {
    sem_close(sem_slave_recv);
    sem_unlink("sem_master_send");
  }

  /* Terminate for Atomic SubSystem: '<Root>/上位机通信1' */
  TB3_ZeroForceDrag_Teachi_u_Term();

  /* End of Terminate for SubSystem: '<Root>/上位机通信1' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
