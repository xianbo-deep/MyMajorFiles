/*
 * File: TB3_PTPPTecat.c
 *
 * Code generated for Simulink model 'TB3_PTPPTecat'.
 *
 * Model version                  : 5.295
 * Simulink Coder version         : 9.4 (R2020b) 29-Jul-2020
 * C/C++ source code generated on : Mon Apr 28 19:25:07 2025
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "TB3_PTPPTecat.h"
#include "TB3_PTPPTecat_private.h"

/* Named constants for Chart: '<S4>/Chart' */
#define TB3_PTPPTeca_IN_NO_ACTIVE_CHILD ((uint8_T)0U)
#define TB3_PTPPTecat_IN_GoToPos       ((uint8_T)1U)
#define TB3_PTPPTecat_IN_Idle1         ((uint8_T)2U)
#define TB3_PTPPTecat_IN_Init          ((uint8_T)3U)
#define TB3_PTPPTecat_IN_PlayDoing     ((uint8_T)4U)
#define TB3_PTPPTecat_IN_RunForward    ((uint8_T)5U)
#define TB3_PTPPTecat_IN_RunInverse    ((uint8_T)6U)
#define TB3_PTPPTecat_IN_Start         ((uint8_T)7U)
#define TB3_PTPPTecat_IN_Start1        ((uint8_T)8U)
#define TB3_PTPPTecat_IN_Start2        ((uint8_T)9U)
#define TB3_PTPPTecat_IN_Stop          ((uint8_T)10U)
#define TB3_PTPPTecat_IN_Stop2         ((uint8_T)11U)
#define TB3_PTPPTecat_IN_Stop3         ((uint8_T)12U)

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
real_T Send_GUIdata[21];               /* '<Root>/Data Store Memory1' */
real_T GUIcomd;                        /* '<Root>/Data Store Memory19' */
real_T JointAbsPos[14];                /* '<Root>/Data Store Memory2' */
real_T JointVeloc[14];                 /* '<Root>/Data Store Memory3' */
real_T JointTorque[14];                /* '<Root>/Data Store Memory4' */
real_T PosXYZ[14];                     /* '<Root>/Data Store Memory5' */
real_T Jdata[42];                      /* '<Root>/Data Store Memory6' */
real_T TorqueJointSensor[6];           /* '<Root>/Data Store Memory9' */
real32_T SixAxisForceSensor[6];        /* '<Root>/Data Store Memory8' */
uint32_T Ethercomd[15];                /* '<Root>/Data Store Memory20' */
uint32_T Etherfeed[12];                /* '<Root>/Data Store Memory21' */
uint32_T Gripper[4];                   /* '<Root>/Data Store Memory7' */

/* Block signals (default storage) */
B_TB3_PTPPTecat_T TB3_PTPPTecat_B;

/* Block states (default storage) */
DW_TB3_PTPPTecat_T TB3_PTPPTecat_DW;

/* Real-time model */
static RT_MODEL_TB3_PTPPTecat_T TB3_PTPPTecat_M_;
RT_MODEL_TB3_PTPPTecat_T *const TB3_PTPPTecat_M = &TB3_PTPPTecat_M_;

/* System initialize for atomic system: '<Root>/上位机通信' */
void TB3_PTPPTecat_u_Init(void)
{
  /* SystemInitialize for Enabled SubSystem: '<S2>/  1' */

  /* Start for S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
  cs_udp_init((&TB3_PTPPTecat_DW.CSCommUDPSend_DSTATE[0]), "192.168.1.99",
              26000U, "192.168.1.2", 25250U);

  /* End of SystemInitialize for SubSystem: '<S2>/  1' */

  /* SystemInitialize for Enabled SubSystem: '<S2>/Subsystem1' */

  /* Start for S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
  cs_udp_init((&TB3_PTPPTecat_DW.CSCommUDPRecv1_DSTATE[0]), "192.168.1.99",
              26000U, "192.168.1.2", 25250U);

  /* End of SystemInitialize for SubSystem: '<S2>/Subsystem1' */
}

