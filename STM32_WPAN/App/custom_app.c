/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    App/custom_app.c
  * @author  MCD Application Team
  * @brief   Custom Example Application (Server)
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "app_common.h"
#include "dbg_trace.h"
#include "ble.h"
#include "custom_app.h"
#include "custom_stm.h"
#include "stm32_seq.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "OV7670_wb55_lib.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef struct
{
  /* MyP2PS */
  uint8_t               Msg_c_Notification_Status;
  /* USER CODE BEGIN CUSTOM_APP_Context_t */
  uint8_t               SW1_Status;
  uint8_t               SW2_Status;
  uint8_t               val;
  /* USER CODE END CUSTOM_APP_Context_t */

  uint16_t              ConnectionHandle;
} Custom_App_Context_t;

/* USER CODE BEGIN PTD */
uint8_t i = 0;
/* USER CODE END PTD */

/* Private defines ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macros -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/**
 * START of Section BLE_APP_CONTEXT
 */

PLACE_IN_SECTION("BLE_APP_CONTEXT") static Custom_App_Context_t Custom_App_Context;

/**
 * END of Section BLE_APP_CONTEXT
 */

uint8_t UpdateCharData[247];
uint8_t NotifyCharData[247];

/* USER CODE BEGIN PV */
uint8_t flag=0;
uint8_t GET_FRAME=0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* MyP2PS */
static void Custom_Msg_c_Update_Char(void);
static void Custom_Msg_c_Send_Notification(void);

/* USER CODE BEGIN PFP */
void Button_Tasks(void);
/* USER CODE END PFP */

/* Functions Definition ------------------------------------------------------*/
void Custom_STM_App_Notification(Custom_STM_App_Notification_evt_t *pNotification)
{
  /* USER CODE BEGIN CUSTOM_STM_App_Notification_1 */

  /* USER CODE END CUSTOM_STM_App_Notification_1 */
  switch (pNotification->Custom_Evt_Opcode)
  {
    /* USER CODE BEGIN CUSTOM_STM_App_Notification_Custom_Evt_Opcode */

    /* USER CODE END CUSTOM_STM_App_Notification_Custom_Evt_Opcode */

    /* MyP2PS */
    case CUSTOM_STM_LED_C_READ_EVT:
      /* USER CODE BEGIN CUSTOM_STM_LED_C_READ_EVT */

      /* USER CODE END CUSTOM_STM_LED_C_READ_EVT */
      break;

    case CUSTOM_STM_LED_C_WRITE_NO_RESP_EVT:
      /* USER CODE BEGIN CUSTOM_STM_LED_C_WRITE_NO_RESP_EVT */
    	APP_DBG_MSG("\r\n\r** CUSTOM_STM_LED_C_WRITE_NO_RESP_EVT \n");
    	APP_DBG_MSG("\r\n\r** Write Data: 0x%02X %02X \n", pNotification->DataTransfered.pPayload[0], pNotification->DataTransfered.pPayload[1]);
    	 if(pNotification->DataTransfered.pPayload[1] == 0x01)
    	      {
    	        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
    	      }
    	      if(pNotification->DataTransfered.pPayload[1] == 0x00)
    	      {
    	    	  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
    	      }
      /* USER CODE END CUSTOM_STM_LED_C_WRITE_NO_RESP_EVT */
      break;

    case CUSTOM_STM_MSG_C_NOTIFY_ENABLED_EVT:
      /* USER CODE BEGIN CUSTOM_STM_MSG_C_NOTIFY_ENABLED_EVT */
    	APP_DBG_MSG("\r\n\r** CUSTOM_STM_BUTTON_C_NOTIFY_ENABLED_EVT \n");

    	    	      Custom_App_Context.Msg_c_Notification_Status = 1;
      /* USER CODE END CUSTOM_STM_MSG_C_NOTIFY_ENABLED_EVT */
      break;

    case CUSTOM_STM_MSG_C_NOTIFY_DISABLED_EVT:
      /* USER CODE BEGIN CUSTOM_STM_MSG_C_NOTIFY_DISABLED_EVT */
    	APP_DBG_MSG("\r\n\r** CUSTOM_STM_BUTTON_C_NOTIFY_DISABLED_EVT \n");

    	    	      Custom_App_Context.Msg_c_Notification_Status = 0;
      /* USER CODE END CUSTOM_STM_MSG_C_NOTIFY_DISABLED_EVT */
      break;

    default:
      /* USER CODE BEGIN CUSTOM_STM_App_Notification_default */

      /* USER CODE END CUSTOM_STM_App_Notification_default */
      break;
  }
  /* USER CODE BEGIN CUSTOM_STM_App_Notification_2 */

  /* USER CODE END CUSTOM_STM_App_Notification_2 */
  return;
}

