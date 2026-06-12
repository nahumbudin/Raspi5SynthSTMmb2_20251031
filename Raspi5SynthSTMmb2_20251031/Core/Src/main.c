/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef StaticTask_t osStaticThreadDef_t;
typedef StaticQueue_t osStaticMessageQDef_t;
/* USER CODE BEGIN PTD */

typedef struct {
	// object data type
	uint8_t Buf[_UART_RX_MSSG_MAX_LENGTH];
	uint16_t data_size;
	uint8_t uartid;
} UART_RX_MSGQUEUE_OBJ_t;

typedef struct {
	// object data type
	uint8_t Buf[_UART_TX_MSSG_MAX_LENGTH];
	uint16_t data_size;
	uint8_t uartid;
} UART_TX_MSGQUEUE_OBJ_t;

typedef struct { 
	uint8_t current_input_val;
	uint8_t prev_input_val;
	uint8_t state;
	uint8_t prev_state;
} PUSHBUTTON_OBJ_t;

typedef struct { 
	uint8_t current_input_a_val;
	uint8_t current_input_b_val;
	uint8_t transient_state;
	uint8_t prev_transient_state;
	uint8_t count;
	uint8_t prev_count;
	PUSHBUTTON_OBJ_t encoder_pushbutton;
} ROTARY_ENCODER_OBJ_t;

typedef struct {
	uint32_t adc_avr_value;
	uint32_t prev_adc_avr_value;
} SLIDER_OBJ_t;

typedef struct {
	uint16_t led_on_ms;
	uint16_t led_off_ms;
} LED_BLINK_PARAMS_OBJ_t;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;

I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart3;

