/*
 * File: iks6.c
 *
 * MATLAB Coder version            : 4.1
 * C/C++ source code generated on  : 10-Jun-2019 14:51:33
 */

/* Include Files */
#include <math.h>
//#include "rt_defines.h"
//#include "rt_nonfinite.h"
#include <string.h>

//#include "lib_mrdivide_helper.h"
#include "datastore.h"
unsigned int SJposition[60000*2];
static unsigned short ShiJiaoNumPoints = 0;
unsigned short ShiJiaoNumPointstemp = 0;

unsigned short  dadastore(unsigned int pdata[6],unsigned short pNum[1],double pGUIcomd[1])
{
    if(ShiJiaoNumPoints >= pNum[0])
    {
        ShiJiaoNumPoints = 0;
    }
    SJposition[6*ShiJiaoNumPoints]     = pdata[0];
    SJposition[6*ShiJiaoNumPoints + 1] = pdata[1];
    SJposition[6*ShiJiaoNumPoints + 2] = pdata[2];
    SJposition[6*ShiJiaoNumPoints + 3] = pdata[3];
    SJposition[6*ShiJiaoNumPoints + 4] = pdata[4];
    SJposition[6*ShiJiaoNumPoints + 5] = pdata[5];

    ShiJiaoNumPoints++;
    if(ShiJiaoNumPoints >= pNum[0]  || pGUIcomd[0] == 8)
    {
         ShiJiaoNumPointstemp = ShiJiaoNumPoints;
         ShiJiaoNumPoints = 0;
         return ShiJiaoNumPointstemp;
    }
    else
        return 0;
}
/*
 * File trailer for iks6.c
 *
 * [EOF]
 */