void Custom_APP_Notification(Custom_App_ConnHandle_Not_evt_t *pNotification)
{
  /* USER CODE BEGIN CUSTOM_APP_Notification_1 */

  /* USER CODE END CUSTOM_APP_Notification_1 */

  switch (pNotification->Custom_Evt_Opcode)
  {
    /* USER CODE BEGIN CUSTOM_APP_Notification_Custom_Evt_Opcode */

    /* USER CODE END P2PS_CUSTOM_Notification_Custom_Evt_Opcode */
    case CUSTOM_CONN_HANDLE_EVT :
      /* USER CODE BEGIN CUSTOM_CONN_HANDLE_EVT */

      /* USER CODE END CUSTOM_CONN_HANDLE_EVT */
      break;

    case CUSTOM_DISCON_HANDLE_EVT :
      /* USER CODE BEGIN CUSTOM_DISCON_HANDLE_EVT */

      /* USER CODE END CUSTOM_DISCON_HANDLE_EVT */
      break;

    default:
      /* USER CODE BEGIN CUSTOM_APP_Notification_default */

      /* USER CODE END CUSTOM_APP_Notification_default */
      break;
  }

  /* USER CODE BEGIN CUSTOM_APP_Notification_2 */

  /* USER CODE END CUSTOM_APP_Notification_2 */

  return;
}

void Custom_APP_Init(void)
{
  /* USER CODE BEGIN CUSTOM_APP_Init */
	UTIL_SEQ_RegTask(1<< CFG_TASK_SW1_BUTTON_PUSHED_ID, UTIL_SEQ_RFU, Button_Tasks);
	UTIL_SEQ_RegTask(1<< CFG_TASK_SW2_BUTTON_PUSHED_ID, UTIL_SEQ_RFU, Button_Tasks);
	UTIL_SEQ_RegTask(1<< CFG_TASK_TIMER_EVT_ID, UTIL_SEQ_RFU, Button_Tasks);
	//UTIL_SEQ_RegTask(1<< CFG_TASK_TIMER_EVT_ID, UTIL_SEQ_RFU, Custom_Msg_c_Send_Notification);


	  Custom_App_Context.Msg_c_Notification_Status = 0;
	  Custom_App_Context.SW1_Status = 0;
	  Custom_App_Context.SW2_Status = 0;
	/*
	  Custom_App_Context.Sample_not_value.Max = 0xFF;
	  	Custom_App_Context.Sample_not_value.Min = 0x00;
	  	Custom_App_Context.Sample_not_value.Value = Custom_App_Context.Sample_not_value.Min;
	  	Custom_STM_App_Update_Char(CUSTOM_STM_VIB_SAM, DUMMY_DATA);

	  	APP_DBG_MSG("\n**APP_INIT FINISHED!**\n");
	  	*/
  /* USER CODE END CUSTOM_APP_Init */
  return;
}

/* USER CODE BEGIN FD */

/* USER CODE END FD */

/*************************************************************
 *
 * LOCAL FUNCTIONS
 *
 *************************************************************/

