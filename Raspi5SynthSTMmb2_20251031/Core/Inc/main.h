/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
	
#include "../../midi.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define I2C_ADDR 99
#define CH_RA_5_Pin GPIO_PIN_2
#define CH_RA_5_GPIO_Port GPIOE
#define CH_RA_2_Pin GPIO_PIN_3
#define CH_RA_2_GPIO_Port GPIOE
#define CH_SW_5_Pin GPIO_PIN_4
#define CH_SW_5_GPIO_Port GPIOE
#define CH_SW_2_Pin GPIO_PIN_5
#define CH_SW_2_GPIO_Port GPIOE
#define CH_RB_1_Pin GPIO_PIN_6
#define CH_RB_1_GPIO_Port GPIOE
#define ONBOARD_LED_Pin GPIO_PIN_13
#define ONBOARD_LED_GPIO_Port GPIOC
#define CH_SW_1_Pin GPIO_PIN_14
#define CH_SW_1_GPIO_Port GPIOC
#define CH_RA_1_Pin GPIO_PIN_15
#define CH_RA_1_GPIO_Port GPIOC
#define CH_AV_8_Pin GPIO_PIN_0
#define CH_AV_8_GPIO_Port GPIOC
#define CH_AV_9_Pin GPIO_PIN_1
#define CH_AV_9_GPIO_Port GPIOC
#define CH_AV_7_Pin GPIO_PIN_2
#define CH_AV_7_GPIO_Port GPIOC
#define CH_AV_10_Pin GPIO_PIN_3
#define CH_AV_10_GPIO_Port GPIOC
#define CH_AV_6_Pin GPIO_PIN_0
#define CH_AV_6_GPIO_Port GPIOA
#define CH_AV_11_Pin GPIO_PIN_1
#define CH_AV_11_GPIO_Port GPIOA
#define CH_AV_5_Pin GPIO_PIN_2
#define CH_AV_5_GPIO_Port GPIOA
#define CH_AV_12_Pin GPIO_PIN_3
#define CH_AV_12_GPIO_Port GPIOA
#define CH_AV_4_Pin GPIO_PIN_4
#define CH_AV_4_GPIO_Port GPIOA
#define CH_AV_13_Pin GPIO_PIN_5
#define CH_AV_13_GPIO_Port GPIOA
#define CH_AV_3_Pin GPIO_PIN_6
#define CH_AV_3_GPIO_Port GPIOA
#define CH_AV_14_Pin GPIO_PIN_7
#define CH_AV_14_GPIO_Port GPIOA
#define CH_AV_2_Pin GPIO_PIN_4
#define CH_AV_2_GPIO_Port GPIOC
#define CH_AV_15_Pin GPIO_PIN_5
#define CH_AV_15_GPIO_Port GPIOC
#define CH_AV_1_Pin GPIO_PIN_0
#define CH_AV_1_GPIO_Port GPIOB
#define CH_AV_16_Pin GPIO_PIN_1
#define CH_AV_16_GPIO_Port GPIOB
#define CH_RB_4_Pin GPIO_PIN_2
#define CH_RB_4_GPIO_Port GPIOB
#define SCROLL_RB_Pin GPIO_PIN_7
#define SCROLL_RB_GPIO_Port GPIOE
#define CH_RA_4_Pin GPIO_PIN_8
#define CH_RA_4_GPIO_Port GPIOE
#define SCROLL_RA_Pin GPIO_PIN_9
#define SCROLL_RA_GPIO_Port GPIOE
#define CH_SW_4_Pin GPIO_PIN_10
#define CH_SW_4_GPIO_Port GPIOE
#define SCROLL_SW_Pin GPIO_PIN_11
#define SCROLL_SW_GPIO_Port GPIOE
#define MASTER_VOL_RB_Pin GPIO_PIN_12
#define MASTER_VOL_RB_GPIO_Port GPIOE
#define CH_RA_9_Pin GPIO_PIN_13
#define CH_RA_9_GPIO_Port GPIOE
#define MASTER_VOL_RA_Pin GPIO_PIN_14
#define MASTER_VOL_RA_GPIO_Port GPIOE
#define MASTER_VOL_SW_Pin GPIO_PIN_15
#define MASTER_VOL_SW_GPIO_Port GPIOE
#define CH_RB_16_Pin GPIO_PIN_12
#define CH_RB_16_GPIO_Port GPIOB
#define CH_RA_13_Pin GPIO_PIN_13
#define CH_RA_13_GPIO_Port GPIOB
#define CH_RA_16_Pin GPIO_PIN_14
#define CH_RA_16_GPIO_Port GPIOB
#define CH_SW_16_Pin GPIO_PIN_15
#define CH_SW_16_GPIO_Port GPIOB
#define CH_RB_15_Pin GPIO_PIN_10
#define CH_RB_15_GPIO_Port GPIOD
#define CH_RA_10_Pin GPIO_PIN_11
#define CH_RA_10_GPIO_Port GPIOD
#define CH_RA_15_Pin GPIO_PIN_12
#define CH_RA_15_GPIO_Port GPIOD
#define CH_RA_6_Pin GPIO_PIN_13
#define CH_RA_6_GPIO_Port GPIOD
#define CH_SW_15_Pin GPIO_PIN_14
#define CH_SW_15_GPIO_Port GPIOD
#define CH_SW_13_Pin GPIO_PIN_15
#define CH_SW_13_GPIO_Port GPIOD
#define CH_RB_14_Pin GPIO_PIN_6
#define CH_RB_14_GPIO_Port GPIOC
#define CH_SW_3_Pin GPIO_PIN_7
#define CH_SW_3_GPIO_Port GPIOC
#define CH_RA_14_Pin GPIO_PIN_8
#define CH_RA_14_GPIO_Port GPIOC
#define CH_RA_3_Pin GPIO_PIN_9
#define CH_RA_3_GPIO_Port GPIOC
#define CH_SW_14_Pin GPIO_PIN_8
#define CH_SW_14_GPIO_Port GPIOA
#define CH_RB_3_Pin GPIO_PIN_9
#define CH_RB_3_GPIO_Port GPIOA
#define CH_RB_13_Pin GPIO_PIN_10
#define CH_RB_13_GPIO_Port GPIOA
#define CH_SW_6_Pin GPIO_PIN_11
#define CH_SW_6_GPIO_Port GPIOA
#define CH_RB_6_Pin GPIO_PIN_15
#define CH_RB_6_GPIO_Port GPIOA
#define CH_RB_12_Pin GPIO_PIN_10
#define CH_RB_12_GPIO_Port GPIOC
#define CH_SW_7_Pin GPIO_PIN_11
#define CH_SW_7_GPIO_Port GPIOC
#define CH_RA_12_Pin GPIO_PIN_12
#define CH_RA_12_GPIO_Port GPIOC
#define CH_RA_7_Pin GPIO_PIN_0
#define CH_RA_7_GPIO_Port GPIOD
#define CH_SW_12_Pin GPIO_PIN_1
#define CH_SW_12_GPIO_Port GPIOD
#define CH_RB_7_Pin GPIO_PIN_2
#define CH_RB_7_GPIO_Port GPIOD
#define CH_RB_11_Pin GPIO_PIN_3
#define CH_RB_11_GPIO_Port GPIOD
#define CH_SW_8_Pin GPIO_PIN_4
#define CH_SW_8_GPIO_Port GPIOD
#define CH_RA_11_Pin GPIO_PIN_5
#define CH_RA_11_GPIO_Port GPIOD
#define CH_RA_8_Pin GPIO_PIN_6
#define CH_RA_8_GPIO_Port GPIOD
#define CH_SW_11_Pin GPIO_PIN_7
#define CH_SW_11_GPIO_Port GPIOD
#define CH_RB_8_Pin GPIO_PIN_3
#define CH_RB_8_GPIO_Port GPIOB
#define CH_RB_10_Pin GPIO_PIN_4
#define CH_RB_10_GPIO_Port GPIOB
#define CH_SW_9_Pin GPIO_PIN_5
#define CH_SW_9_GPIO_Port GPIOB
#define CH_SW_10_Pin GPIO_PIN_8
#define CH_SW_10_GPIO_Port GPIOB
#define CH_RB_9_Pin GPIO_PIN_9
#define CH_RB_9_GPIO_Port GPIOB
#define CH_RB_5_Pin GPIO_PIN_0
#define CH_RB_5_GPIO_Port GPIOE
#define CH_RB_2_Pin GPIO_PIN_1
#define CH_RB_2_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */
	