/* Definitions for mainTask */
osThreadId_t mainTaskHandle;
uint32_t mainTaskBuffer[ 128 ];
osStaticThreadDef_t mainTaskControlBlock;
const osThreadAttr_t mainTask_attributes = {
  .name = "mainTask",
  .cb_mem = &mainTaskControlBlock,
  .cb_size = sizeof(mainTaskControlBlock),
  .stack_mem = &mainTaskBuffer[0],
  .stack_size = sizeof(mainTaskBuffer),
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for exMidiUartRxTask */
osThreadId_t exMidiUartRxTaskHandle;
uint32_t exMidiUartRxTaskBuffer[ 128 ];
osStaticThreadDef_t exMidiUartRxTaskControlBlock;
const osThreadAttr_t exMidiUartRxTask_attributes = {
  .name = "exMidiUartRxTask",
  .cb_mem = &exMidiUartRxTaskControlBlock,
  .cb_size = sizeof(exMidiUartRxTaskControlBlock),
  .stack_mem = &exMidiUartRxTaskBuffer[0],
  .stack_size = sizeof(exMidiUartRxTaskBuffer),
  .priority = (osPriority_t) osPriorityRealtime5,
};
/* Definitions for exMidiUartTxTask */
osThreadId_t exMidiUartTxTaskHandle;
uint32_t exMidiUartTxTaskBuffer[ 128 ];
osStaticThreadDef_t exMidiUartTxTaskControlBlock;
const osThreadAttr_t exMidiUartTxTask_attributes = {
  .name = "exMidiUartTxTask",
  .cb_mem = &exMidiUartTxTaskControlBlock,
  .cb_size = sizeof(exMidiUartTxTaskControlBlock),
  .stack_mem = &exMidiUartTxTaskBuffer[0],
  .stack_size = sizeof(exMidiUartTxTaskBuffer),
  .priority = (osPriority_t) osPriorityRealtime5,
};
/* Definitions for updateRotaryEncodersTask */
osThreadId_t updateRotaryEncodersTaskHandle;
uint32_t updateRotaryEncodersTaskBuffer[ 128 ];
osStaticThreadDef_t updateRotaryEncodersTaskControlBlock;
const osThreadAttr_t updateRotaryEncodersTask_attributes = {
  .name = "updateRotaryEncodersTask",
  .cb_mem = &updateRotaryEncodersTaskControlBlock,
  .cb_size = sizeof(updateRotaryEncodersTaskControlBlock),
  .stack_mem = &updateRotaryEncodersTaskBuffer[0],
  .stack_size = sizeof(updateRotaryEncodersTaskBuffer),
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for updateSlidersTask */
osThreadId_t updateSlidersTaskHandle;
uint32_t updateSlidersTaskBuffer[ 128 ];
osStaticThreadDef_t updateSlidersTaskControlBlock;
const osThreadAttr_t updateSlidersTask_attributes = {
  .name = "updateSlidersTask",
  .cb_mem = &updateSlidersTaskControlBlock,
  .cb_size = sizeof(updateSlidersTaskControlBlock),
  .stack_mem = &updateSlidersTaskBuffer[0],
  .stack_size = sizeof(updateSlidersTaskBuffer),
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for updateYellowLedTask */
osThreadId_t updateYellowLedTaskHandle;
uint32_t updateYellowLedTaskBuffer[ 128 ];
osStaticThreadDef_t updateYellowLedTaskControlBlock;
const osThreadAttr_t updateYellowLedTask_attributes = {
  .name = "updateYellowLedTask",
  .cb_mem = &updateYellowLedTaskControlBlock,
  .cb_size = sizeof(updateYellowLedTaskControlBlock),
  .stack_mem = &updateYellowLedTaskBuffer[0],
  .stack_size = sizeof(updateYellowLedTaskBuffer),
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for updateGreenLedTask */
osThreadId_t updateGreenLedTaskHandle;
uint32_t updateGreenLedTaskBuffer[ 128 ];
osStaticThreadDef_t updateGreenLedTaskControlBlock;
const osThreadAttr_t updateGreenLedTask_attributes = {
  .name = "updateGreenLedTask",
  .cb_mem = &updateGreenLedTaskControlBlock,
  .cb_size = sizeof(updateGreenLedTaskControlBlock),
  .stack_mem = &updateGreenLedTaskBuffer[0],
  .stack_size = sizeof(updateGreenLedTaskBuffer),
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for i2cSlaveRxTask */
osThreadId_t i2cSlaveRxTaskHandle;
uint32_t i2cSlaveRxTaskBuffer[ 128 ];
osStaticThreadDef_t i2cSlaveRxTaskControlBlock;
const osThreadAttr_t i2cSlaveRxTask_attributes = {
  .name = "i2cSlaveRxTask",
  .cb_mem = &i2cSlaveRxTaskControlBlock,
  .cb_size = sizeof(i2cSlaveRxTaskControlBlock),
  .stack_mem = &i2cSlaveRxTaskBuffer[0],
  .stack_size = sizeof(i2cSlaveRxTaskBuffer),
  .priority = (osPriority_t) osPriorityRealtime5,
};
/* Definitions for i2cSlaveTxTask */
osThreadId_t i2cSlaveTxTaskHandle;
uint32_t i2cSlaveTxTaskBuffer[ 128 ];
osStaticThreadDef_t i2cSlaveTxTaskControlBlock;
const osThreadAttr_t i2cSlaveTxTask_attributes = {
  .name = "i2cSlaveTxTask",
  .cb_mem = &i2cSlaveTxTaskControlBlock,
  .cb_size = sizeof(i2cSlaveTxTaskControlBlock),
  .stack_mem = &i2cSlaveTxTaskBuffer[0],
  .stack_size = sizeof(i2cSlaveTxTaskBuffer),
  .priority = (osPriority_t) osPriorityRealtime5,
};
/* Definitions for extMidiUartTxQueue */
osMessageQueueId_t extMidiUartTxQueueHandle;
uint8_t extMidiUartTxQueue01Buffer[ 32 * sizeof( UART_TX_MSGQUEUE_OBJ_t ) ];
osStaticMessageQDef_t extMidiUartTxQueue01ControlBlock;
const osMessageQueueAttr_t extMidiUartTxQueue_attributes = {
  .name = "extMidiUartTxQueue",
  .cb_mem = &extMidiUartTxQueue01ControlBlock,
  .cb_size = sizeof(extMidiUartTxQueue01ControlBlock),
  .mq_mem = &extMidiUartTxQueue01Buffer,
  .mq_size = sizeof(extMidiUartTxQueue01Buffer)
};
/* Definitions for extMidiUartRxQueue */
osMessageQueueId_t extMidiUartRxQueueHandle;
uint8_t extMidiUartRxQueueBuffer[ 32 * sizeof( UART_RX_MSGQUEUE_OBJ_t ) ];
osStaticMessageQDef_t extMidiUartRxQueueControlBlock;
const osMessageQueueAttr_t extMidiUartRxQueue_attributes = {
  .name = "extMidiUartRxQueue",
  .cb_mem = &extMidiUartRxQueueControlBlock,
  .cb_size = sizeof(extMidiUartRxQueueControlBlock),
  .mq_mem = &extMidiUartRxQueueBuffer,
  .mq_size = sizeof(extMidiUartRxQueueBuffer)
};
/* Definitions for yellowLedInputQueue */
osMessageQueueId_t yellowLedInputQueueHandle;
uint8_t yellowLedInputQueueBuffer[ 32 * sizeof( LED_BLINK_PARAMS_OBJ_t ) ];
osStaticMessageQDef_t yellowLedInputQueueControlBlock;
const osMessageQueueAttr_t yellowLedInputQueue_attributes = {
  .name = "yellowLedInputQueue",
  .cb_mem = &yellowLedInputQueueControlBlock,
  .cb_size = sizeof(yellowLedInputQueueControlBlock),
  .mq_mem = &yellowLedInputQueueBuffer,
  .mq_size = sizeof(yellowLedInputQueueBuffer)
};
/* Definitions for greenLedInputQueue */
osMessageQueueId_t greenLedInputQueueHandle;
uint8_t greenLedInputQueueBuffer[ 32 * sizeof( LED_BLINK_PARAMS_OBJ_t ) ];
osStaticMessageQDef_t greenLedInputQueueControlBlock;
const osMessageQueueAttr_t greenLedInputQueue_attributes = {
  .name = "greenLedInputQueue",
  .cb_mem = &greenLedInputQueueControlBlock,
  .cb_size = sizeof(greenLedInputQueueControlBlock),
  .mq_mem = &greenLedInputQueueBuffer,
  .mq_size = sizeof(greenLedInputQueueBuffer)
};
/* Definitions for onBoardLedTimer */
osTimerId_t onBoardLedTimerHandle;
const osTimerAttr_t onBoardLedTimer_attributes = {
  .name = "onBoardLedTimer"
};
/* Definitions for updateSlidersTimer */
osTimerId_t updateSlidersTimerHandle;
const osTimerAttr_t updateSlidersTimer_attributes = {
  .name = "updateSlidersTimer"
};
/* Definitions for updateRotaryEncodersTimer */
osTimerId_t updateRotaryEncodersTimerHandle;
const osTimerAttr_t updateRotaryEncodersTimer_attributes = {
  .name = "updateRotaryEncodersTimer"
};
/* Definitions for updateLedsTimer */
osTimerId_t updateLedsTimerHandle;
const osTimerAttr_t updateLedsTimer_attributes = {
  .name = "updateLedsTimer"
};
/* Definitions for i2cTxDataAccessMutex01 */
osMutexId_t i2cTxDataAccessMutex01Handle;
const osMutexAttr_t i2cTxDataAccessMutex01_attributes = {
  .name = "i2cTxDataAccessMutex01"
};
/* Definitions for updateRotaryEncodersEvent */
osEventFlagsId_t updateRotaryEncodersEventHandle;
const osEventFlagsAttr_t updateRotaryEncodersEvent_attributes = {
  .name = "updateRotaryEncodersEvent"
};
/* Definitions for updatePushbuttonsEvent */
osEventFlagsId_t updatePushbuttonsEventHandle;
const osEventFlagsAttr_t updatePushbuttonsEvent_attributes = {
  .name = "updatePushbuttonsEvent"
};
/* Definitions for updateSlidersEvent */
osEventFlagsId_t updateSlidersEventHandle;
const osEventFlagsAttr_t updateSlidersEvent_attributes = {
  .name = "updateSlidersEvent"
};
/* Definitions for i2cRxEvent */
osEventFlagsId_t i2cRxEventHandle;
const osEventFlagsAttr_t i2cRxEvent_attributes = {
  .name = "i2cRxEvent"
};
/* Definitions for i2cTxEvent */
osEventFlagsId_t i2cTxEventHandle;
const osEventFlagsAttr_t i2cTxEvent_attributes = {
  .name = "i2cTxEvent"
};
/* USER CODE BEGIN PV */

/* Holds last ADC read values */
uint32_t adc_channels_buffer[_NUM_OF_SLIDERS];

uint8_t midi_uart_rx_bytes[2];

/* Used for building MIDI SYSEX messages for each control event */
uint8_t midi_control_messages_buffer[_I2C_MESSAGES_BUFFERS_LENGTH] = { 0 };
/* Used for counting the control message buffer valid data bytes. */
uint8_t midi_control_messages_data_size = 0;

/* Used for counting the ext midi interface rx message buffer valid data bytes. */
uint8_t ext_rx_midi_control_messages_buffer[_I2C_MESSAGES_BUFFERS_LENGTH] = { 0 };
/* Used for counting the ext midi interface rx  message buffer valid data bytes. */
uint8_t ext_rx_midi_control_messages_data_size = 0;
/* Holds the I2C read state (read reg num, read data.... */
uint8_t i2c_read_state = _I2C_READ_REG;

// Where new UART data is written
uint16_t ext_rx_midi_buffer_write_idx = 0; 
// Where I2C master reads from
uint16_t ext_rx_midi_buffer_read_idx = 0; 
// Bytes available to read
volatile uint16_t ext_rx_midi_buffer_count = 0; 

// MIDI message queue for complete messages
#define MAX_MIDI_MESSAGES 32
typedef struct {
	uint8_t messages[MAX_MIDI_MESSAGES][_MIDI_PARSER_COMMAND_BUFFER_LEN];
	uint8_t write_idx;
	uint8_t read_idx;
	uint8_t count;
} MidiMessageQueue_t;

volatile MidiMessageQueue_t complete_midi_messages = { 0 };

// TODO: add ext midi stream handling

/* Used for holding the I2C TX data. */uint8_t i2c_slave_tx_buffer[_I2C_SLAVE_TX_MSSG_MAX_LENGTH] = { 0 };
/* Used for holding the I2C RX data. */
uint8_t i2c_slave_rx_buffer[_I2C_SLAVE_RX_MSSG_MAX_LENGTH] = { 0 };
/* Counts the number of valid bytes in the I2C tx buffer */
uint16_t i2c_slave_tx_data_size = 0;
/* Holds the last received I2C register number */
uint8_t i2c_register_address = _I2C_REG_NONE;

/* DEBUG */
uint16_t rotary_test_vector[64] = { 0 };
uint16_t rotary_test_counter = 0;

// Might need editing depending on the rotary encoders functionality !!!!
const uint8_t ROTARY_ENCODER_state_transition_table[7][4] = { 
		
	{ _ROTARY_STATE_CW_START, _ROTARY_STATE_START, _ROTARY_STATE_START, _ROTARY_STATE_CCW_START },
	{ _ROTARY_STATE_CW_START, _ROTARY_STATE_CW_MID, _ROTARY_STATE_CW_MID, _ROTARY_STATE_START },
	{ _ROTARY_STATE_START, _ROTARY_STATE_CW_MID, _ROTARY_STATE_CW_MID, _ROTARY_STATE_CW_END },
	{ _ROTARY_STATE_CW_START, _ROTARY_STATE_START, _ROTARY_STATE_START, _ROTARY_STATE_CW_END },
	{ _ROTARY_STATE_START, _ROTARY_STATE_CCW_MID, _ROTARY_STATE_START, _ROTARY_STATE_CCW_START },
	{ _ROTARY_STATE_CCW_END, _ROTARY_STATE_CCW_MID, _ROTARY_STATE_START, _ROTARY_STATE_START },
	{ _ROTARY_STATE_CCW_END, _ROTARY_STATE_START, _ROTARY_STATE_START, _ROTARY_STATE_CCW_START }	
};

// State transition table for quadrature decoding
// This table is more forgiving and catches all valid transitions
static const int8_t transitionTable[16] = {
	0,		// 0000: no change
	1,		// 0001: CW
   - 1,		// 0010: CCW
    0,		// 0011: invalid (skip)
   - 1,		// 0100: CCW
    0,		// 0101: no change
    0,		// 0110: invalid (skip)
    1,		// 0111: CW
    1,		// 1000: CW
    0,		// 1001: invalid (skip)
    0,		// 1010: no change
   - 1,		// 1011: CCW
    0,		// 1100: invalid (skip)
   - 1,		// 1101: CCW
    1,		// 1110: CW
    0		// 1111: no change
};

ROTARY_ENCODER_OBJ_t rotary_encoder_1 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_2 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_3 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_4 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_5 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_6 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_7 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_8 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_9 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_10 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_11 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_12 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_13 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_14 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_15 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_16 = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_scroll = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t rotary_encoder_master_volume = { 
	.current_input_a_val = _INPUT_PIN_HIGH,
	.current_input_b_val = _INPUT_PIN_HIGH,
	.transient_state = _ROTARY_STATE_START,
	.prev_transient_state = _ROTARY_STATE_START,
	.count = 0,
	.prev_count = 0,
	.encoder_pushbutton.current_input_val = _INPUT_PIN_HIGH,
	.encoder_pushbutton.prev_input_val = _INPUT_PIN_HIGH, 
	.encoder_pushbutton.state = _STATE_RELEASED
};

ROTARY_ENCODER_OBJ_t *encoders[_NUM_OF_ENCODERS] = { 
	&rotary_encoder_1,
	&rotary_encoder_2,
	&rotary_encoder_3,
	&rotary_encoder_4,
	&rotary_encoder_5,
	&rotary_encoder_6,
	&rotary_encoder_7,
	&rotary_encoder_8,
	&rotary_encoder_9,
	&rotary_encoder_10,
	&rotary_encoder_11,
	&rotary_encoder_12,
	&rotary_encoder_13,
	&rotary_encoder_14,
	&rotary_encoder_15,
	&rotary_encoder_16,
	&rotary_encoder_scroll,
	&rotary_encoder_master_volume
};

SLIDER_OBJ_t slider_1 = { 0 };
SLIDER_OBJ_t slider_2 = { 0 };
SLIDER_OBJ_t slider_3 = { 0 };
SLIDER_OBJ_t slider_4 = { 0 };
SLIDER_OBJ_t slider_5 = { 0 };
SLIDER_OBJ_t slider_6 = { 0 };
SLIDER_OBJ_t slider_7 = { 0 };
SLIDER_OBJ_t slider_8 = { 0 };
SLIDER_OBJ_t slider_9 = { 0 };
SLIDER_OBJ_t slider_10 = { 0 };
SLIDER_OBJ_t slider_11 = { 0 };
SLIDER_OBJ_t slider_12 = { 0 };
SLIDER_OBJ_t slider_13 = { 0 };
SLIDER_OBJ_t slider_14 = { 0 };
SLIDER_OBJ_t slider_15 = { 0 };
SLIDER_OBJ_t slider_16 = { 0 };

SLIDER_OBJ_t *sliders[_NUM_OF_SLIDERS] = 
{ 
	&slider_1,
	&slider_2,
	&slider_3,
	&slider_4,
	&slider_5,
	&slider_6,
	&slider_7,
	&slider_8,
	&slider_9,
	&slider_10,
	&slider_11,
	&slider_12,
	&slider_13,
	&slider_14,
	&slider_15,
	&slider_16
};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART3_UART_Init(void);
void StartMainTask(void *argument);
void StartExMidiUartRxTask(void *argument);
void StartExMidiUartTxStart(void *argument);
void StartUpdateRotaryEncodersTask(void *argument);
void StartUpdateSlidersTask(void *argument);
void StartUpdateYellowLedTask(void *argument);
void StartUpdateGreenLedTask(void *argument);
void StartI2cSlaveRxTask(void *argument);
void StartI2cSlaveTxTask(void *argument);
void OnBoardLedTimerCallback(void *argument);
void UpdateSlidersTimerCallback(void *argument);
void UpdateRotaryEncodersTimerCallback(void *argument);
void UpdateLedsTimerCallback(void *argument);

/* USER CODE BEGIN PFP */

void SLIDERS_update_state();
void ROTARY_ENCODER_update_state(ROTARY_ENCODER_OBJ_t *encoder,
	GPIO_TypeDef *GPIOx_A,
	uint16_t GPIO_A_Pin,
	GPIO_TypeDef *GPIOx_B,
	uint16_t GPIO_B_Pin,
	GPIO_TypeDef *GPIOx_SW,
	uint16_t GPIO_SW_Pin);

void DEVICE_update_state();
void DEVICE_blink_led(uint16_t led_id, uint16_t led_on_ms, uint16_t led_off_ms);
void DEVICE_control_change(int control_id, uint16_t value);

void HandleI2CtransmitData(uint8_t action);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_I2C2_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
	
	/* Enable I2C Listen mode with interrupts */
	HAL_I2C_EnableListen_IT(&hi2c2);
	
	/* TODO: change macros to send the LEDs off message to the control board
	 
	_CONTROL_BOARD_LED_GREEN_OFF;
	_CONTROL_BOARD_LED_YELLOW_OFF;
	*/

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();
  /* Create the mutex(es) */
  /* creation of i2cTxDataAccessMutex01 */
  i2cTxDataAccessMutex01Handle = osMutexNew(&i2cTxDataAccessMutex01_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* Create the timer(s) */
  /* creation of onBoardLedTimer */
  onBoardLedTimerHandle = osTimerNew(OnBoardLedTimerCallback, osTimerPeriodic, NULL, &onBoardLedTimer_attributes);

  /* creation of updateSlidersTimer */
  updateSlidersTimerHandle = osTimerNew(UpdateSlidersTimerCallback, osTimerPeriodic, NULL, &updateSlidersTimer_attributes);

  /* creation of updateRotaryEncodersTimer */
  updateRotaryEncodersTimerHandle = osTimerNew(UpdateRotaryEncodersTimerCallback, osTimerPeriodic, NULL, &updateRotaryEncodersTimer_attributes);

  /* creation of updateLedsTimer */
  updateLedsTimerHandle = osTimerNew(UpdateLedsTimerCallback, osTimerPeriodic, NULL, &updateLedsTimer_attributes);

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
	
	osTimerStart(onBoardLedTimerHandle, 1000 / configTICK_RATE_HZ * _ON_BOARD_LED_BLINK_PERIOD_MS);
	
	osTimerStart(updateSlidersTimerHandle, 1000 / configTICK_RATE_HZ * _SLIDERS_SCAN_PERIOD_MS);
				 
	osTimerStart(updateRotaryEncodersTimerHandle, 1000 / configTICK_RATE_HZ * _ROTARY_ENCODERS_SCAN_PERIOD_MS);
	
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of extMidiUartTxQueue */
  extMidiUartTxQueueHandle = osMessageQueueNew (32, sizeof(UART_TX_MSGQUEUE_OBJ_t), &extMidiUartTxQueue_attributes);

  /* creation of extMidiUartRxQueue */
  extMidiUartRxQueueHandle = osMessageQueueNew (32, sizeof(UART_RX_MSGQUEUE_OBJ_t), &extMidiUartRxQueue_attributes);

  /* creation of yellowLedInputQueue */
  yellowLedInputQueueHandle = osMessageQueueNew (32, sizeof(LED_BLINK_PARAMS_OBJ_t), &yellowLedInputQueue_attributes);

  /* creation of greenLedInputQueue */
  greenLedInputQueueHandle = osMessageQueueNew (32, sizeof(LED_BLINK_PARAMS_OBJ_t), &greenLedInputQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of mainTask */
  mainTaskHandle = osThreadNew(StartMainTask, NULL, &mainTask_attributes);

  /* creation of exMidiUartRxTask */
  exMidiUartRxTaskHandle = osThreadNew(StartExMidiUartRxTask, NULL, &exMidiUartRxTask_attributes);

  /* creation of exMidiUartTxTask */
  exMidiUartTxTaskHandle = osThreadNew(StartExMidiUartTxStart, NULL, &exMidiUartTxTask_attributes);

  /* creation of updateRotaryEncodersTask */
  updateRotaryEncodersTaskHandle = osThreadNew(StartUpdateRotaryEncodersTask, NULL, &updateRotaryEncodersTask_attributes);

  /* creation of updateSlidersTask */
  updateSlidersTaskHandle = osThreadNew(StartUpdateSlidersTask, NULL, &updateSlidersTask_attributes);

  /* creation of updateYellowLedTask */
  updateYellowLedTaskHandle = osThreadNew(StartUpdateYellowLedTask, NULL, &updateYellowLedTask_attributes);

  /* creation of updateGreenLedTask */
  updateGreenLedTaskHandle = osThreadNew(StartUpdateGreenLedTask, NULL, &updateGreenLedTask_attributes);

  /* creation of i2cSlaveRxTask */
  i2cSlaveRxTaskHandle = osThreadNew(StartI2cSlaveRxTask, NULL, &i2cSlaveRxTask_attributes);

  /* creation of i2cSlaveTxTask */
  i2cSlaveTxTaskHandle = osThreadNew(StartI2cSlaveTxTask, NULL, &i2cSlaveTxTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* creation of updateRotaryEncodersEvent */
  updateRotaryEncodersEventHandle = osEventFlagsNew(&updateRotaryEncodersEvent_attributes);

  /* creation of updatePushbuttonsEvent */
  updatePushbuttonsEventHandle = osEventFlagsNew(&updatePushbuttonsEvent_attributes);

  /* creation of updateSlidersEvent */
  updateSlidersEventHandle = osEventFlagsNew(&updateSlidersEvent_attributes);

  /* creation of i2cRxEvent */
  i2cRxEventHandle = osEventFlagsNew(&i2cRxEvent_attributes);

  /* creation of i2cTxEvent */
  i2cTxEventHandle = osEventFlagsNew(&i2cTxEvent_attributes);

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV8;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 16;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_14;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_6;
  sConfig.Rank = ADC_REGULAR_RANK_3;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = ADC_REGULAR_RANK_4;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = ADC_REGULAR_RANK_5;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_6;
  sConfig.SamplingTime = ADC_SAMPLETIME_7CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_12;
  sConfig.Rank = ADC_REGULAR_RANK_7;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_10;
  sConfig.Rank = ADC_REGULAR_RANK_8;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_11;
  sConfig.Rank = ADC_REGULAR_RANK_9;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_13;
  sConfig.Rank = ADC_REGULAR_RANK_10;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_11;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_REGULAR_RANK_12;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_5;
  sConfig.Rank = ADC_REGULAR_RANK_13;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_7;
  sConfig.Rank = ADC_REGULAR_RANK_14;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_15;
  sConfig.Rank = ADC_REGULAR_RANK_15;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_16;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 198;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 32500;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(ONBOARD_LED_GPIO_Port, ONBOARD_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : CH_RA_5_Pin CH_RA_2_Pin CH_SW_5_Pin CH_SW_2_Pin
                           CH_RB_1_Pin SCROLL_RB_Pin CH_RA_4_Pin SCROLL_RA_Pin
                           CH_SW_4_Pin SCROLL_SW_Pin MASTER_VOL_RB_Pin CH_RA_9_Pin
                           MASTER_VOL_RA_Pin MASTER_VOL_SW_Pin CH_RB_5_Pin CH_RB_2_Pin */
  GPIO_InitStruct.Pin = CH_RA_5_Pin|CH_RA_2_Pin|CH_SW_5_Pin|CH_SW_2_Pin
                          |CH_RB_1_Pin|SCROLL_RB_Pin|CH_RA_4_Pin|SCROLL_RA_Pin
                          |CH_SW_4_Pin|SCROLL_SW_Pin|MASTER_VOL_RB_Pin|CH_RA_9_Pin
                          |MASTER_VOL_RA_Pin|MASTER_VOL_SW_Pin|CH_RB_5_Pin|CH_RB_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : ONBOARD_LED_Pin */
  GPIO_InitStruct.Pin = ONBOARD_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(ONBOARD_LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : CH_SW_1_Pin CH_RA_1_Pin CH_RB_14_Pin CH_SW_3_Pin
                           CH_RA_14_Pin CH_RA_3_Pin CH_RB_12_Pin CH_SW_7_Pin
                           CH_RA_12_Pin */
  GPIO_InitStruct.Pin = CH_SW_1_Pin|CH_RA_1_Pin|CH_RB_14_Pin|CH_SW_3_Pin
                          |CH_RA_14_Pin|CH_RA_3_Pin|CH_RB_12_Pin|CH_SW_7_Pin
                          |CH_RA_12_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : CH_RB_4_Pin CH_RB_16_Pin CH_RA_13_Pin CH_RA_16_Pin
                           CH_SW_16_Pin CH_RB_8_Pin CH_RB_10_Pin CH_SW_9_Pin
                           CH_SW_10_Pin CH_RB_9_Pin */
  GPIO_InitStruct.Pin = CH_RB_4_Pin|CH_RB_16_Pin|CH_RA_13_Pin|CH_RA_16_Pin
                          |CH_SW_16_Pin|CH_RB_8_Pin|CH_RB_10_Pin|CH_SW_9_Pin
                          |CH_SW_10_Pin|CH_RB_9_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : CH_RB_15_Pin CH_RA_10_Pin CH_RA_15_Pin CH_RA_6_Pin
                           CH_SW_15_Pin CH_SW_13_Pin CH_RA_7_Pin CH_SW_12_Pin
                           CH_RB_7_Pin CH_RB_11_Pin CH_SW_8_Pin CH_RA_11_Pin
                           CH_RA_8_Pin CH_SW_11_Pin */
  GPIO_InitStruct.Pin = CH_RB_15_Pin|CH_RA_10_Pin|CH_RA_15_Pin|CH_RA_6_Pin
                          |CH_SW_15_Pin|CH_SW_13_Pin|CH_RA_7_Pin|CH_SW_12_Pin
                          |CH_RB_7_Pin|CH_RB_11_Pin|CH_SW_8_Pin|CH_RA_11_Pin
                          |CH_RA_8_Pin|CH_SW_11_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : CH_SW_14_Pin CH_RB_3_Pin CH_RB_13_Pin CH_SW_6_Pin
                           CH_RB_6_Pin */
  GPIO_InitStruct.Pin = CH_SW_14_Pin|CH_RB_3_Pin|CH_RB_13_Pin|CH_SW_6_Pin
                          |CH_RB_6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : PA12 */
  GPIO_InitStruct.Pin = GPIO_PIN_12;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB6 PB7 */
  GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	// Conversion Complete & DMA Transfer Complete As Well
	// So The AD_RES_BUFFER Is Now Updated
	
	osEventFlagsSet(updateSlidersEventHandle, _EVENT_FLAGS_MSK_UPDATE_SLIDERS);	
}

void SLIDERS_update_state()
{
	/* Linearization */
	for (int i = 0; i < _NUM_OF_SLIDERS; i++)
	{
		// Averaging Filter
		sliders[i]->adc_avr_value = 
			(int)((float)adc_channels_buffer[i] * _SLIDERS_AVR_FACTOR +
			(float)sliders[i]->adc_avr_value * (1 - _SLIDERS_AVR_FACTOR));
	}
}

void ROTARY_ENCODER_update_state(ROTARY_ENCODER_OBJ_t *encoder,
	GPIO_TypeDef *GPIOx_A,
	uint16_t GPIO_A_Pin,
	GPIO_TypeDef *GPIOx_B,
	uint16_t GPIO_B_Pin,
	GPIO_TypeDef *GPIOx_SW,
	uint16_t GPIO_SW_Pin)
{
	encoder->current_input_a_val = HAL_GPIO_ReadPin(GPIOx_A, GPIO_A_Pin);
	encoder->current_input_b_val = HAL_GPIO_ReadPin(GPIOx_B, GPIO_B_Pin);
	
	encoder->transient_state = 
		encoder->current_input_a_val + encoder->current_input_b_val * 2;
	
	if (encoder->transient_state != encoder->prev_transient_state)
	{
		uint8_t combined_state = encoder->prev_transient_state * 4 + encoder->transient_state;
		
		int8_t direction = transitionTable[combined_state];
		if (direction == 1)
		{
			/* Clockwise */
			encoder->count++;
		}
		else if (direction == -1)
		{
			/* Counter-Clockwise */
			encoder->count--;
		}
		
	}
	
	encoder->prev_transient_state = encoder->transient_state;
	
	encoder->encoder_pushbutton.current_input_val = HAL_GPIO_ReadPin(GPIOx_SW, GPIO_SW_Pin);
	/* Debouncing filter */
	if (encoder->encoder_pushbutton.current_input_val == encoder->encoder_pushbutton.prev_input_val)
	{
		encoder->encoder_pushbutton.state = encoder->encoder_pushbutton.current_input_val;
	}
	
	encoder->encoder_pushbutton.prev_input_val = encoder->encoder_pushbutton.current_input_val;	
}

void DEVICE_blink_led(uint16_t led_id, uint16_t led_on_ms, uint16_t led_off_ms)
{
	LED_BLINK_PARAMS_OBJ_t times;
	
	times.led_on_ms = led_on_ms;
	times.led_off_ms = led_off_ms;
	
	if (led_id == _I2C_CONTROL_YELLOW_LED)
	{
		osMessageQueuePut(yellowLedInputQueueHandle, &times, 0, 5);
	}
	else if (led_id == _I2C_CONTROL_GREEN_LED)
	{
		osMessageQueuePut(greenLedInputQueueHandle, &times, 0, 5);
	}
}

void DEVICE_update_state()
{
	uint16_t sw_data = 0;
	
	/* Scan Sliders Values */
	for (int ch = 0; ch < _NUM_OF_SLIDERS; ch++)
	{
		if (abs((int)sliders[ch]->adc_avr_value - (int)sliders[ch]->prev_adc_avr_value) > _SLIDER_MIN_CHANGE)
		{
			/* Slider value changed */
			DEVICE_control_change(_I2C_CONTROL_SLIDER_1 + ch,
				(int)sliders[ch]->adc_avr_value);
			
			sliders[ch]->prev_adc_avr_value = sliders[ch]->adc_avr_value;
		}
	}
	
	/* Scan Encoders */
	for (int enc = 0; enc < _NUM_OF_ENCODERS; enc++)
	{
		if (encoders[enc]->count != encoders[enc]->prev_count)			
		{
			/* Encoder value changed */
			DEVICE_control_change(_I2C_CONTROL_ENCODER_1 + enc,
				encoders[enc]->count);
			
			encoders[enc]->prev_count = encoders[enc]->count;
		}
		
		if (encoders[enc]->encoder_pushbutton.state != encoders[enc]->encoder_pushbutton.prev_state)
		{
			if (encoders[enc]->encoder_pushbutton.state == 0)
			{
				sw_data = 0x1000;
			}
			else
			{
				sw_data = 0x2000;
			}
			
			DEVICE_control_change(_I2C_CONTROL_ENCODER_1 + enc, sw_data); 
			
			encoders[enc]->encoder_pushbutton.prev_state = encoders[enc]->encoder_pushbutton.state;
		}
		
	}	
	
	/* Scan Function Pushbuttons - Done by the control board CPU 
	 * TODO: Get status here or on main RASPI? */
	
	/*
	for (int fpb = 0; fpb < _NUM_OF_FUNCTION_PUSHBUTTONS; fpb++)
	{
		if (function_pushbuttons[fpb]->state != function_pushbuttons[fpb]->prev_state)
		{
			// Function Pushbutton state changed
			DEVICE_control_change(_CONTROL_FUNCTION_PUSHBUTTON_1 + fpb,
				function_pushbuttons[fpb]->state);
			
			function_pushbuttons[fpb]->prev_state = function_pushbuttons[fpb]->state;
		}
	}
	*/
}

void DEVICE_control_change(int control_id, uint16_t value)
{	
	uint8_t *sysex_command_ptr;
	UART_TX_MSGQUEUE_OBJ_t control_mssg;
	
	osMutexAcquire(i2cTxDataAccessMutex01Handle, 1000);
	
	// Create MIDI Sysex Control Change Message 
	sysex_command_ptr = MIDI_COMMAND_build_sysex_control_mssg(control_id, value);
	
	for (int i = 0; i < sizeof(midi_sysex_control_mssg); i++)
	{
		midi_control_messages_buffer[midi_control_messages_data_size + i] = *(sysex_command_ptr + i);
	}
	
	midi_control_messages_data_size += sizeof(midi_sysex_control_mssg);
	//if (midi_control_messages_data_size >= _I2C_MESSAGES_BUFFERS_LENGTH)
	//{
		// Buffer overflow, reset size
	//	midi_control_messages_data_size = 0;
	//}
	
	//control_mssg.data_size = 8;
	//control_mssg.uartid = _CONTROL_UART;
	
	osMutexRelease(i2cTxDataAccessMutex01Handle);
	
	// Blink the led
	// Not fully implemented yet.
	//DEVICE_blink_led(_I2C_CONTROL_GREEN_LED, 500, 50); // TODO:
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	UART_RX_MSGQUEUE_OBJ_t mssg;
	osStatus res;
	
	if (huart == &huart3)
	{
		/* Handle MIDI interface input stream */
		mssg.uartid = _MIDI_UART;
		mssg.Buf[0] = midi_uart_rx_bytes[0];
		mssg.data_size = 1;
		res = osMessageQueuePut(extMidiUartRxQueueHandle, &mssg, 0, 0); // Interupt: TO = 0
		
		HAL_UART_Receive_IT(&huart3, &midi_uart_rx_bytes[0], 1);
	}
}

/* I2C Listen Complete Callback (when master sends stop condition) */
void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)
{
	HAL_I2C_EnableListen_IT(hi2c); // Re-enable listen mode
}

/* I2C Address Match Callback (when master addresses the slave) */
void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection, uint16_t AddrMatchCode)
{
	if (TransferDirection == I2C_DIRECTION_TRANSMIT) // Master wants to transmit to slave
	{
		HAL_I2C_Slave_Sequential_Receive_IT(hi2c, i2c_slave_rx_buffer, 
			1, I2C_NEXT_FRAME);
		
		//osEventFlagsSet(i2cRxEventHandle, _EVENT_FLAGS_MSK_I2C_RX);
	}
	else // Master wants to receive from slave
	{
		osEventFlagsSet(i2cTxEventHandle, _EVENT_FLAGS_MSK_I2C_TX);
	}
}

/* I2C Slave Receive Complete Callback */
void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	osEventFlagsSet(i2cRxEventHandle, _EVENT_FLAGS_MSK_I2C_RX);
}

/* I2C Slave Transmit Complete Callback */
void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	// Data transmission complete
	i2c_slave_tx_data_size = 0;
	
	//osMutexAcquire(i2cTxDataAccessMutex01Handle, 1000);
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
	HAL_I2C_DeInit(hi2c);
	HAL_I2C_Init(hi2c);
	HAL_I2C_EnableListen_IT(hi2c); // Recover
}

void HandleI2CtransmitData(uint8_t action_id)
{
	//osMutexAcquire(i2cTxDataAccessMutex01Handle, 1000);
	
	switch (action_id)
	{		
		case _HANDLE_I2C_TX_DATA_ACTION_ID_DEVICE_INFO:
		
			break;
		
		case _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_CONTROL_DATA:
			// Prepare the i2c_slave_tx_buffer with the latest control data to be sent
			for (int i = 0; i < midi_control_messages_data_size; i++)
			{
				i2c_slave_tx_buffer[i] = midi_control_messages_buffer[i];
			}
		
			break;
		
		case _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_CONTROL_DATA_LEN:
			// Prepare the i2c_slave_tx_buffer with the latest control data length to be sent
			i2c_slave_tx_buffer[0] = midi_control_messages_data_size & 0xff;	
			break;
		
		case _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_EXT_MIDI_RX_DATA_LEN:
			// Prepare the i2c_slave_tx_buffer with the latest ext MIDI rx data length to be sent
			i2c_slave_tx_buffer[0] = ext_rx_midi_control_messages_data_size;
			break;
		
		case _HANDLE_I2C_TX_DATA_ACTION_ID_SEND_EXT_MIDI_RX_DATA:
			// Prepare the i2c_slave_tx_buffer with ext rx midi data
			__disable_irq();
	
			uint16_t bytes_to_send = (ext_rx_midi_buffer_count < _I2C_SLAVE_TX_MSSG_MAX_LENGTH) 
				? ext_rx_midi_buffer_count 
				: _I2C_SLAVE_TX_MSSG_MAX_LENGTH;
	
			for (int i = 0; i < bytes_to_send; i++)
			{
				i2c_slave_tx_buffer[i] = ext_rx_midi_control_messages_buffer[ext_rx_midi_buffer_read_idx];
				ext_rx_midi_buffer_read_idx = (ext_rx_midi_buffer_read_idx + 1) % _I2C_MESSAGES_BUFFERS_LENGTH;
			}
	
			ext_rx_midi_buffer_count -= bytes_to_send;
			i2c_slave_tx_data_size = bytes_to_send;
	
			__enable_irq();
			break;
		
		default:
			// Unknown action ID
			break;		
	}
	
	//osMutexRelease(i2cTxDataAccessMutex01Handle);
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartMainTask */
/**
* @brief Function implementing the mainTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartMainTask */
void StartMainTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Initialize */
	
	/* Scan Sliders Values */
	HAL_ADCEx_Calibration_Start(&hadc1);
	osDelay(500);
	HAL_ADC_Start_DMA(&hadc1, adc_channels_buffer, _NUM_OF_SLIDERS);
	osDelay(500);
	
	/* Infinite loop */
  for(;;)
  {
	  DEVICE_update_state();
	  osDelay(_MAIN_TASK_PERIOD_MS);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_StartExMidiUartRxTask */
/**
* @brief Function implementing the exMidiUartRxTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartExMidiUartRxTask */
void StartExMidiUartRxTask(void *argument)
{
	/* USER CODE BEGIN StartExMidiUartRxTask */
	
	UART_RX_MSGQUEUE_OBJ_t rx_mssg;
	osStatus_t queue_status;
	
	// Initialize MIDI parser (call once with dummy byte to reset state)
	MIDI_PARSER_add_byte(0);
	
	HAL_UART_Receive_IT(&huart3, &midi_uart_rx_bytes[0], 1);
	
	/* Infinite loop */
	for (;;)
	{
		queue_status = osMessageQueueGet(extMidiUartRxQueueHandle, &rx_mssg, NULL, osWaitForever);
	  
		if (queue_status == osOK && rx_mssg.uartid == _MIDI_UART)
		{
			uint8_t received_byte = rx_mssg.Buf[0];
		  
			// Feed byte to MIDI parser
			int parser_state = MIDI_PARSER_add_byte(received_byte);
		  
			// Check if a complete MIDI message is ready
			if (parser_state == _MIDI_PARSER_STATE_NEW_COMMAND_AVAILABLE)
			{
				// Get the complete message
				uint8_t *complete_msg = MIDI_PARSER_get_last_command();
				uint8_t msg_length = complete_msg[0]; // First byte is length
			  
				// Store complete message in queue
				__disable_irq();
			  
				if (complete_midi_messages.count < MAX_MIDI_MESSAGES)
				{
					// Copy complete message (including length byte)
					for (uint8_t i = 0; i <= msg_length; i++)
					{
						complete_midi_messages.messages[complete_midi_messages.write_idx][i] = complete_msg[i];
					}
				  
					complete_midi_messages.write_idx = (complete_midi_messages.write_idx + 1) % MAX_MIDI_MESSAGES;
					complete_midi_messages.count++;
				}
				else
				{
					// Queue full - oldest message will be lost
					// Optional: increment overflow counter
				}
			  
				__enable_irq();
			  
				// Reset parser for next message (dummy call)
				MIDI_PARSER_add_byte(0);
			}
		}
	}
	/* USER CODE END StartExMidiUartRxTask */
}

/* USER CODE BEGIN Header_StartExMidiUartTxStart */
/**
* @brief Function implementing the exMidiUartTxTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartExMidiUartTxStart */
void StartExMidiUartTxStart(void *argument)
{
  /* USER CODE BEGIN StartExMidiUartTxStart */
	
	UART_TX_MSGQUEUE_OBJ_t mssg;
	osStatus_t status;

	//mssg.Idx = 0;
	//sprintf(&mssg.Buf, "STM MIDI UART TX TEST MSSG");
	
  /* Infinite loop */
  for(;;)
  {
	  //HAL_UART_Transmit(&huart1, &mssg.Buf[0], sizeof(mssg.Buf), HAL_MAX_DELAY);
		  //mssg.Idx++;
	  
	  osDelay(1000); // TODO: 1!!!
  }
  /* USER CODE END StartExMidiUartTxStart */
}

/* USER CODE BEGIN Header_StartUpdateRotaryEncodersTask */
/**
* @brief Function implementing the updateRotaryEncodersTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUpdateRotaryEncodersTask */
void StartUpdateRotaryEncodersTask(void *argument)
{
  /* USER CODE BEGIN StartUpdateRotaryEncodersTask */
	
	uint32_t flags;
	
  /* Infinite loop */
  for(;;)
  {
	  flags = osEventFlagsWait(updateRotaryEncodersEventHandle, 
		  _EVENT_FLAGS_MSK_UPDATE_ENCODERS, 
		  osFlagsWaitAny,
		  osWaitForever);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_1,
		  CH_RA_1_GPIO_Port, 
		  CH_RA_1_Pin, 
		  CH_RB_1_GPIO_Port, 
		  CH_RB_1_Pin,
		  CH_SW_1_GPIO_Port, 
		  CH_SW_1_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_2,
		  CH_RA_2_GPIO_Port, 
		  CH_RA_2_Pin, 
		  CH_RB_2_GPIO_Port, 
		  CH_RB_2_Pin,
		  CH_SW_2_GPIO_Port, 
		  CH_SW_2_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_3,
		  CH_RA_3_GPIO_Port, 
		  CH_RA_3_Pin, 
		  CH_RB_3_GPIO_Port, 
		  CH_RB_3_Pin,
		  CH_SW_3_GPIO_Port, 
		  CH_SW_3_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_4,
		  CH_RA_4_GPIO_Port, 
		  CH_RA_4_Pin, 
		  CH_RB_4_GPIO_Port, 
		  CH_RB_4_Pin,
		  CH_SW_4_GPIO_Port, 
		  CH_SW_4_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_5,
		  CH_RA_5_GPIO_Port, 
		  CH_RA_5_Pin, 
		  CH_RB_5_GPIO_Port, 
		  CH_RB_5_Pin,
		  CH_SW_5_GPIO_Port, 
		  CH_SW_5_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_6,
		  CH_RA_6_GPIO_Port, 
		  CH_RA_6_Pin, 
		  CH_RB_6_GPIO_Port, 
		  CH_RB_6_Pin,
		  CH_SW_6_GPIO_Port, 
		  CH_SW_6_Pin);	
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_7,
		  CH_RA_7_GPIO_Port, 
		  CH_RA_7_Pin, 
		  CH_RB_7_GPIO_Port, 
		  CH_RB_7_Pin,
		  CH_SW_7_GPIO_Port, 
		  CH_SW_7_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_8,
		  CH_RA_8_GPIO_Port, 
		  CH_RA_8_Pin, 
		  CH_RB_8_GPIO_Port, 
		  CH_RB_8_Pin,
		  CH_SW_8_GPIO_Port, 
		  CH_SW_8_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_9,
		  CH_RA_9_GPIO_Port, 
		  CH_RA_9_Pin, 
		  CH_RB_9_GPIO_Port, 
		  CH_RB_9_Pin,
		  CH_SW_9_GPIO_Port, 
		  CH_SW_9_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_10,
		  CH_RA_10_GPIO_Port, 
		  CH_RA_10_Pin, 
		  CH_RB_10_GPIO_Port, 
		  CH_RB_10_Pin,
		  CH_SW_10_GPIO_Port, 
		  CH_SW_10_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_11,
		  CH_RA_11_GPIO_Port, 
		  CH_RA_11_Pin, 
		  CH_RB_11_GPIO_Port, 
		  CH_RB_11_Pin,
		  CH_SW_11_GPIO_Port, 
		  CH_SW_11_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_12,
		  CH_RA_12_GPIO_Port, 
		  CH_RA_12_Pin, 
		  CH_RB_12_GPIO_Port, 
		  CH_RB_12_Pin,
		  CH_SW_12_GPIO_Port, 
		  CH_SW_12_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_13,
		  CH_RA_13_GPIO_Port, 
		  CH_RA_13_Pin, 
		  CH_RB_13_GPIO_Port, 
		  CH_RB_13_Pin,
		  CH_SW_13_GPIO_Port, 
		  CH_SW_13_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_14,
		  CH_RA_14_GPIO_Port, 
		  CH_RA_14_Pin, 
		  CH_RB_14_GPIO_Port, 
		  CH_RB_14_Pin,
		  CH_SW_14_GPIO_Port, 
		  CH_SW_14_Pin);	
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_15,
		  CH_RA_15_GPIO_Port, 
		  CH_RA_15_Pin, 
		  CH_RB_15_GPIO_Port, 
		  CH_RB_15_Pin,
		  CH_SW_15_GPIO_Port, 
		  CH_SW_15_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_16,
		  CH_RA_16_GPIO_Port, 
		  CH_RA_16_Pin, 
		  CH_RB_16_GPIO_Port, 
		  CH_RB_16_Pin,
		  CH_SW_16_GPIO_Port, 
		  CH_SW_16_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_scroll,
		  SCROLL_RA_GPIO_Port, 
		  SCROLL_RA_Pin, 
		  SCROLL_RB_GPIO_Port, 
		  SCROLL_RB_Pin, 
		  SCROLL_SW_GPIO_Port, 
		  SCROLL_SW_Pin);
	  
	  ROTARY_ENCODER_update_state(&rotary_encoder_master_volume,
		  MASTER_VOL_RA_GPIO_Port, 
		  MASTER_VOL_RA_Pin, 
		  MASTER_VOL_RB_GPIO_Port, 
		  MASTER_VOL_RB_Pin, 
		  MASTER_VOL_SW_GPIO_Port, 
		  MASTER_VOL_SW_Pin);
  }
  /* USER CODE END StartUpdateRotaryEncodersTask */
}

/* USER CODE BEGIN Header_StartUpdateSlidersTask */
/**
* @brief Function implementing the updateSlidersTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUpdateSlidersTask */
void StartUpdateSlidersTask(void *argument)
{
  /* USER CODE BEGIN StartUpdateSlidersTask */
	
	uint32_t flags;
	
  /* Infinite loop */
  for(;;)
  {
	  flags = osEventFlagsWait(updateSlidersEventHandle, 
		  _EVENT_FLAGS_MSK_UPDATE_SLIDERS, 
		  osFlagsWaitAny,
		  osWaitForever);
	  
	  SLIDERS_update_state();
  }
  /* USER CODE END StartUpdateSlidersTask */
}

/* USER CODE BEGIN Header_StartUpdateYellowLedTask */
/**
* @brief Function implementing the updateYellowLedTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUpdateYellowLedTask */
void StartUpdateYellowLedTask(void *argument)
{
  /* USER CODE BEGIN StartUpdateYellowLedTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(100);
  }
  /* USER CODE END StartUpdateYellowLedTask */
}

/* USER CODE BEGIN Header_StartUpdateGreenLedTask */
/**
* @brief Function implementing the updateGreenLedTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUpdateGreenLedTask */
void StartUpdateGreenLedTask(void *argument)
{
  /* USER CODE BEGIN StartUpdateGreenLedTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(100);
  }
  /* USER CODE END StartUpdateGreenLedTask */
}

/* USER CODE BEGIN Header_StartI2cSlaveRxTask */
/**
* @brief Function implementing the i2cSlaveRxTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartI2cSlaveRxTask */
void StartI2cSlaveRxTask(void *argument)
{
  /* USER CODE BEGIN StartI2cSlaveRxTask */
  /* Infinite loop */
	for(;;)
	{
		uint32_t flags;
		
		flags = osEventFlagsWait(i2cRxEventHandle, 
			_EVENT_FLAGS_MSK_I2C_RX, 
			osFlagsWaitAny,
			osWaitForever);
		
		if (i2c_read_state == _I2C_READ_REG)
		{
			// get register number
			if (i2c_slave_rx_buffer[0] == _I2C_REG_CONTROL_DATA_LEN)
			{
				i2c_register_address = _I2C_REG_CONTROL_DATA_LEN;
			}
			else if (i2c_slave_rx_buffer[0] == _I2C_REG_CONTROL_DATA)
			{
				i2c_register_address = _I2C_REG_CONTROL_DATA;
			}
			else if (i2c_slave_rx_buffer[0] == _I2C_REG_DEVICE_INFO)
			{			
				i2c_register_address = _I2C_REG_DEVICE_INFO;
			}
			else if (i2c_slave_rx_buffer[0] == _I2C_REG_EX_MIDI_RX_DATA)
			{
				i2c_register_address = _I2C_REG_EX_MIDI_RX_DATA;
			}
			else if (i2c_slave_rx_buffer[0] == _I2C_REG_EX_MIDI_RX_DATA_LEN)
			{
				i2c_register_address = _I2C_REG_EX_MIDI_RX_DATA_LEN;
			}
			else
			{
				i2c_register_address = _I2C_REG_NONE;
			}
		}
		
	}
  /* USER CODE END StartI2cSlaveRxTask */
}

/* USER CODE BEGIN Header_StartI2cSlaveTxTask */
/**
* @brief Function implementing the i2cSlaveTxTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartI2cSlaveTxTask */
// Find StartI2cSlaveTxTask (around line 1967):

void StartI2cSlaveTxTask(void *argument)
{
	/* USER CODE BEGIN StartI2cSlaveTxTask */
	
	  // ← DEFINE STATIC VARIABLES HERE (at top of function)
	static uint8_t no_data_mssg[4] = { 0xff, 0xff, 0xff, 0xff };
	static uint8_t len_byte = 0; // ← HERE IT IS! Must be static for async I2C
	
  /* Infinite loop */
	for (;;)
	{
		uint32_t flags;
	  
		flags = osEventFlagsWait(i2cTxEventHandle, 
			_EVENT_FLAGS_MSK_I2C_TX, 
			osFlagsWaitAny,
			osWaitForever);
	  
		// Atomically read and clear register address
		__disable_irq();
		uint8_t current_reg = i2c_register_address;
		i2c_register_address = _I2C_REG_NONE;
		__enable_irq();
	  
		switch (current_reg)
		{
		case _I2C_REG_EX_MIDI_RX_DATA_LEN:
			{
				// ← USE len_byte HERE
				__disable_irq();
			  
				if (complete_midi_messages.count > 0)
				{
					// Get next message and return its length
					uint8_t *next_msg = complete_midi_messages.messages[complete_midi_messages.read_idx];
					len_byte = next_msg[0]; // Length is at index 0
				}
				else
				{
					len_byte = 0; // No messages available
				}
			  
				__enable_irq();
			  
				HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2,
					&len_byte,  // ← Pointer to static variable
					1,
					I2C_NEXT_FRAME);
				break;
			}
		  
		case _I2C_REG_EX_MIDI_RX_DATA:
			{
				__disable_irq();
				uint8_t has_messages = (complete_midi_messages.count > 0);
				__enable_irq();
			  
				if (has_messages)
				{
					osMutexAcquire(i2cTxDataAccessMutex01Handle, 1000);
				  
					__disable_irq();
				  
					// Get next complete MIDI message
					uint8_t *msg = complete_midi_messages.messages[complete_midi_messages.read_idx];
					uint8_t msg_length = msg[0]; // First byte is length
				  
					// Copy message data (skip length byte at index 0)
					for (uint8_t i = 0; i < msg_length; i++)
					{
						i2c_slave_tx_buffer[i] = msg[i + 1]; // Skip length byte
					}
				  
					// Remove message from queue
					complete_midi_messages.read_idx = (complete_midi_messages.read_idx + 1) % MAX_MIDI_MESSAGES;
					complete_midi_messages.count--;
				  
					__enable_irq();
				  
					// Send complete message
					HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2,
						i2c_slave_tx_buffer, 
						msg_length,
						I2C_NEXT_FRAME);
					
					// Not fully implemented yet.
					//DEVICE_blink_led(_I2C_CONTROL_GREEN_LED, 500, 50);
				  
					osMutexRelease(i2cTxDataAccessMutex01Handle);
				}
				else
				{
					// No complete messages available
					HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2,
						no_data_mssg, 
						4,
						I2C_NEXT_FRAME);
				}
				break;
			}
		  
		case _I2C_REG_CONTROL_DATA_LEN:
			{
				len_byte = midi_control_messages_data_size;
				HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2, &len_byte, 1, I2C_NEXT_FRAME);
				break;
			}
		  
		case _I2C_REG_CONTROL_DATA:
			{
				if (midi_control_messages_data_size > 0)
				{
					osMutexAcquire(i2cTxDataAccessMutex01Handle, 100);
				  
					uint16_t size = midi_control_messages_data_size;
					for (uint16_t i = 0; i < size; i++)
					{
						i2c_slave_tx_buffer[i] = midi_control_messages_buffer[i];
					}
				  
					midi_control_messages_data_size = 0;
				  
					osMutexRelease(i2cTxDataAccessMutex01Handle);
				  
					HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2, i2c_slave_tx_buffer, size, I2C_NEXT_FRAME);
				}
				else
				{
					HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2, no_data_mssg, 4, I2C_NEXT_FRAME);
				}
				break;
			}
		  
		case _I2C_REG_DEVICE_INFO:
		case _I2C_REG_NONE:
		default:
			{
				HAL_I2C_Slave_Sequential_Transmit_IT(&hi2c2, no_data_mssg, 4, I2C_NEXT_FRAME);
				break;
			}
		}
	}
	/* USER CODE END StartI2cSlaveTxTask */
}