/* Output and update for atomic system: '<Root>/上位机通信' */
void TB3_PTPPTecat_u(void)
{
  real_T tmp;
  int32_T i;
  uint32_T rtb_Add_a;
  uint32_T rtb_Add_an;
  uint32_T rtb_Add_e;
  uint32_T rtb_Add_k;
  uint32_T rtb_Add_ls;
  uint32_T rtb_Add_m;
  uint32_T rtb_Add_nk;
  uint32_T rtb_Add_p;

  /* Outputs for Enabled SubSystem: '<S2>/  1' incorporates:
   *  EnablePort: '<S6>/Enable'
   */
  /* Switch: '<S2>/Switch' incorporates:
   *  UnitDelay: '<S8>/Output'
   */
  if (TB3_PTPPTecat_DW.Output_DSTATE <= 0) {
    /* DataStoreWrite: '<S10>/Data Store Write3' incorporates:
     *  DataStoreRead: '<S10>/Data Store Read'
     *  DataTypeConversion: '<S10>/Data Type Conversion13'
     *  Gain: '<S10>/Gain9'
     */
    Send_GUIdata[18] = -(real_T)Etherfeed[1];

    /* DataStoreWrite: '<S11>/Data Store Write1' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read'
     *  Gain: '<S11>/Gain'
     *  Gain: '<S11>/Gain3'
     */
    Send_GUIdata[0] = -(1000.0 * JointAbsPos[1]);

    /* DataStoreWrite: '<S11>/Data Store Write5' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read2'
     *  Gain: '<S11>/Gain2'
     */
    Send_GUIdata[6] = 1000.0 * JointTorque[1];

    /* DataStoreWrite: '<S11>/Data Store Write4' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read8'
     *  Gain: '<S11>/Gain1'
     */
    Send_GUIdata[3] = 1000.0 * JointVeloc[1];

    /* DataStoreWrite: '<S10>/Data Store Write3' incorporates:
     *  DataStoreRead: '<S10>/Data Store Read'
     *  DataTypeConversion: '<S10>/Data Type Conversion13'
     *  Gain: '<S10>/Gain9'
     */
    Send_GUIdata[19] = -(real_T)Etherfeed[5];

    /* DataStoreWrite: '<S11>/Data Store Write1' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read'
     *  Gain: '<S11>/Gain'
     *  Gain: '<S11>/Gain3'
     */
    Send_GUIdata[1] = -(1000.0 * JointAbsPos[3]);

    /* DataStoreWrite: '<S11>/Data Store Write5' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read2'
     *  Gain: '<S11>/Gain2'
     */
    Send_GUIdata[7] = 1000.0 * JointTorque[3];

    /* DataStoreWrite: '<S11>/Data Store Write4' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read8'
     *  Gain: '<S11>/Gain1'
     */
    Send_GUIdata[4] = 1000.0 * JointVeloc[3];

    /* DataStoreWrite: '<S10>/Data Store Write3' incorporates:
     *  DataStoreRead: '<S10>/Data Store Read'
     *  DataTypeConversion: '<S10>/Data Type Conversion13'
     *  Gain: '<S10>/Gain9'
     */
    Send_GUIdata[20] = Etherfeed[9];

    /* DataStoreWrite: '<S11>/Data Store Write1' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read'
     *  Gain: '<S11>/Gain'
     *  Gain: '<S11>/Gain3'
     */
    Send_GUIdata[2] = -(1000.0 * JointAbsPos[5]);

    /* DataStoreWrite: '<S11>/Data Store Write5' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read2'
     *  Gain: '<S11>/Gain2'
     */
    Send_GUIdata[8] = 1000.0 * JointTorque[5];

    /* DataStoreWrite: '<S11>/Data Store Write4' incorporates:
     *  DataStoreRead: '<S11>/Data Store Read8'
     *  Gain: '<S11>/Gain1'
     */
    Send_GUIdata[5] = 1000.0 * JointVeloc[5];

    /* Sum: '<S6>/Sum of Elements1' */
    rtb_Add_e = 0U;

    /* SignalConversion generated from: '<S6>/CSCommUDPSend' incorporates:
     *  Constant: '<S6>/Constant7'
     */
    TB3_PTPPTecat_B.TmpSignalConversionAtCSCommUDPS[0] = 90U;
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
      rtb_Add_an = (uint32_T)(tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)
        (uint32_T)tmp);

      /* Sum: '<S6>/Sum of Elements1' */
      rtb_Add_e += rtb_Add_an;

      /* SignalConversion generated from: '<S6>/CSCommUDPSend' */
      TB3_PTPPTecat_B.TmpSignalConversionAtCSCommUDPS[i + 1] = rtb_Add_an;
    }

    /* SignalConversion generated from: '<S6>/CSCommUDPSend' incorporates:
     *  Constant: '<S6>/Constant7'
     *  Sum: '<S6>/Add7'
     *  Sum: '<S6>/Sum of Elements1'
     */
    TB3_PTPPTecat_B.TmpSignalConversionAtCSCommUDPS[22] = rtb_Add_e + 90U;

    /* S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
    if (cs_udp_send_to((&TB3_PTPPTecat_DW.CSCommUDPSend_DSTATE[0]),
                       &TB3_PTPPTecat_B.TmpSignalConversionAtCSCommUDPS[0], 92) <
        0) {
      printf("send faield !!!!\r\n");
      return;
    }
  }

  /* End of Switch: '<S2>/Switch' */
  /* End of Outputs for SubSystem: '<S2>/  1' */

  /* Outputs for Enabled SubSystem: '<S2>/Subsystem1' incorporates:
   *  EnablePort: '<S7>/Enable'
   */
  /* Switch: '<S2>/Switch1' incorporates:
   *  Constant: '<S12>/Constant'
   *  RelationalOperator: '<S12>/Compare'
   *  UnitDelay: '<S9>/Output'
   */
  if (TB3_PTPPTecat_DW.Output_DSTATE_h <= 0) {
    /* S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
    *(&TB3_PTPPTecat_B.CSCommUDPRecv1_o2) = cs_udp_recv_from
      ((&TB3_PTPPTecat_DW.CSCommUDPRecv1_DSTATE[0]),
       &TB3_PTPPTecat_B.CSCommUDPRecv1_o1[0], 32);

    /* Outputs for Enabled SubSystem: '<S7>/Subsystem1' incorporates:
     *  EnablePort: '<S13>/Enable1'
     */
    if (TB3_PTPPTecat_B.CSCommUDPRecv1_o2 == 32) {
      /* Outputs for Atomic SubSystem: '<S13>/Enabled Subsystem' */
      /* DataTypeConversion: '<S16>/Data Type Conversion1' */
      for (i = 0; i < 32; i++) {
        TB3_PTPPTecat_B.DataTypeConversion1_h[i] = (uint8_T)
          TB3_PTPPTecat_B.CSCommUDPRecv1_o1[i];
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
      rtb_Add_e = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[1] << 8) +
                    TB3_PTPPTecat_B.DataTypeConversion1_h[0]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[2] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[3] << 24);

      /* Sum: '<S18>/Add' incorporates:
       *  ArithShift: '<S18>/Shift Arithmetic'
       *  ArithShift: '<S18>/Shift Arithmetic1'
       *  ArithShift: '<S18>/Shift Arithmetic2'
       *  DataTypeConversion: '<S18>/Data Type Conversion1'
       *  DataTypeConversion: '<S18>/Data Type Conversion2'
       *  DataTypeConversion: '<S18>/Data Type Conversion3'
       */
      rtb_Add_an = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[5] << 8) +
                     TB3_PTPPTecat_B.DataTypeConversion1_h[4]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[6] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[7] << 24);

      /* Sum: '<S19>/Add' incorporates:
       *  ArithShift: '<S19>/Shift Arithmetic'
       *  ArithShift: '<S19>/Shift Arithmetic1'
       *  ArithShift: '<S19>/Shift Arithmetic2'
       *  DataTypeConversion: '<S19>/Data Type Conversion1'
       *  DataTypeConversion: '<S19>/Data Type Conversion2'
       *  DataTypeConversion: '<S19>/Data Type Conversion3'
       */
      rtb_Add_a = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[9] << 8) +
                    TB3_PTPPTecat_B.DataTypeConversion1_h[8]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[10] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[11] << 24);

      /* Sum: '<S20>/Add' incorporates:
       *  ArithShift: '<S20>/Shift Arithmetic'
       *  ArithShift: '<S20>/Shift Arithmetic1'
       *  ArithShift: '<S20>/Shift Arithmetic2'
       *  DataTypeConversion: '<S20>/Data Type Conversion1'
       *  DataTypeConversion: '<S20>/Data Type Conversion2'
       *  DataTypeConversion: '<S20>/Data Type Conversion3'
       */
      rtb_Add_nk = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[13] << 8)
                     + TB3_PTPPTecat_B.DataTypeConversion1_h[12]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[14] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[15] << 24);

      /* Sum: '<S21>/Add' incorporates:
       *  ArithShift: '<S21>/Shift Arithmetic'
       *  ArithShift: '<S21>/Shift Arithmetic1'
       *  ArithShift: '<S21>/Shift Arithmetic2'
       *  DataTypeConversion: '<S21>/Data Type Conversion1'
       *  DataTypeConversion: '<S21>/Data Type Conversion2'
       *  DataTypeConversion: '<S21>/Data Type Conversion3'
       */
      rtb_Add_k = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[17] << 8) +
                    TB3_PTPPTecat_B.DataTypeConversion1_h[16]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[18] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[19] << 24);

      /* Sum: '<S22>/Add' incorporates:
       *  ArithShift: '<S22>/Shift Arithmetic'
       *  ArithShift: '<S22>/Shift Arithmetic1'
       *  ArithShift: '<S22>/Shift Arithmetic2'
       *  DataTypeConversion: '<S22>/Data Type Conversion1'
       *  DataTypeConversion: '<S22>/Data Type Conversion2'
       *  DataTypeConversion: '<S22>/Data Type Conversion3'
       */
      rtb_Add_ls = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[21] << 8)
                     + TB3_PTPPTecat_B.DataTypeConversion1_h[20]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[22] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[23] << 24);

      /* Sum: '<S23>/Add' incorporates:
       *  ArithShift: '<S23>/Shift Arithmetic'
       *  ArithShift: '<S23>/Shift Arithmetic1'
       *  ArithShift: '<S23>/Shift Arithmetic2'
       *  DataTypeConversion: '<S23>/Data Type Conversion1'
       *  DataTypeConversion: '<S23>/Data Type Conversion2'
       *  DataTypeConversion: '<S23>/Data Type Conversion3'
       */
      rtb_Add_p = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[25] << 8) +
                    TB3_PTPPTecat_B.DataTypeConversion1_h[24]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[26] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[27] << 24);

      /* Sum: '<S24>/Add' incorporates:
       *  ArithShift: '<S24>/Shift Arithmetic'
       *  ArithShift: '<S24>/Shift Arithmetic1'
       *  ArithShift: '<S24>/Shift Arithmetic2'
       *  DataTypeConversion: '<S24>/Data Type Conversion1'
       *  DataTypeConversion: '<S24>/Data Type Conversion2'
       *  DataTypeConversion: '<S24>/Data Type Conversion3'
       */
      rtb_Add_m = ((((uint32_T)TB3_PTPPTecat_B.DataTypeConversion1_h[29] << 8) +
                    TB3_PTPPTecat_B.DataTypeConversion1_h[28]) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[30] << 16)) + ((uint32_T)
        TB3_PTPPTecat_B.DataTypeConversion1_h[31] << 24);

      /* RelationalOperator: '<S14>/Relational Operator' incorporates:
       *  Sum: '<S14>/Add'
       */
      TB3_PTPPTecat_DW.PTX = ((((((rtb_Add_e + rtb_Add_an) + rtb_Add_a) +
        rtb_Add_nk) + rtb_Add_k) + rtb_Add_ls) + rtb_Add_p == rtb_Add_m);

      /* Outputs for Enabled SubSystem: '<S13>/Subsystem' incorporates:
       *  EnablePort: '<S15>/Enable'
       */
      /* Switch: '<S14>/Switch' incorporates:
       *  Constant: '<S14>/Constant'
       */
      if (TB3_PTPPTecat_DW.PTX) {
        TB3_PTPPTecat_B.Switch[0] = rtb_Add_e;
        TB3_PTPPTecat_B.Switch[1] = rtb_Add_an;
        TB3_PTPPTecat_B.Switch[2] = rtb_Add_a;
        TB3_PTPPTecat_B.Switch[3] = rtb_Add_nk;
        TB3_PTPPTecat_B.Switch[4] = rtb_Add_k;
        TB3_PTPPTecat_B.Switch[5] = rtb_Add_ls;
        TB3_PTPPTecat_B.Switch[6] = rtb_Add_p;
        TB3_PTPPTecat_B.Switch[7] = rtb_Add_m;

        /* MATLAB Function: '<S15>/GUIcmdProces' incorporates:
         *  DataStoreWrite: '<S15>/Data Store Write3'
         */
        if ((TB3_PTPPTecat_B.Switch[0] == 128.0) && (TB3_PTPPTecat_B.Switch[1] ==
             1.0) && (TB3_PTPPTecat_B.Switch[2] == 0.0)) {
          GUIcomd = 2.0;
        } else if ((TB3_PTPPTecat_B.Switch[0] == 128.0) &&
                   (TB3_PTPPTecat_B.Switch[1] == 1.0) &&
                   (TB3_PTPPTecat_B.Switch[2] == 1.0)) {
          GUIcomd = 1.0;
        } else if ((TB3_PTPPTecat_B.Switch[0] == 85.0) &&
                   (TB3_PTPPTecat_B.Switch[1] == 1.0)) {
          GUIcomd = 13.0;
        } else if ((TB3_PTPPTecat_B.Switch[0] == 85.0) &&
                   (TB3_PTPPTecat_B.Switch[1] == 0.0)) {
          GUIcomd = 14.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 1.0) {
          GUIcomd = 3.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 2.0) {
          GUIcomd = 4.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 3.0) {
          GUIcomd = 12.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 129.0) {
          GUIcomd = 5.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 130.0) {
          GUIcomd = 6.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 102.0) {
          GUIcomd = 7.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 103.0) {
          GUIcomd = 8.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 104.0) {
          GUIcomd = 9.0;
        } else if (TB3_PTPPTecat_B.Switch[0] == 105.0) {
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
            TB3_PTPPTecat_B.DataTypeConversion1_n[i] = (int32_T)(uint32_T)
              TB3_PTPPTecat_B.Switch[i];
          }

          /* End of DataTypeConversion: '<S28>/Data Type Conversion1' */

          /* DataStoreWrite: '<S28>/Data Store Write1' incorporates:
           *  DataTypeConversion: '<S28>/Data Type Conversion2'
           *  Gain: '<S28>/Gain'
           *  Gain: '<S28>/Gain1'
           *  Gain: '<S28>/Gain2'
           */
          JointAbsPos[0] = -(0.0006866455078125 * (real_T)
                             TB3_PTPPTecat_B.DataTypeConversion1_n[1]);
          JointAbsPos[2] = -(0.0006866455078125 * (real_T)
                             TB3_PTPPTecat_B.DataTypeConversion1_n[2]);
          JointAbsPos[4] = -(0.0006866455078125 * (real_T)
                             -TB3_PTPPTecat_B.DataTypeConversion1_n[3]);
          JointAbsPos[6] = -(0.0006866455078125 * (real_T)
                             TB3_PTPPTecat_B.DataTypeConversion1_n[4]);
          JointAbsPos[8] = -(0.0006866455078125 * (real_T)
                             TB3_PTPPTecat_B.DataTypeConversion1_n[5]);
          JointAbsPos[10] = -(0.0006866455078125 * (real_T)
                              TB3_PTPPTecat_B.DataTypeConversion1_n[6]);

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
            tmp = fmod(TB3_PTPPTecat_B.Switch[i], 4.294967296E+9);
            TB3_PTPPTecat_B.Switch[i] = tmp < 0.0 ? -(int32_T)(uint32_T)-tmp :
              (int32_T)(uint32_T)tmp;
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
          PosXYZ[0] = 0.001 * TB3_PTPPTecat_B.Switch[1];
          PosXYZ[2] = 0.001 * TB3_PTPPTecat_B.Switch[2];
          PosXYZ[4] = 0.001 * TB3_PTPPTecat_B.Switch[3];
          PosXYZ[6] = 0.001 * TB3_PTPPTecat_B.Switch[4];
          PosXYZ[8] = 0.001 * TB3_PTPPTecat_B.Switch[5];
          PosXYZ[10] = 0.001 * TB3_PTPPTecat_B.Switch[6];

          /* End of Outputs for SubSystem: '<S15>/Nijie' */
          break;

         case 11:
          /* Outputs for IfAction SubSystem: '<S15>/Jdata' incorporates:
           *  ActionPort: '<S26>/Action Port'
           */
          /* Outputs for Enabled SubSystem: '<S26>/Subsystem' incorporates:
           *  EnablePort: '<S32>/Enable'
           */
          if ((uint8_T)(int32_T)fmod((uint32_T)TB3_PTPPTecat_B.Switch[0], 256.0)
              == 136) {
            /* SwitchCase: '<S32>/Switch Case' incorporates:
             *  ArithShift: '<S26>/Shift Arithmetic1'
             *  DataTypeConversion: '<S26>/Data Type Conversion2'
             */
            switch ((int16_T)(int32_T)floor(ldexp(TB3_PTPPTecat_B.Switch[0], -16)))
            {
             case 1:
              /* Outputs for IfAction SubSystem: '<S32>/Joint1' incorporates:
               *  ActionPort: '<S33>/Action Port'
               */
              /* DataStoreWrite: '<S33>/Data Store Write2' incorporates:
               *  DataTypeConversion: '<S26>/Data Type Conversion'
               *  DataTypeConversion: '<S32>/Data Type Conversion3'
               */
              for (i = 0; i < 6; i++) {
                Jdata[i] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 6] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 12] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 18] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 24] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 30] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
                Jdata[i + 36] = (int32_T)(uint32_T)TB3_PTPPTecat_B.Switch[i + 1];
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
        memset(&TB3_PTPPTecat_B.Switch[0], 0, sizeof(real_T) << 3U);
      }

      /* End of Switch: '<S14>/Switch' */
      /* End of Outputs for SubSystem: '<S13>/Subsystem' */
      /* End of Outputs for SubSystem: '<S13>/Enabled Subsystem' */
    }

    /* End of Outputs for SubSystem: '<S7>/Subsystem1' */
  }

  /* End of Switch: '<S2>/Switch1' */
  /* End of Outputs for SubSystem: '<S2>/Subsystem1' */

  /* Switch: '<S41>/FixPt Switch' incorporates:
   *  Constant: '<S40>/FixPt Constant'
   *  Sum: '<S40>/FixPt Sum1'
   *  UnitDelay: '<S8>/Output'
   */
  if ((uint8_T)(TB3_PTPPTecat_DW.Output_DSTATE + 1U) > 99) {
    /* Update for UnitDelay: '<S8>/Output' incorporates:
     *  Constant: '<S41>/Constant'
     */
    TB3_PTPPTecat_DW.Output_DSTATE = 0U;
  } else {
    /* Update for UnitDelay: '<S8>/Output' */
    TB3_PTPPTecat_DW.Output_DSTATE++;
  }

  /* End of Switch: '<S41>/FixPt Switch' */

  /* Switch: '<S43>/FixPt Switch' incorporates:
   *  Constant: '<S42>/FixPt Constant'
   *  Sum: '<S42>/FixPt Sum1'
   *  UnitDelay: '<S9>/Output'
   */
  if ((uint8_T)(TB3_PTPPTecat_DW.Output_DSTATE_h + 1U) > 49) {
    /* Update for UnitDelay: '<S9>/Output' incorporates:
     *  Constant: '<S43>/Constant'
     */
    TB3_PTPPTecat_DW.Output_DSTATE_h = 0U;
  } else {
    /* Update for UnitDelay: '<S9>/Output' */
    TB3_PTPPTecat_DW.Output_DSTATE_h++;
  }

  /* End of Switch: '<S43>/FixPt Switch' */
}