#define _EVENT_FLAGS_MSK_UPDATE_ENCODERS 0x00000001U
#define _EVENT_FLAGS_MSK_UPDATE_PUSHBUTTONS 0x00000010U
#define _EVENT_FLAGS_MSK_UPDATE_SLIDERS 0x00000100U
#define _EVENT_FLAGS_MSK_I2C_RX 0x00001000U
#define _EVENT_FLAGS_MSK_I2C_TX 0x00010000U
	
#define _ON_BOARD_LED_BLINK_PERIOD_MS 500U	
#define _ON_BOARD_LED_SWITCH_ON HAL_GPIO_WritePin(ONBOARD_LED_GPIO_Port, ONBOARD_LED_Pin, 0)
#define _ON_BOARD_LED_SWITCH_OFF HAL_GPIO_WritePin(ONBOARD_LED_GPIO_Port, ONBOARD_LED_Pin, 1)
	
#define _CONTROL_BOARD_LED_YELLOW_ON HAL_GPIO_WritePin(LED_1_OUT_GPIO_Port, LED_1_OUT_Pin, 1)
#define _CONTROL_BOARD_LED_YELLOW_OFF HAL_GPIO_WritePin(LED_1_OUT_GPIO_Port, LED_1_OUT_Pin, 0)
	
