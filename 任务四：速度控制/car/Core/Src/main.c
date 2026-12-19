/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   智能小车主程序：蓝牙指令 -> 动作分发 -> OLED 状态显示
  *
  *  用的是 STM32F103C8T6 扩展板，外设分配见 SmartCar 移植说明：
  *    TIM3_CH1/CH2 -> PA6/PA7  TB6612 双路 PWM（5kHz）
  *    TIM2_CH1     -> PA0      SG90 舵机（50Hz）
  *    TIM4         -> 1MHz    超声波回波计时
  *    USART1       -> PA9/PA10 JDY-31 蓝牙（9600 8N1，接收中断）
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "delay.h"
#include "led.h"
#include "motor.h"
#include "servo.h"
#include "hcsr04.h"
#include "trace.h"
#include "bt_usart.h"
#include "oled.h"
#include "car_control.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
//蓝牙指令码，和手机 APP 上按的键一一对应 
#define CMD_STOP        0x00
#define CMD_FORWARD     0x01
#define CMD_BACKWARD    0x02
#define CMD_TURN_LEFT   0x03
#define CMD_TURN_RIGHT  0x04
#define CMD_AVOID       0x05
#define CMD_TRACE_L     0x06
#define CMD_TRACE_R     0x07
#define CMD_FORWARD_FAST 0x08
#define CMD_TIME_START  0x09
#define CMD_TIME_STOP   0x10
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint16_t HCSR04_Distance = 0;    //最近一次测到的正前方距离，单位 cm 
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void Show_Status(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief  把四行状态刷到 OLED：计时 / 指令 / 距离 / 四路循迹
 */
static void Show_Status(void)
{
    uint32_t ms = CarTime_GetMs();
    uint32_t sec = ms / 1000U;
    uint8_t  tenth = (uint8_t)((ms / 100U) % 10U);

    if (sec > 99U)
    {
        sec = 99U;
    }

    OLED_ShowNum(40, 0, sec, 2, 16, 1);
    OLED_ShowChar(56, 0, '.', 16, 1);
    OLED_ShowNum(64, 0, tenth, 1, 16, 1);

    OLED_ShowNum(40, 16, RxData, 2, 16, 1);
    OLED_ShowNum(40, 32, HCSR04_Distance, 3, 16, 1);

   
    OLED_ShowNum(40, 48, X2 ? 1 : 0, 1, 16, 1);
    OLED_ShowNum(56, 48, X1 ? 1 : 0, 1, 16, 1);
    OLED_ShowNum(72, 48, X3 ? 1 : 0, 1, 16, 1);
    OLED_ShowNum(88, 48, X4 ? 1 : 0, 1, 16, 1);

    OLED_Refresh();
}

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
  
  HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_2);
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  Delay_Init();               // DWT 微秒延时，必须在 72MHz 时钟起来之后 
  LED_Init();
  MOTOR_Init();               //方向脚归位，两路 PWM 启动 
  Servo_Init();               // 舵机 PWM 启动，默认 90° 
  HCSR04_Init();              // 超声波计时底座启动 
  Trace_Init();
  BT_Init();                  //打开串口接收中断

  OLED_Init();
  OLED_ColorTurn(0);          //0 正常显示，1 反色 
  OLED_DisplayTurn(1);        // 0 正常，1 旋转 180°（按小车装配方向选的）
  OLED_Clear();

  // 静态标签只写一次，后面的数字在 Show_Status 里刷新 
  OLED_ShowString(0, 0, "time:", 16, 1);
  OLED_ShowString(0, 16, "U1RX:", 16, 1);
  OLED_ShowString(0, 32, "SR04:", 16, 1);
  OLED_ShowString(64, 32, "cm", 16, 1);
  OLED_ShowString(0, 48, "Tra:", 16, 1);

  CarTime_Reset();
  Show_Status();

  LED_Flash(2);               /* 两下表示初始化完成 */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    switch (RxData)
    {
      case CMD_STOP:
        Car_Stop();
        HCSR04_Distance = HCSR04_GetValue();       //停车时顺便测一次距离 
        break;

      case CMD_FORWARD:
        Set_Car_Speed(3200, 3000);
        break;

      case CMD_BACKWARD:
        Set_Car_Speed(-3200, -3000);
        break;

      case CMD_TURN_LEFT:
        Set_Car_Speed(-3000, 3000);
        break;

      case CMD_TURN_RIGHT:
        Set_Car_Speed(3000, -3000);
        break;

      case CMD_AVOID:
        Avoidance_WXY();                            //超声波避障 
        break;

      case CMD_TRACE_L:
        Trace_task_WXY_leftfirst();                 //循迹，先向左找线
        break;

      case CMD_TRACE_R:
        Trace_task_WXY_rightfirst();                // 循迹，先向右找线 
        break;

      case CMD_FORWARD_FAST:
        Set_Car_Speed(6400, 6000);
        break;

      case CMD_TIME_START:
        Car_Stop();
        
        if (!CarTime_IsRunning())
        {
            CarTime_Reset();
            CarTime_Start();
        }
        break;

      case CMD_TIME_STOP:
        
        CarTime_Stop();
        Set_Car_Speed(3200, 3000);
        break;

      default:
        break;
    }

    Show_Status();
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
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  
  __disable_irq();
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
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
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