/* Termination for atomic system: '<Root>/上位机通信' */
void TB3_PTPPTecat_u_Term(void)
{
  /* Terminate for Enabled SubSystem: '<S2>/  1' */

  /* Terminate for S-Function (CSCommUDPSend): '<S6>/CSCommUDPSend' */
  cs_udp_uninit(*((void **)(&TB3_PTPPTecat_DW.CSCommUDPSend_DSTATE[0])));

  /* End of Terminate for SubSystem: '<S2>/  1' */

  /* Terminate for Enabled SubSystem: '<S2>/Subsystem1' */

  /* Terminate for S-Function (CSCommUDPRecv): '<S7>/CSCommUDPRecv1' */
  cs_udp_uninit(*((void **)(&TB3_PTPPTecat_DW.CSCommUDPRecv1_DSTATE[0])));

  /* End of Terminate for SubSystem: '<S2>/Subsystem1' */
}

/* Output and update for atomic system: '<Root>/发送关节控制命令' */
void TB3_PTPPTecat_u_c(void)
{
  /* user code (Output function Body) */

  /* System '<Root>/发送关节控制命令' */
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
void TB3_PTPPTecat_ModeSet(real_T rtu_in)
{
  real_T tmp;

  /* SwitchCase: '<S47>/Switch Case' */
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
    /* Outputs for IfAction SubSystem: '<S47>/PPmode' incorporates:
     *  ActionPort: '<S64>/Action Port'
     */
    /* DataStoreWrite: '<S64>/Data Store Write' incorporates:
     *  Constant: '<S64>/PP'
     */
    Ethercomd[4] = 1U;
    Ethercomd[9] = 1U;
    Ethercomd[14] = 1U;

    /* End of Outputs for SubSystem: '<S47>/PPmode' */
    break;

   case 3:
    /* Outputs for IfAction SubSystem: '<S47>/PVmode' incorporates:
     *  ActionPort: '<S66>/Action Port'
     */
    /* DataStoreWrite: '<S66>/Data Store Write' incorporates:
     *  Constant: '<S66>/PP'
     */
    Ethercomd[4] = 3U;
    Ethercomd[9] = 3U;
    Ethercomd[14] = 3U;

    /* End of Outputs for SubSystem: '<S47>/PVmode' */
    break;

   case 4:
    /* Outputs for IfAction SubSystem: '<S47>/PTmode' incorporates:
     *  ActionPort: '<S65>/Action Port'
     */
    /* DataStoreWrite: '<S65>/Data Store Write' incorporates:
     *  Constant: '<S65>/PP'
     */
    Ethercomd[4] = 4U;
    Ethercomd[9] = 4U;
    Ethercomd[14] = 4U;

    /* End of Outputs for SubSystem: '<S47>/PTmode' */
    break;

   case 8:
    /* Outputs for IfAction SubSystem: '<S47>/CSPmode' incorporates:
     *  ActionPort: '<S61>/Action Port'
     */
    /* DataStoreWrite: '<S61>/Data Store Write' incorporates:
     *  Constant: '<S61>/PP'
     */
    Ethercomd[4] = 8U;
    Ethercomd[9] = 8U;
    Ethercomd[14] = 8U;

    /* End of Outputs for SubSystem: '<S47>/CSPmode' */
    break;

   case 9:
    /* Outputs for IfAction SubSystem: '<S47>/CSVmode' incorporates:
     *  ActionPort: '<S63>/Action Port'
     */
    /* DataStoreWrite: '<S63>/Data Store Write' incorporates:
     *  Constant: '<S63>/PP'
     */
    Ethercomd[4] = 9U;
    Ethercomd[9] = 9U;
    Ethercomd[14] = 9U;

    /* End of Outputs for SubSystem: '<S47>/CSVmode' */
    break;

   case 10:
    /* Outputs for IfAction SubSystem: '<S47>/CSTmode' incorporates:
     *  ActionPort: '<S62>/Action Port'
     */
    /* DataStoreWrite: '<S62>/Data Store Write' incorporates:
     *  Constant: '<S62>/PP'
     */
    Ethercomd[4] = 10U;
    Ethercomd[9] = 10U;
    Ethercomd[14] = 10U;

    /* End of Outputs for SubSystem: '<S47>/CSTmode' */
    break;
  }

  /* End of SwitchCase: '<S47>/Switch Case' */
}