#define _CONTROL_BOARD_LED_GREEN_ON HAL_GPIO_WritePin(LED_2_OUT_GPIO_Port, LED_2_OUT_Pin, 1)
#define _CONTROL_BOARD_LED_GREEN_OFF HAL_GPIO_WritePin(LED_2_OUT_GPIO_Port, LED_2_OUT_Pin, 0)
	
// Scanning periods - try to avoid sync.
#define _MAIN_TASK_PERIOD_MS 10U
#define _SLIDERS_SCAN_PERIOD_MS	23U	
#define _PUSHBUTTONS_SCAN_PERIOD_MS	19U
#define _ROTARY_ENCODERS_SCAN_PERIOD_MS	3U
	
#define _NUM_OF_SLIDERS 16
#define _MAX_SLIDER_VAL 4000
#define _SLIDERS_AVR_FACTOR 0.5
#define _SLIDER_MIN_CHANGE 50 // to avoid noise
	
#define _NUM_OF_ENCODERS 18
#define _NUM_OF_PUSHBUTTONS _NUM_OF_ENCODERS
	
#define _NUM_OF_FUNCTION_PUSHBUTTONS 5 // On control board.
	
#define _INPUT_PIN_LOW 0
#define _INPUT_PIN_HIGH 1
#define _STATE_PRESSED 0
#define _STATE_RELEASED 1

/* USED ROTARY ENCODERS PROVIDES ONLY 3 STATES: 0, 1 and 3 !!!!!? */
#define _ROTARY_STATE_START 0
#define _ROTARY_STATE_CW_START 1
#define _ROTARY_STATE_CW_MID 2
#define _ROTARY_STATE_CW_END 3
#define _ROTARY_STATE_CCW_START 4
#define _ROTARY_STATE_CCW_MID 5
#define _ROTARY_STATE_CCW_END 6	
	
#define _MIDI_UART 0
#define _CONTROL_UART 1
	
#define _UART_RX_MSSG_MAX_LENGTH 1
#define _UART_TX_MSSG_MAX_LENGTH 64
	
	
#define _I2C_MESSAGES_BUFFERS_LENGTH 256	
#define _I2C_SLAVE_RX_MSSG_MAX_LENGTH _I2C_MESSAGES_BUFFERS_LENGTH
#define _I2C_SLAVE_TX_MSSG_MAX_LENGTH _I2C_MESSAGES_BUFFERS_LENGTH
	