/* OnBoardLedTimerCallback function */
void OnBoardLedTimerCallback(void *argument)
{
  /* USER CODE BEGIN OnBoardLedTimerCallback */
	
	static int led_state = 0;
	
	// Blink the LED
	if (led_state == 0) 
	{
		_ON_BOARD_LED_SWITCH_OFF;
		led_state = 1;
	}
	else
	{
		_ON_BOARD_LED_SWITCH_ON;
		led_state = 0;
	}

  /* USER CODE END OnBoardLedTimerCallback */
}

/* UpdateSlidersTimerCallback function */
void UpdateSlidersTimerCallback(void *argument)
{
  /* USER CODE BEGIN UpdateSlidersTimerCallback */
	
	HAL_ADC_Start_DMA(&hadc1, adc_channels_buffer, _NUM_OF_SLIDERS);

  /* USER CODE END UpdateSlidersTimerCallback */
}

/* UpdateRotaryEncodersTimerCallback function */
void UpdateRotaryEncodersTimerCallback(void *argument)
{
  /* USER CODE BEGIN UpdateRotaryEncodersTimerCallback */
	
	osEventFlagsSet(updateRotaryEncodersEventHandle, _EVENT_FLAGS_MSK_UPDATE_ENCODERS);

  /* USER CODE END UpdateRotaryEncodersTimerCallback */
}

/* UpdateLedsTimerCallback function */
void UpdateLedsTimerCallback(void *argument)
{
  /* USER CODE BEGIN UpdateLedsTimerCallback */

  /* USER CODE END UpdateLedsTimerCallback */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