/* System initialize for function-call system: '<S44>/GotoPlay' */
void TB3_PTPPTecat_GotoPlay_Init(real_T *rty_Out, B_GotoPlay_TB3_PTPPTecat_T
  *localB, const ConstB_GotoPlay_TB3_PTPPTecat_T *localC,
  DW_GotoPlay_TB3_PTPPTecat_T *localDW)
{
  /* SystemInitialize for IfAction SubSystem: '<S46>/Playing' */
  /* SystemInitialize for Enabled SubSystem: '<S53>/轨迹跟踪点发送' */
  /* SystemInitialize for MATLAB Function: '<S57>/MATLAB Function' */
  localDW->data_temp = 0U;

  /* SystemInitialize for Enabled SubSystem: '<S57>/Enabled Subsystem' */
  /* SystemInitialize for SignalConversion generated from: '<S59>/Out1' */
  localB->OutportBufferForOut1 = localC->Constant1;

  /* End of SystemInitialize for SubSystem: '<S57>/Enabled Subsystem' */
  /* End of SystemInitialize for SubSystem: '<S53>/轨迹跟踪点发送' */
  /* End of SystemInitialize for SubSystem: '<S46>/Playing' */

  /* SystemInitialize for Merge: '<S46>/Merge' */
  *rty_Out = 0.0;
}