/* I2C Registers */
#define _I2C_REG_NONE					(uint8_t)0x70
#define _I2C_REG_DEVICE_INFO			(uint8_t)0x71
#define _I2C_REG_CONTROL_DATA			(uint8_t)0x72
#define _I2C_REG_CONTROL_DATA_LEN		(uint8_t)0x73
#define _I2C_REG_EX_MIDI_RX_DATA		(uint8_t)0x74
#define _I2C_REG_EX_MIDI_RX_DATA_LEN	(uint8_t)0x75

/* I2C Data Handling IDs*/
#define _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_CONTROL_DATA			20
#define _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_CONTROL_DATA_LEN		21
#define _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_EXT_MIDI_RX_DATA		22
#define _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_EXT_MIDI_RX_DATA_LEN	23
#define _HANDLE_I2C_TX_DATA_ACTION_ID_DEVICE_INFO				24
	
/* I2C RX State */
#define _I2C_READ_REG				1
#define _I2C_READ_EXT_MIDI_TX_DATA	2
	

/* Control IDs */
	
#define _I2C_CONTROL_ENCODER_1  0x40
#define _I2C_CONTROL_ENCODER_2  0x41
#define _I2C_CONTROL_ENCODER_3  0x42
#define _I2C_CONTROL_ENCODER_4  0x43
#define _I2C_CONTROL_ENCODER_5  0x44
#define _I2C_CONTROL_ENCODER_6  0x45
#define _I2C_CONTROL_ENCODER_7  0x46
#define _I2C_CONTROL_ENCODER_8  0x47
#define _I2C_CONTROL_ENCODER_9  0x48
#define _I2C_CONTROL_ENCODER_10 0x49
#define _I2C_CONTROL_ENCODER_11 0x4a
#define _I2C_CONTROL_ENCODER_12 0x4b
#define _I2C_CONTROL_ENCODER_13 0x4c
#define _I2C_CONTROL_ENCODER_14 0x4d
#define _I2C_CONTROL_ENCODER_15 0x4e
#define _I2C_CONTROL_ENCODER_16 0x4f
	
#define _I2C_CONTROL_ENCODER_SCROLL 0x50	
#define _I2C_CONTROL_ENCODER_MASTER_VOLUME 0x51
	
#define _I2C_CONTROL_SLIDER_1  0x60
#define _I2C_CONTROL_SLIDER_2  0x61
#define _I2C_CONTROL_SLIDER_3  0x62
#define _I2C_CONTROL_SLIDER_4  0x63
#define _I2C_CONTROL_SLIDER_5  0x64
#define _I2C_CONTROL_SLIDER_6  0x65
#define _I2C_CONTROL_SLIDER_7  0x66
#define _I2C_CONTROL_SLIDER_8  0x67
#define _I2C_CONTROL_SLIDER_9  0x68
#define _I2C_CONTROL_SLIDER_10 0x69
#define _I2C_CONTROL_SLIDER_11 0x6a
#define _I2C_CONTROL_SLIDER_12 0x6b
#define _I2C_CONTROL_SLIDER_13 0x6c
#define _I2C_CONTROL_SLIDER_14 0x6d
#define _I2C_CONTROL_SLIDER_15 0x6e
#define _I2C_CONTROL_SLIDER_16 0x6f
	
#define _I2C_CONTROL_YELLOW_LED 0x55
#define _I2C_CONTROL_GREEN_LED  0x57
	
#define _I2C_CONTROL_PUSHBUTTON_OK		0x58
#define _I2C_CONTROL_PUSHBUTTON_UP		0x59
#define _I2C_CONTROL_PUSHBUTTON_DOWN	0x5a
#define _I2C_CONTROL_PUSHBUTTON_LEFT	0x5b
#define _I2C_CONTROL_PUSHBUTTON_RIGHT	0x5c
	


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
