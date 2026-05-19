/**
  ******************************************************************************
  * file           : example.c
  * brief          : example program body
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "example.h"
#include "ism330dhcx.h"
#include <stdio.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
/* @user: configure the delay in milliseconds after the initialization of the sensor */
#define EXAMPLE_AFTER_INIT_DELAY_MS 100U

/* Private function prototypes -----------------------------------------------*/
/* Private variables */
ism330dhcx_object_t *pIsm330dhcx0; /* pointer referencing the ISM330DHCX object instance */
ism330dhcx_axes_t accData;
ism330dhcx_axes_t gyroData;

/** ########## Step 1 ##########
  * The init of ISM330DHCX is triggered by the applicative code
  */

app_status_t app_init(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;
  /* Retrieve and store the ISM330DHCX object pointer */
  pIsm330dhcx0 = MX_ISM330DHCX_getobject();
  /* Initialize the ISM330DHCX device 0 */
  if (ism330dhcx_drv_init(pIsm330dhcx0, MX_ISM330DHCX) != 0)
  {
    PRINTF("[ERROR] Step 1: ISM330DHCX sensor init error\n");
    goto _app_init_exit;
  }
  PRINTF("[INFO] Step 1: ISM330DHCX sensor init completed\n");

  /* ISM330DHCX device 0: enable the ACC feature */
  if (ism330dhcx_drv_acc_enable(pIsm330dhcx0) != 0)
  {
    PRINTF("[ERROR] Step 1: Enabling the ACC feature error\n");
    goto _app_init_exit;
  }
  PRINTF("[INFO] Step 1: Enabling the ACC feature completed\n");

  /* ISM330DHCX device 0: enable the GYRO feature */
  if (ism330dhcx_drv_gyro_enable(pIsm330dhcx0) != 0)
  {
    PRINTF("[ERROR] Step 1: Enabling the GYRO feature error\n");
    goto _app_init_exit;
  }
  PRINTF("[INFO] Step 1: Enabling the GYRO feature completed\n");

  /* Wait for a while to get the sensor data ready */
  HAL_Delay(EXAMPLE_AFTER_INIT_DELAY_MS);
  return_status = EXEC_STATUS_INIT_OK;

_app_init_exit:
  return return_status;
}

/** ########## Step 2 ##########
  * Gets the values of the accelerometer in hg and of the gyroscope in mdps.
  * The values are displayed on the terminal.
  * output: EXEC_STATUS_OK if OK, EXEC_STATUS_ERROR in case of error
  */

app_status_t app_process(void)
{
  app_status_t return_status = EXEC_STATUS_ERROR;

  /* ISM330DHCX device 0: get the acceleration value and print it */
  if (ism330dhcx_drv_acc_get_axes(pIsm330dhcx0, &accData) != 0)
  {
    PRINTF("[ERROR] Step 2: Reading acceleration error\n");
    goto _app_process_exit;
  }
  PRINTF("[INFO] Step 2: ACC X=%" PRIi32 " Y=%" PRIi32 " Z=%" PRIi32 "\n", (int32_t)accData.x_axis,
         (int32_t)accData.y_axis, (int32_t)accData.z_axis);

  /* ISM330DHCX device 0: get the gyroscope value and print it */
  if (ism330dhcx_drv_gyro_get_axes(pIsm330dhcx0, &gyroData) != 0)
  {
    PRINTF("[ERROR] Step 2: Reading gyroscope error\n");
    goto _app_process_exit;
  }
  PRINTF("[INFO] Step 2: GYR X=%" PRIi32 " Y=%" PRIi32 " Z=%" PRIi32 "\n", (int32_t)gyroData.x_axis,
         (int32_t)gyroData.y_axis, (int32_t)gyroData.z_axis);


  return_status = EXEC_STATUS_OK;

_app_process_exit:
  return return_status;
}

/**
  * In this example, app_deinit is never called and is provided as a reference only.
  */

app_status_t app_deinit(void)
{
  ism330dhcx_drv_deinit(pIsm330dhcx0);

  return EXEC_STATUS_OK;
}