/* Output and update for function-call system: '<S44>/GotoPlay' */
void TB3_PTPPTecat_GotoPlay(real_T rtu_in, real_T *rty_Out,
  B_GotoPlay_TB3_PTPPTecat_T *localB, const ConstB_GotoPlay_TB3_PTPPTecat_T
  *localC, DW_GotoPlay_TB3_PTPPTecat_T *localDW, boolean_T *rtd_PTX)
{
  real_T tmp;
  int32_T rtb_stepFlag;
  uint32_T q0;
  uint32_T qY;
  uint32_T qY_0;
  uint32_T qY_1;

  /* SwitchCase: '<S46>/Switch Case' incorporates:
   *  Constant: '<S58>/Constant'
   *  DataStoreRead: '<S53>/Data Store Read1'
   *  DataTypeConversion: '<S57>/Data Type Conversion'
   *  RelationalOperator: '<S58>/Compare'
   */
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
    /* Outputs for IfAction SubSystem: '<S46>/GotoPos1' incorporates:
     *  ActionPort: '<S52>/Action Port'
     */
    /* DataStoreWrite: '<S52>/Data Store Write1' incorporates:
     *  Constant: '<S52>/Constant'
     */
    localDW->enTRAJpoints = 1U;

    /* DataStoreWrite: '<S52>/Data Store Write6' incorporates:
     *  Constant: '<S52>/Constant1'
     */
    localDW->Reset = 1U;

    /* SignalConversion generated from: '<S52>/Out1' incorporates:
     *  Constant: '<S52>/Constant2'
     */
    *rty_Out = 1.0;

    /* Outputs for Enabled SubSystem: '<S52>/Enabled Subsystem12' incorporates:
     *  EnablePort: '<S55>/Enable'
     */
    if (*rtd_PTX) {
      /* DataStoreWrite: '<S55>/Data Store Write8' incorporates:
       *  Constant: '<S55>/Constant'
       */
      Ethercomd[0] = 31U;

      /* DataStoreWrite: '<S55>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S55>/Data Type Conversion14'
       */
      Ethercomd[1] = localC->DataTypeConversion14[0];

      /* DataStoreWrite: '<S55>/Data Store Write8' incorporates:
       *  Constant: '<S55>/Constant'
       */
      Ethercomd[5] = 31U;

      /* DataStoreWrite: '<S55>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S55>/Data Type Conversion14'
       */
      Ethercomd[6] = localC->DataTypeConversion14[1];

      /* DataStoreWrite: '<S55>/Data Store Write8' incorporates:
       *  Constant: '<S55>/Constant'
       */
      Ethercomd[10] = 31U;

      /* DataStoreWrite: '<S55>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S55>/Data Type Conversion14'
       */
      Ethercomd[11] = localC->DataTypeConversion14[2];

      /* DataStoreWrite: '<S55>/消息状态' incorporates:
       *  Constant: '<S55>/Constant1'
       */
      *rtd_PTX = false;
    } else {
      /* Outputs for Enabled SubSystem: '<S52>/Enabled Subsystem13' incorporates:
       *  EnablePort: '<S56>/Enable'
       */
      /* DataStoreWrite: '<S56>/Data Store Write7' incorporates:
       *  Constant: '<S56>/Constant2'
       */
      Ethercomd[0] = 15U;
      Ethercomd[5] = 15U;
      Ethercomd[10] = 15U;

      /* End of Outputs for SubSystem: '<S52>/Enabled Subsystem13' */
    }

    /* End of Outputs for SubSystem: '<S52>/Enabled Subsystem12' */
    /* End of Outputs for SubSystem: '<S46>/GotoPos1' */
    break;

   case 2:
    /* Outputs for IfAction SubSystem: '<S46>/Playing' incorporates:
     *  ActionPort: '<S53>/Action Port'
     */
    /* Outputs for Enabled SubSystem: '<S53>/轨迹跟踪点发送' incorporates:
     *  EnablePort: '<S57>/Enable'
     */
    if (localDW->enTRAJpoints > 0) {
      /* MATLAB Function: '<S57>/MATLAB Function' incorporates:
       *  DataStoreRead: '<S57>/Data Store Read2'
       */
      rtb_stepFlag = 0;
      if (localDW->Reset == 1) {
        localDW->data_temp = 0U;
      }

      if (localDW->data_temp > 1073741823U) {
        q0 = MAX_uint32_T;
      } else {
        q0 = localDW->data_temp << 2;
      }

      qY_1 = q0 + /*MW:OvSatOk*/ 1U;
      if (q0 + 1U < q0) {
        qY_1 = MAX_uint32_T;
      }

      if (localDW->data_temp > 1073741823U) {
        q0 = MAX_uint32_T;
      } else {
        q0 = localDW->data_temp << 2;
      }

      qY_0 = q0 + /*MW:OvSatOk*/ 2U;
      if (q0 + 2U < q0) {
        qY_0 = MAX_uint32_T;
      }

      if (localDW->data_temp > 1073741823U) {
        q0 = MAX_uint32_T;
      } else {
        q0 = localDW->data_temp << 2;
      }

      qY = q0 + /*MW:OvSatOk*/ 3U;
      if (q0 + 3U < q0) {
        qY = MAX_uint32_T;
      }

      q0 = localDW->data_temp + /*MW:OvSatOk*/ 1U;
      if (localDW->data_temp + 1U < localDW->data_temp) {
        q0 = MAX_uint32_T;
      }

      localDW->data_temp = q0;
      if (localDW->data_temp == localC->DataTypeConversion2) {
        localDW->data_temp = 0U;
        rtb_stepFlag = 1;
      }

      /* DataTypeConversion: '<S57>/Data Type Conversion14' incorporates:
       *  Constant: '<S57>/轨迹输入'
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  Gain: '<S57>/Gain'
       *  Gain: '<S57>/Gain17'
       *  MATLAB Function: '<S57>/MATLAB Function'
       */
      tmp = floor(-(real_T)TB3_PTPPTecat_ConstP._Value_g[(int32_T)qY_1 - 1] *
                  1456.3555555555556);
      if (rtIsNaN(tmp) || rtIsInf(tmp)) {
        tmp = 0.0;
      } else {
        tmp = fmod(tmp, 4.294967296E+9);
      }

      /* DataStoreWrite: '<S57>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  DataTypeConversion: '<S57>/Data Type Conversion14'
       */
      Ethercomd[1] = (uint32_T)(tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)
        (uint32_T)tmp);

      /* DataTypeConversion: '<S57>/Data Type Conversion14' incorporates:
       *  Constant: '<S57>/轨迹输入'
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  Gain: '<S57>/Gain'
       *  Gain: '<S57>/Gain1'
       *  MATLAB Function: '<S57>/MATLAB Function'
       */
      tmp = floor(-(real_T)TB3_PTPPTecat_ConstP._Value_g[(int32_T)qY_0 - 1] *
                  1456.3555555555556);
      if (rtIsNaN(tmp) || rtIsInf(tmp)) {
        tmp = 0.0;
      } else {
        tmp = fmod(tmp, 4.294967296E+9);
      }

      /* DataStoreWrite: '<S57>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  DataTypeConversion: '<S57>/Data Type Conversion14'
       */
      Ethercomd[6] = (uint32_T)(tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)
        (uint32_T)tmp);

      /* DataTypeConversion: '<S57>/Data Type Conversion14' incorporates:
       *  Constant: '<S57>/轨迹输入'
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  Gain: '<S57>/Gain'
       *  Gain: '<S57>/Gain2'
       *  MATLAB Function: '<S57>/MATLAB Function'
       */
      tmp = floor(-(real_T)TB3_PTPPTecat_ConstP._Value_g[(int32_T)qY - 1] *
                  1456.3555555555556);
      if (rtIsNaN(tmp) || rtIsInf(tmp)) {
        tmp = 0.0;
      } else {
        tmp = fmod(tmp, 4.294967296E+9);
      }

      /* DataStoreWrite: '<S57>/Data Store Write5' incorporates:
       *  DataTypeConversion: '<S57>/Data Type Conversion13'
       *  DataTypeConversion: '<S57>/Data Type Conversion14'
       */
      Ethercomd[11] = (uint32_T)(tmp < 0.0 ? -(int32_T)(uint32_T)-tmp : (int32_T)
        (uint32_T)tmp);

      /* DataStoreWrite: '<S57>/Data Store Write8' incorporates:
       *  Constant: '<S57>/Constant'
       */
      Ethercomd[0] = 31U;
      Ethercomd[5] = 31U;
      Ethercomd[10] = 31U;

      /* Outputs for Enabled SubSystem: '<S57>/Enabled Subsystem' incorporates:
       *  EnablePort: '<S59>/Enable'
       */
      if (rtb_stepFlag == 1) {
        /* DataStoreWrite: '<S59>/Data Store Write1' incorporates:
         *  Constant: '<S59>/Constant'
         */
        localDW->enTRAJpoints = 0U;

        /* SignalConversion generated from: '<S59>/Out1' */
        localB->OutportBufferForOut1 = localC->Constant1;
      }

      /* End of Outputs for SubSystem: '<S57>/Enabled Subsystem' */

      /* DataStoreWrite: '<S57>/Data Store Write6' incorporates:
       *  Constant: '<S57>/Constant1'
       *  Constant: '<S58>/Constant'
       *  DataTypeConversion: '<S57>/Data Type Conversion'
       *  RelationalOperator: '<S58>/Compare'
       */
      localDW->Reset = 0U;
    }

    /* End of Outputs for SubSystem: '<S53>/轨迹跟踪点发送' */

    /* SignalConversion generated from: '<S53>/Out1' incorporates:
     *  Constant: '<S58>/Constant'
     *  DataStoreRead: '<S53>/Data Store Read1'
     *  DataTypeConversion: '<S57>/Data Type Conversion'
     *  RelationalOperator: '<S58>/Compare'
     */
    *rty_Out = localB->OutportBufferForOut1;

    /* End of Outputs for SubSystem: '<S46>/Playing' */
    break;
  }

  /* End of SwitchCase: '<S46>/Switch Case' */
}