/* MyP2PS */
void Custom_Msg_c_Update_Char(void) /* Property Read */
{
  uint8_t updateflag = 0;

  /* USER CODE BEGIN Msg_c_UC_1*/

  /* USER CODE END Msg_c_UC_1*/

  if (updateflag != 0)
  {
    Custom_STM_App_Update_Char(CUSTOM_STM_MSG_C, (uint8_t *)UpdateCharData);
  }

  /* USER CODE BEGIN Msg_c_UC_Last*/

  /* USER CODE END Msg_c_UC_Last*/
  return;
}

void Custom_Msg_c_Send_Notification(void) /* Property Notification */
{
	uint8_t updateflag = 0;

	  /* USER CODE BEGIN Switch_c_NS_1*/

	  uint8_t test[32]={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31};
	  uint16_t testo[100]={0};

		  if(Custom_App_Context.Msg_c_Notification_Status)
			{
			  for(uint16_t k = 0; k<320*120;k=k+100){
				  P2PS_NOTIFY_INT8(P2P_NOTIFY_CHAR_UUID, (uint8_t *)frame_buffer0+k, 100);
			  }
			  for(uint16_t k = 0; k<320*120;k=k+100){
				  P2PS_NOTIFY_INT8(P2P_NOTIFY_CHAR_UUID, (uint8_t *)frame_buffer1+k, 100);
				  }
			  for(uint16_t k = 0; k<320*120;k=k+100){
				  P2PS_NOTIFY_INT8(P2P_NOTIFY_CHAR_UUID, (uint8_t *)frame_buffer2+k, 100);
				  }
			  for(uint16_t k = 0; k<320*120;k=k+100){
				  P2PS_NOTIFY_INT8(P2P_NOTIFY_CHAR_UUID, (uint8_t *)frame_buffer3+k, 100);
				  }
			}
		 else
		 {
		   APP_DBG_MSG("-- CUSTOM APPLICATION : CAN'T INFORM CLIENT -  NOTIFICATION DISABLED\n");
		 }
	  /* USER CODE END Switch_c_NS_1*/

	  if (updateflag != 0)
	  {
	    Custom_STM_App_Update_Char(CUSTOM_STM_MSG_C, (uint8_t *)NotifyCharData);
	  }

	  /* USER CODE BEGIN Switch_c_NS_Last*/

	  /* USER CODE END Switch_c_NS_Last*/

	  return;
}

void Button_Tasks(void)
{
	uint16_t testo[100]={0};

		 if(Custom_App_Context.Msg_c_Notification_Status)
			{
			  memset(testo,i++,100);
			  			  P2PS_NOTIFY_INT8(P2P_NOTIFY_CHAR_UUID, (uint8_t *)testo, 100);
			}

		 else
		 {
		   APP_DBG_MSG("-- CUSTOM APPLICATION : CAN'T INFORM CLIENT -  NOTIFICATION DISABLED\n");
		 }
	  return;
}

/* USER CODE BEGIN FD_LOCAL_FUNCTIONS*/
void P2PS_APP_SW1_Button_Action(void)
  {
	APP_DBG_MSG("\r\nFLAG = 0\t Stream halt");
    UTIL_SEQ_SetTask(1<<CFG_TASK_SW1_BUTTON_PUSHED_ID, CFG_SCH_PRIO_0);
    flag=0;
    return;
  }
void P2PS_APP_SW2_Button_Action(void)
  {
	APP_DBG_MSG("\r\nFLAG = 1\t Streaming");
    UTIL_SEQ_SetTask(1<<CFG_TASK_SW2_BUTTON_PUSHED_ID, CFG_SCH_PRIO_0);
    flag=1;

    return;
  }

void P2PS_APP_Tim_Action(void){

	if (flag){
	UTIL_SEQ_SetTask(1<<CFG_TASK_TIMER_EVT_ID, CFG_SCH_PRIO_0);
	HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
	}
	return;
}


/* USER CODE END FD_LOCAL_FUNCTIONS*/