/* System initialize for atomic system: '<Root>/控制逻辑与算法' */
void TB3_PTPPTecat_u_j_Init(void)
{
  TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;
  TB3_PTPPTecat_DW.is_active_c4_TB3_PTPPTecat = 0U;
  TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTeca_IN_NO_ACTIVE_CHILD;

  /* SystemInitialize for Chart: '<S4>/Chart' incorporates:
   *  SubSystem: '<S44>/GotoPlay'
   */
  TB3_PTPPTecat_GotoPlay_Init(&TB3_PTPPTecat_B.Merge, &TB3_PTPPTecat_B.GotoPlay,
    &TB3_PTPPTecat_ConstB.GotoPlay, &TB3_PTPPTecat_DW.GotoPlay);
}

/* Output and update for atomic system: '<Root>/控制逻辑与算法' */
void TB3_PTPPTecat_u_e(void)
{
  /* Chart: '<S4>/Chart' incorporates:
   *  DataStoreRead: '<S48>/Data Store Read'
   *  DataStoreRead: '<S49>/Data Store Read'
   *  DataStoreRead: '<S4>/Data Store Read1'
   *  Logic: '<S49>/NOT1'
   *  RelationalOperator: '<S67>/Compare'
   *  RelationalOperator: '<S70>/Compare'
   */
  if (TB3_PTPPTecat_DW.temporalCounter_i1 < 16383U) {
    TB3_PTPPTecat_DW.temporalCounter_i1++;
  }

  if (TB3_PTPPTecat_DW.is_active_c4_TB3_PTPPTecat == 0U) {
    TB3_PTPPTecat_DW.is_active_c4_TB3_PTPPTecat = 1U;
    TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Init;
    TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;
  } else {
    switch (TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat) {
     case TB3_PTPPTecat_IN_GoToPos:
      if ((GUIcomd == 6.0) && (TB3_PTPPTecat_DW.Gostate == 1.0)) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop2;
        TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 2.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/GotoPlay' */
        TB3_PTPPTecat_GotoPlay(1.0, &TB3_PTPPTecat_B.Merge,
          &TB3_PTPPTecat_B.GotoPlay, &TB3_PTPPTecat_ConstB.GotoPlay,
          &TB3_PTPPTecat_DW.GotoPlay, &TB3_PTPPTecat_DW.PTX);

        /* End of Outputs for SubSystem: '<S44>/GotoPlay' */
        TB3_PTPPTecat_DW.Gostate = TB3_PTPPTecat_B.Merge;
      }
      break;

     case TB3_PTPPTecat_IN_Idle1:
      if (GUIcomd == 1.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Start;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S50>/Data Store Write' incorporates:
         *  Constant: '<S50>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      }
      break;

     case TB3_PTPPTecat_IN_Init:
      if (TB3_PTPPTecat_DW.temporalCounter_i1 >= 3000U) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Idle1;

        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_PTPPTecat_ModeSet(1.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     case TB3_PTPPTecat_IN_PlayDoing:
      if ((GUIcomd == 5.0) && (TB3_PTPPTecat_DW.Gostate == 2.0)) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop3;
        TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 2.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/GotoPlay' */
        TB3_PTPPTecat_GotoPlay(2.0, &TB3_PTPPTecat_B.Merge,
          &TB3_PTPPTecat_B.GotoPlay, &TB3_PTPPTecat_ConstB.GotoPlay,
          &TB3_PTPPTecat_DW.GotoPlay, &TB3_PTPPTecat_DW.PTX);

        /* End of Outputs for SubSystem: '<S44>/GotoPlay' */
        TB3_PTPPTecat_DW.Gostate = TB3_PTPPTecat_B.Merge;
      }
      break;

     case TB3_PTPPTecat_IN_RunForward:
      if (GUIcomd == 2.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 4.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_RunInverse;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/RunForwardProces' */
        /* Outputs for Enabled SubSystem: '<S48>/Enabled Subsystem12' incorporates:
         *  EnablePort: '<S68>/Enable'
         */
        if (TB3_PTPPTecat_DW.PTX) {
          /* DataStoreWrite: '<S68>/Data Store Write8' incorporates:
           *  Constant: '<S68>/Constant'
           */
          Ethercomd[0] = 31U;

          /* DataTypeConversion: '<S68>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  Gain: '<S68>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * JointAbsPos[0]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S68>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  DataTypeConversion: '<S68>/Data Type Conversion13'
           *  DataTypeConversion: '<S68>/Data Type Conversion14'
           */
          Ethercomd[1] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S68>/Data Store Write8' incorporates:
           *  Constant: '<S68>/Constant'
           */
          Ethercomd[5] = 31U;

          /* DataTypeConversion: '<S68>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  Gain: '<S68>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * JointAbsPos[2]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S68>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  DataTypeConversion: '<S68>/Data Type Conversion13'
           *  DataTypeConversion: '<S68>/Data Type Conversion14'
           */
          Ethercomd[6] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S68>/Data Store Write8' incorporates:
           *  Constant: '<S68>/Constant'
           */
          Ethercomd[10] = 31U;

          /* DataTypeConversion: '<S68>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  Gain: '<S68>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * JointAbsPos[4]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S68>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S68>/Data Store Read6'
           *  DataTypeConversion: '<S68>/Data Type Conversion13'
           *  DataTypeConversion: '<S68>/Data Type Conversion14'
           */
          Ethercomd[11] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S68>/消息状态' incorporates:
           *  Constant: '<S68>/Constant1'
           */
          TB3_PTPPTecat_DW.PTX = false;
        } else {
          /* Outputs for Enabled SubSystem: '<S48>/Enabled Subsystem13' incorporates:
           *  EnablePort: '<S69>/Enable'
           */
          /* DataStoreWrite: '<S69>/Data Store Write7' incorporates:
           *  Constant: '<S69>/Constant2'
           */
          Ethercomd[0] = 15U;
          Ethercomd[5] = 15U;
          Ethercomd[10] = 15U;

          /* End of Outputs for SubSystem: '<S48>/Enabled Subsystem13' */
        }

        /* End of Outputs for SubSystem: '<S48>/Enabled Subsystem12' */
        /* End of Outputs for SubSystem: '<S44>/RunForwardProces' */
      }
      break;

     case TB3_PTPPTecat_IN_RunInverse:
      if (GUIcomd == 2.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 3.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_RunForward;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/RunInverseProces' */
        /* Outputs for Enabled SubSystem: '<S49>/Enabled Subsystem1' incorporates:
         *  EnablePort: '<S71>/Enable'
         */
        if (!TB3_PTPPTecat_DW.PTX) {
          /* DataStoreWrite: '<S71>/Data Store Write7' incorporates:
           *  Constant: '<S71>/Constant'
           */
          Ethercomd[0] = 15U;
          Ethercomd[5] = 15U;
          Ethercomd[10] = 15U;
        } else {
          /* Outputs for Enabled SubSystem: '<S49>/Subsystem1' incorporates:
           *  EnablePort: '<S72>/Enable'
           */
          /* DataStoreRead: '<S73>/Data Store Read1' */
          for (TB3_PTPPTecat_B.i = 0; TB3_PTPPTecat_B.i < 6; TB3_PTPPTecat_B.i++)
          {
            TB3_PTPPTecat_B.DataStoreRead1[TB3_PTPPTecat_B.i] =
              PosXYZ[TB3_PTPPTecat_B.i << 1];
          }

          /* End of DataStoreRead: '<S73>/Data Store Read1' */

          /* Outputs for Atomic SubSystem: '<S73>/六自由度逆解（解析解）' */
          InverseSolverMDH();

          /* End of Outputs for SubSystem: '<S73>/六自由度逆解（解析解）' */

          /* DataStoreWrite: '<S73>/Data Store Write' incorporates:
           *  Gain: '<S73>/Gain'
           */
          JointAbsPos[0] = InverseSolverMDH_B.Selector1[0];
          JointAbsPos[2] = InverseSolverMDH_B.Selector1[1];
          JointAbsPos[4] = -InverseSolverMDH_B.Selector1[2];

          /* Outputs for Enabled SubSystem: '<S72>/Subsystem1' incorporates:
           *  EnablePort: '<S74>/Enable'
           */
          /* DataStoreWrite: '<S74>/Data Store Write8' incorporates:
           *  Constant: '<S74>/Constant2'
           */
          Ethercomd[0] = 31U;

          /* DataTypeConversion: '<S74>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  Gain: '<S74>/Gain'
           *  Gain: '<S74>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * -JointAbsPos[0]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S74>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  DataTypeConversion: '<S74>/Data Type Conversion13'
           *  DataTypeConversion: '<S74>/Data Type Conversion14'
           */
          Ethercomd[1] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S74>/Data Store Write8' incorporates:
           *  Constant: '<S74>/Constant2'
           */
          Ethercomd[5] = 31U;

          /* DataTypeConversion: '<S74>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  Gain: '<S74>/Gain'
           *  Gain: '<S74>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * -JointAbsPos[2]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S74>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  DataTypeConversion: '<S74>/Data Type Conversion13'
           *  DataTypeConversion: '<S74>/Data Type Conversion14'
           */
          Ethercomd[6] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S74>/Data Store Write8' incorporates:
           *  Constant: '<S74>/Constant2'
           */
          Ethercomd[10] = 31U;

          /* DataTypeConversion: '<S74>/Data Type Conversion13' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  Gain: '<S74>/Gain'
           *  Gain: '<S74>/Gain1'
           */
          TB3_PTPPTecat_B.d = floor(1456.3555555555556 * -JointAbsPos[4]);
          if (rtIsNaN(TB3_PTPPTecat_B.d) || rtIsInf(TB3_PTPPTecat_B.d)) {
            TB3_PTPPTecat_B.d = 0.0;
          } else {
            TB3_PTPPTecat_B.d = fmod(TB3_PTPPTecat_B.d, 4.294967296E+9);
          }

          /* DataStoreWrite: '<S74>/Data Store Write5' incorporates:
           *  DataStoreRead: '<S74>/Data Store Read6'
           *  DataTypeConversion: '<S74>/Data Type Conversion13'
           *  DataTypeConversion: '<S74>/Data Type Conversion14'
           */
          Ethercomd[11] = (uint32_T)(TB3_PTPPTecat_B.d < 0.0 ? -(int32_T)
            (uint32_T)-TB3_PTPPTecat_B.d : (int32_T)(uint32_T)TB3_PTPPTecat_B.d);

          /* DataStoreWrite: '<S74>/消息状态' incorporates:
           *  Constant: '<S74>/Constant1'
           */
          TB3_PTPPTecat_DW.PTX = false;

          /* End of Outputs for SubSystem: '<S72>/Subsystem1' */
          /* End of Outputs for SubSystem: '<S49>/Subsystem1' */
        }

        /* End of Outputs for SubSystem: '<S49>/Enabled Subsystem1' */
        /* End of Outputs for SubSystem: '<S44>/RunInverseProces' */
      }
      break;

     case TB3_PTPPTecat_IN_Start:
      if (GUIcomd == 2.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Stop;

        /* Outputs for Function Call SubSystem: '<S44>/StopProces' */
        /* DataStoreWrite: '<S51>/Data Store Write6' incorporates:
         *  Constant: '<S51>/Constant6'
         */
        Ethercomd[0] = 6U;
        Ethercomd[5] = 6U;
        Ethercomd[10] = 6U;

        /* End of Outputs for SubSystem: '<S44>/StopProces' */
      } else if (GUIcomd == 3.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_RunForward;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else if (GUIcomd == 4.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_RunInverse;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
      } else {
        if (GUIcomd == 5.0) {
          TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_GoToPos;

          /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
          /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
           *  Constant: '<S45>/Constant'
           */
          Ethercomd[0] = 15U;
          Ethercomd[5] = 15U;
          Ethercomd[10] = 15U;

          /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
          TB3_PTPPTecat_DW.Gostate = 0.0;
        }
      }
      break;

     case TB3_PTPPTecat_IN_Start1:
      if (TB3_PTPPTecat_DW.temporalCounter_i1 >= 10000U) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_PlayDoing;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
        TB3_PTPPTecat_DW.Gostate = 0.0;
      }
      break;

     case TB3_PTPPTecat_IN_Start2:
      if (TB3_PTPPTecat_DW.temporalCounter_i1 >= 7000U) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_GoToPos;

        /* Outputs for Function Call SubSystem: '<S44>/Cmdclear' */
        /* DataStoreWrite: '<S45>/Data Store Write8' incorporates:
         *  Constant: '<S45>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/Cmdclear' */
        TB3_PTPPTecat_DW.Gostate = 0.0;
      }
      break;

     case TB3_PTPPTecat_IN_Stop:
      if (GUIcomd == 1.0) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Start;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S50>/Data Store Write' incorporates:
         *  Constant: '<S50>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_PTPPTecat_ModeSet(1.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     case TB3_PTPPTecat_IN_Stop2:
      if (TB3_PTPPTecat_DW.temporalCounter_i1 >= 2000U) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Start1;
        TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S50>/Data Store Write' incorporates:
         *  Constant: '<S50>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_PTPPTecat_ModeSet(8.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;

     default:
      /* case IN_Stop3: */
      if (TB3_PTPPTecat_DW.temporalCounter_i1 >= 2000U) {
        TB3_PTPPTecat_DW.is_c4_TB3_PTPPTecat = TB3_PTPPTecat_IN_Start2;
        TB3_PTPPTecat_DW.temporalCounter_i1 = 0U;

        /* Outputs for Function Call SubSystem: '<S44>/StartProces' */
        /* DataStoreWrite: '<S50>/Data Store Write' incorporates:
         *  Constant: '<S50>/Constant'
         */
        Ethercomd[0] = 15U;
        Ethercomd[5] = 15U;
        Ethercomd[10] = 15U;

        /* End of Outputs for SubSystem: '<S44>/StartProces' */
      } else {
        /* Outputs for Function Call SubSystem: '<S44>/ModeSet' */
        TB3_PTPPTecat_ModeSet(1.0);

        /* End of Outputs for SubSystem: '<S44>/ModeSet' */
      }
      break;
    }
  }

  /* End of Chart: '<S4>/Chart' */
}

/* Output and update for atomic system: '<Root>/获取关节反馈数据' */
void TB3_PTPPTecat_u_b(void)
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
void TB3_PTPPTecat_step(void)
{
  /* Outputs for Atomic SubSystem: '<Root>/上位机通信' */
  TB3_PTPPTecat_u();

  /* End of Outputs for SubSystem: '<Root>/上位机通信' */

  /* Outputs for Atomic SubSystem: '<Root>/控制逻辑与算法' */
  TB3_PTPPTecat_u_e();

  /* End of Outputs for SubSystem: '<Root>/控制逻辑与算法' */

  /* Outputs for Atomic SubSystem: '<Root>/获取关节反馈数据' */
  TB3_PTPPTecat_u_b();

  /* End of Outputs for SubSystem: '<Root>/获取关节反馈数据' */

  /* Outputs for Atomic SubSystem: '<Root>/发送关节控制命令' */
  TB3_PTPPTecat_u_c();

  /* End of Outputs for SubSystem: '<Root>/发送关节控制命令' */
}

/* Model initialize function */
void TB3_PTPPTecat_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize error status */
  rtmSetErrorStatus(TB3_PTPPTecat_M, (NULL));

  /* block I/O */
  (void) memset(((void *) &TB3_PTPPTecat_B), 0,
                sizeof(B_TB3_PTPPTecat_T));

  /* states (dwork) */
  (void) memset((void *)&TB3_PTPPTecat_DW, 0,
                sizeof(DW_TB3_PTPPTecat_T));

  /* exported global states */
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
  (void) memset(&TorqueJointSensor, 0,
                6U*sizeof(real_T));
  (void) memset(&SixAxisForceSensor, 0,
                6U*sizeof(real32_T));
  (void) memset(&Ethercomd, 0,
                15U*sizeof(uint32_T));
  (void) memset(&Etherfeed, 0,
                12U*sizeof(uint32_T));
  (void) memset(&Gripper, 0,
                4U*sizeof(uint32_T));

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

  /* SystemInitialize for Atomic SubSystem: '<Root>/上位机通信' */
  TB3_PTPPTecat_u_Init();

  /* End of SystemInitialize for SubSystem: '<Root>/上位机通信' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/控制逻辑与算法' */
  TB3_PTPPTecat_u_j_Init();

  /* End of SystemInitialize for SubSystem: '<Root>/控制逻辑与算法' */
}

/* Model terminate function */
void TB3_PTPPTecat_terminate(void)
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

  /* Terminate for Atomic SubSystem: '<Root>/上位机通信' */
  TB3_PTPPTecat_u_Term();

  /* End of Terminate for SubSystem: '<Root>/上位机通信' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
