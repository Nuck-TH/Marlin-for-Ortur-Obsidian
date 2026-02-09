
#ifdef USE_FREERTOS

/*
 * Example to demonstrate thread definition, semaphores, and thread sleep.
 */
#include <Arduino.h>
#include "STM32FreeRTOS.h"
#include <lvgl.h>
#include <marlinui.h>
#include <mcuvotage.h>
#include <extuiextend.h>
#include "TickDelay.h"
#include "src/MarlinCore.h"

#include <cm_backtrace.h>

#if HAS_FILAMENT_SENSOR
  #include <src/feature/runout.h>
#endif

//#define NO_MARLIN //屏蔽Marlin测试
//#define NO_MARLINUI //屏蔽界面测试

TaskHandle_t marlin_task_handler;
TaskHandle_t marlinui_task_handler;
bool marlinui_task_first = true;

SemaphoreHandle_t  spi_mutex = NULL;
SemaphoreHandle_t  gcode_mutex = NULL;

bool marlin_killed = false; //marlin 是否被杀死

uint8_t marlin_nest_ISR = 0; //检查marlin是否处于中断

// kill FromISR
bool kill_FromISR = false;
PGM_P kill_lcd_error = nullptr;
PGM_P kill_lcd_component = nullptr;
bool  kill_steppers_off = false;

// 读取输出引脚状态
extern "C" {
int32_t isDigitalSet(uint32_t dwPin)
{
	PinName pn = digitalPinToPinName(dwPin);
	return LL_GPIO_IsOutputPinSet(get_GPIO_Port(STM_PORT(pn)), STM_LL_GPIO_PIN(pn));
}
}

#ifndef DEBUG
extern "C" {
void _watchdog_refresh()
{
#ifdef USE_WATCHDOG
#if CONFIGURATION_H_VERSION > 020000
	extern void HAL_watchdog_refresh();
	HAL_watchdog_refresh();
#else
	extern void watchdog_reset();
	watchdog_reset();
#endif
#endif
}
}
#endif

extern void marlin_setup();
extern void marlin_loop();

extern void marlinUiInit(void);
extern void marlinUiRun();

void do_mcu_reset();

void Do_Marlin_Kill_FromISR();

#ifdef EXTENSIBLE_UI
namespace ExtUI{

// marlin 的事件标识
bool doStartup = false;
bool doIdle = false;
bool doMediaInserted = false;
bool doMediaError = false;
bool doMediaRemoved = false;
bool doPlayTone = false;
bool doPrinterKilled = false;
bool doPrintTimerStarted = false;
bool doPrintTimerPaused = false;
bool doPrintTimerStopped = false;
bool doFilamentRunout = false;
bool doUserConfirmRequired = false;
bool doStatusChanged = false;
bool doFactoryReset = false;
bool doStoreSettings = false;
bool doLoadSettings = false;
bool doConfigurationStoreWritten = false;
bool doConfigurationStoreRead = false;
bool doPidTuning = false;
bool doMeshUpdate = false;
bool doPowerLossResume = false;

PlayToneParam playToneParam;
ErrorParam errorParam;
FilamentRunoutParam filamentRunoutParam;
MesgParam UserConfirmRequiredParam;
MesgParam StatusChangedParam;
MesgParam PowerLossResumeParam;

    //实现Marlin事件函数
    void onStartup            ()
    {
    	doStartup = true;
#ifndef NO_MARLINUI
    	if(marlinui_task_first)
    		vTaskResume(marlinui_task_handler);
#endif
    }

    void onIdle               ()
    {
        doIdle = true;
        //处理中断中的自杀请求
        Do_Marlin_Kill_FromISR();

#if ORTUR_BOARD == 62 && defined(LCD_RST_PIN)
        do_mcu_reset();
#endif
    }

    void onMediaInserted      ()
    {
        doMediaInserted = true;
    }

    void onMediaError         ()
    {
        doMediaError = true;
    }

    void onMediaRemoved       ()
    {
        doMediaRemoved = true;
    }

    void onPlayTone           (const uint16_t frequency, const uint16_t duration)
    {
    	playToneParam.frequency = frequency;
        playToneParam.duration = duration;
        doPlayTone = true;
    }

#if CONFIGURATION_H_VERSION > 020000
    void onPrinterKilled      (PGM_P const error, PGM_P const component)
#else
    void onPrinterKilled(PGM_P const msg)
#endif
    {

#if CONFIGURATION_H_VERSION > 020000
    	errorParam.error = error;
    	errorParam.component = component;
#else
    	errorParam.error = msg;
    	errorParam.component = "";
#endif
        doPrinterKilled = true;
        marlin_killed = true;
    }

    void onPrintTimerStarted  ()
    {
        doPrintTimerStarted = true;
    }

    void onPrintTimerPaused   ()
    {
        doPrintTimerPaused = true;
    }

    void onPrintTimerStopped  ()
    {
        doPrintTimerStopped = true;;
    }

    void onFilamentRunout     (const ExtUI::extruder_t extruder)
    {
    	filamentRunoutParam.extruder = extruder;
        doFilamentRunout = true;
    }

    void onUserConfirmRequired(const char * const msg)
    {
    	static String mesgString;
    	mesgString = String(msg);
    	UserConfirmRequiredParam.msg = mesgString.c_str();
    	doUserConfirmRequired = true;
    }

    void onStatusChanged      (const char * const msg)
    {
    	static String mesgString;
    	mesgString = String(msg);
    	StatusChangedParam.msg = mesgString.c_str();
    	doStatusChanged = true;
    }

    void onFactoryReset       ()
    {
        doFactoryReset = true;
    }

    /////////////////////////////新添加API///////////////////////////
    void onStoreSettings(char *buff) {
      // This is called when saving to EEPROM (i.e. M500). If the ExtUI needs
      // permanent data to be stored, it can write up to eeprom_data_size bytes
      // into buff.

      // Example:
      //  static_assert(sizeof(myDataStruct) <= ExtUI::eeprom_data_size);
      //  memcpy(buff, &myDataStruct, sizeof(myDataStruct));

      doStoreSettings = true;
    }

    void onLoadSettings(const char *buff) {
      // This is called while loading settings from EEPROM. If the ExtUI
      // needs to retrieve data, it should copy up to eeprom_data_size bytes
      // from buff

      // Example:
      //  static_assert(sizeof(myDataStruct) <= ExtUI::eeprom_data_size);
      //  memcpy(&myDataStruct, buff, sizeof(myDataStruct));

      doLoadSettings = true;
    }

    void onConfigurationStoreWritten(bool success) {
      // This is called after the entire EEPROM has been written,
      // whether successful or not.

      doConfigurationStoreWritten = true;
    }

    void onConfigurationStoreRead(bool success) {
      // This is called after the entire EEPROM has been read,
      // whether successful or not.

      doConfigurationStoreRead = true;
    }
#if CONFIGURATION_H_VERSION > 020000
#if HAS_PID_HEATING
  void onPidTuning(const result_t rst)
  {
	  //TODO:实现PID信号函数
	  //显示不同的提示信息
	  switch(rst)
	  {
	  case PID_BAD_EXTRUDER_NUM:break;
	  case PID_TEMP_TOO_HIGH:break;
	  case PID_TUNING_TIMEOUT:break;
	  case PID_DONE:break;
	  }

	  doPidTuning = true;
  }
#endif
#endif

#if HAS_LEVELING
  #if HAS_MESH
    void onMeshUpdate(const int8_t xpos, const int8_t ypos, const float zval)
    {
    	//TODO:实现自动调平网面的信号函数

    	doMeshUpdate = true;
    }
  #endif
#endif

#if ENABLED(POWER_LOSS_RECOVERY)
  void onPowerLossResume()
  {
	  //TODO:完成断电续打功能
	  PowerLossResumeParam.msg = "onPowerLossResume";
	  doPowerLossResume = true;
  }
#endif

}


void marlin_event_process()
{
//	vTaskSuspendAll();

	//NOTE: marlin 被杀后不应该再进行其他的事件处理
	if( ExtUI::doStartup                   && !marlin_killed ) { ExtUI::doStartup = false;                  MarlinUi::getInstance()->getSignalStartup            ().emit(); }
	if( ExtUI::doIdle                      && !marlin_killed ) { ExtUI::doIdle = false;                     MarlinUi::getInstance()->getSignalIdle               ().emit(); }
	if( ExtUI::doMediaInserted             && !marlin_killed ) { ExtUI::doMediaInserted = false;            MarlinUi::getInstance()->getSignalMediaInserted      ().emit(); }
	if( ExtUI::doMediaError                && !marlin_killed ) { ExtUI::doMediaError = false;               MarlinUi::getInstance()->getSignalMediaError         ().emit(); }
	if( ExtUI::doMediaRemoved              && !marlin_killed ) { ExtUI::doMediaRemoved = false;             MarlinUi::getInstance()->getSignalMediaRemoved       ().emit(); }
	if( ExtUI::doPlayTone                  && !marlin_killed ) { ExtUI::doPlayTone = false;                 MarlinUi::getInstance()->getSignalPlayTone           ().emit(&ExtUI::playToneParam); }
	if( ExtUI::doPrinterKilled                               ) { ExtUI::doPrinterKilled = false;            MarlinUi::getInstance()->getSignalPrinterKilled      ().emit(&ExtUI::errorParam);}
	if( ExtUI::doPrintTimerStarted         && !marlin_killed ) { ExtUI::doPrintTimerStarted = false;        MarlinUi::getInstance()->getSignalPrintTimerStarted  ().emit(); }
	if( ExtUI::doPrintTimerPaused          && !marlin_killed ) { ExtUI::doPrintTimerPaused = false;         MarlinUi::getInstance()->getSignalPrintTimerPaused   ().emit(); }
	if( ExtUI::doPrintTimerStopped         && !marlin_killed ) { ExtUI::doPrintTimerStopped = false;        MarlinUi::getInstance()->getSignalPrintTimerStopped  ().emit(); }
	if( ExtUI::doFilamentRunout            && !marlin_killed ) { ExtUI::doFilamentRunout = false;           MarlinUi::getInstance()->getSignalFilamentRunout     ().emit(&ExtUI::filamentRunoutParam); }
	if( ExtUI::doUserConfirmRequired       && !marlin_killed ) { ExtUI::doUserConfirmRequired = false;      MarlinUi::getInstance()->getSignalUserConfirmRequired().emit(&ExtUI::UserConfirmRequiredParam); }
	if( ExtUI::doStatusChanged             && !marlin_killed ) { ExtUI::doStatusChanged = false;            MarlinUi::getInstance()->getSignalStatusChanged      ().emit(&ExtUI::StatusChangedParam); }
	if( ExtUI::doFactoryReset              && !marlin_killed ) { ExtUI::doFactoryReset = false;             MarlinUi::getInstance()->getSignalFactoryReset       ().emit(); }
	if( ExtUI::doStoreSettings             && !marlin_killed ) { ExtUI::doStoreSettings = false;            MarlinUi::getInstance()->getSignalStoreSettings      ().emit(); }
	if( ExtUI::doLoadSettings              && !marlin_killed ) { ExtUI::doLoadSettings = false;             MarlinUi::getInstance()->getSignalLoadSettings       ().emit(); }
	if( ExtUI::doConfigurationStoreWritten && !marlin_killed ) { ExtUI::doConfigurationStoreWritten = false; }
	if( ExtUI::doConfigurationStoreRead    && !marlin_killed ) { ExtUI::doConfigurationStoreRead = false;    }
	if( ExtUI::doPidTuning                 && !marlin_killed ) { ExtUI::doPidTuning = false;                 }
	if( ExtUI::doMeshUpdate                && !marlin_killed ) { ExtUI::doMeshUpdate = false;                }
	if( ExtUI::doPowerLossResume           && !marlin_killed ) { ExtUI::doPowerLossResume = false;          MarlinUi::getInstance()->getSignalPowerLossResume      ().emit(&ExtUI::PowerLossResumeParam); }

//	xTaskResumeAll();
}
#else
	#define NO_MARLINUI
#endif

//有效的电压范围是2.6v~3.6v
uint32_t try_get_mcu_votage()
{
	vTaskSuspendAll(); //停止任务调度

	//读取核心电压值
	uint32_t mcu_vot = mcuVotage();
	uint8_t retry = 3;
	while(--retry && mcu_vot < 2600 && mcu_vot > 3600) //尝试3次
	{
		mcu_vot = mcuVotage();
	}

	xTaskResumeAll(); //恢复任务调度

	if(mcu_vot < 2600 && mcu_vot > 3600)
		return 0;
	else
		return mcu_vot;
}

void mcu_retset()
{
	__set_FAULTMASK(1);//关闭总中断
	NVIC_SystemReset();//请求单片机重启
}


bool check_mcu_outage(uint32_t votage_limit = 3000,uint32_t interval = 500,bool reset = true)
{
#ifdef POWER_LOSS_RECOVERY
	if(!ExtUI::getOutageState())
		return true;
#endif

	static bool mcuVot3V2 = false;
	static bool mcuVotXXX = false;
	static bool mcuVot3v2_again = false;

	//限制核心掉电检测频率
	static uint32_t lastTime = 0;
	uint32_t currTime = millis();
	if(currTime - lastTime < interval )
	{
		return false;
	}

	uint32_t mcu_vot = try_get_mcu_votage();
	if(mcu_vot)//电压读取成功
		lastTime = currTime;
	else
		return false;

#if ORTUR_BOARD < 60 || ORTUR_BOARD >= 63
	//检查电压是否掉到了重启的门限
    if(reset && mcu_vot < votage_limit)
	{
    	printf("Mcu Outage Reset.\n");
    	mcu_retset();
	}
#endif

    //检查电压是否出现了波动从3.2V掉下去又回到3.2v,需要重启
	if(!mcuVotXXX &&  mcu_vot > 3200)
	{
		mcuVot3V2 = true;
		mcuVotXXX = false;
		mcuVot3v2_again = false;
	}

	if(mcuVot3V2 && !mcuVotXXX && mcu_vot < 3200)
	{
		mcuVotXXX = true;
	}

	if(mcuVot3V2 && mcuVotXXX &&  mcu_vot > 3200)
	{
		mcuVot3v2_again = true;
	}

    if(mcuVot3V2 && mcuVotXXX && mcuVot3v2_again)
	{
    	mcuVot3V2 = false;
		mcuVotXXX = false;
		mcuVot3v2_again = false;
		if(reset){
			printf("Mcu Fluctuate Reset\n");
			mcu_retset();
		}
	}

    return true;
}

void check_mcu_start(uint32_t timeout = 4000)
{
	uint32_t lastTime = millis();
	while(!check_mcu_outage(3200,250,false))
	{
		if(millis() - lastTime > timeout )
		{
			mcu_retset() ;
		}
	}
}

#if ORTUR_BOARD == 62 && defined(LCD_RST_PIN)

bool mcu_reset_request = false;
const uint32_t mcu_reset_delay = 50;
uint64_t mcu_reset_stamp = 0;

//屏幕按键使得mcu重置
void set_mcu_reset()
{
	mcu_reset_request = true;
	mcu_reset_stamp = millis();
}

void do_mcu_reset()
{
	if(mcu_reset_request)
	{
		bool mcu_reset_trigger = digitalRead(LCD_RST_PIN) == LOW ;
		if(mcu_reset_trigger)
		{
			if(millis() >  mcu_reset_stamp + mcu_reset_delay)
				mcu_retset();
		}
		else
		{
			mcu_reset_request = false;
		}
	}
}

//初始化屏幕reset脚
void tft_reset_init()
{
	//默认设置为输入上拉状态
	pinMode(LCD_RST_PIN,INPUT_PULLUP);
	attachInterrupt(LCD_RST_PIN,set_mcu_reset,FALLING);
}

void tft_reset_trigger()
{
	//先移除引脚中断
	detachInterrupt(LCD_RST_PIN);

	//设置为输出状态
	pinMode(LCD_RST_PIN,OUTPUT);
	digitalWrite(LCD_RST_PIN,HIGH);
	delay(5);
	digitalWrite(LCD_RST_PIN,LOW);
	delay(10);
	digitalWrite(LCD_RST_PIN,HIGH);

	//还原屏幕复位引脚配置
	tft_reset_init();
}

#endif

extern "C" {

//eeprom加锁
void spi_mutex_lock()
{
	xSemaphoreTake(spi_mutex, portMAX_DELAY);
}

//eeprom解锁
void spi_mutex_unlock()
{
	xSemaphoreGive(spi_mutex);
}

//gcode命令缓存加锁
void gcode_mutex_lock()
{
	xSemaphoreTake(gcode_mutex, portMAX_DELAY);
}

//gcode命令缓存解锁
void gcode_mutex_unlock()
{
	xSemaphoreGive(gcode_mutex);
}

void system_suspend()
{
	if(marlin_nest_ISR) return;
	vTaskSuspendAll();
}

void system_resume()
{
	if(marlin_nest_ISR) return;
	xTaskResumeAll();
}

} //extern "C"

//------------------------------------------------------------------------------

// Declare the thread function for Marlin_Thread.
void Marlin_Thread(void* arg) {
  UNUSED(arg);
  marlinui_task_first = false;
  marlin_setup(); //初始化marlin
  while (1) {
#if defined(CORE_CALLBACK)
    CoreCallback();
#endif

#if ORTUR_BOARD == 62 && defined(LCD_RST_PIN)
	  do_mcu_reset();
#endif

    //检查系统的内核电压情况
    check_mcu_outage();

    marlin_loop(); //运行marlin
    serialEventRun();
  }
}

void Marlin_Thread_Suspend()
{
	vTaskSuspend(marlin_task_handler);
}

void Marlin_Thread_Resume()
{
	vTaskResume(marlin_task_handler);
}

void Marlin_Kill_FromISR(PGM_P const lcd_error=nullptr, PGM_P const lcd_component=nullptr, const bool steppers_off=false)
{
	kill_FromISR = true;
	kill_lcd_error = lcd_error;
	kill_lcd_component = lcd_component;
	kill_steppers_off = steppers_off;
}

void Do_Marlin_Kill_FromISR()
{
	//处理来自中断的自杀
	if(kill_FromISR){
		kill_FromISR = false;
		kill(kill_lcd_error,kill_lcd_component,kill_steppers_off);
	}
}

//处理界面事件和界面刷新
//NOTE:marlin Kill 函数将会在Marlin任务中运行
void MarlinUI_Process()
{
#ifndef NO_MARLINUI
	  if(marlin_killed)
	  {
		  check_mcu_outage();
	  }

	  marlin_event_process(); //处理来自marlin的事件
	  marlinUiRun();
#endif
}

#ifndef NO_MARLINUI
//------------------------------------------------------------------------------
// Declare the thread function for MaelinUI_Thread.
void MarlinUI_Thread(void* arg) {
  UNUSED(arg);
  if(marlinui_task_first)
	  vTaskSuspend(marlinui_task_handler);
  marlinUiInit(); //初始化界面
  while (1) {

#if ORTUR_BOARD == 62 && defined(LCD_RST_PIN)
	  do_mcu_reset();
#endif

	  MarlinUI_Process(); //运行界面

	  if(!marlin_killed)
		  vTaskDelay(std::min(LV_REFR_PERIOD,LV_INDEV_READ_PERIOD)/2); //主动让出CPU
#ifndef DEBUG
	  else
		  _watchdog_refresh();//喂养看门狗
#endif
  }
}
#endif

void MarlinUI_Thread_Suspend()
{
	vTaskSuspend(marlinui_task_handler);
}

void MarlinUI_Thread_Resume()
{
	vTaskResume(marlinui_task_handler);
}


//------------------------------------------------------------------------------
void setup() {

  Serial.begin(BAUDRATE);
  printf("Mcu Power Up.\n");

  //NOTE: 开启数学运算时除零报错
{
	volatile int * SCB_CCR = (volatile int *) 0xE000ED14; // SCB->CCR
	*SCB_CCR |= (1 << 4); /* bit4: DIV_0_TRP. */
}

  //NOTE:注册错误追踪库
  cm_backtrace_init(CUSTOM_MACHINE_NAME , "ORTUR V" STRINGIFY(ORTUR_BOARD) , "Marlin " SHORT_BUILD_VERSION " " __DATE__ );


  //延时200多毫秒,等待各电路器件电压正常
  delay(250);
  //if(ExtUI::getOutageState()) //高压未供电时,需要多等一会,让电容充电
  //  delay(4000);

  //检查cpu是否满足运行条件
  check_mcu_start();

#if ORTUR_BOARD == 62 && defined(LCD_RST_PIN)
  //初始化屏幕的复位脚
  tft_reset_init();
#endif

  //初始化一些任务数据
  spi_mutex = xSemaphoreCreateMutex();
  gcode_mutex = xSemaphoreCreateMutex();
  // check for creation errors
  if ((spi_mutex == NULL) || (gcode_mutex == NULL)){
    Serial.println(F("FreeRtos: Mutex Creation problem"));
    while(1);
  }

#ifndef NO_MARLIN
  // create task at priority two
  portBASE_TYPE s1 = xTaskCreate(Marlin_Thread, "Marlin_Thread", configMINIMAL_STACK_SIZE*2*2/* 1KB */, NULL, 1, &marlin_task_handler);
  // check for creation errors
  if (s1 != pdPASS){
    Serial.println(F("FreeRtos: Marlin_Thread Creation problem"));
    while(1);
  }
#endif

  // create task at priority one
#ifndef NO_MARLINUI
  portBASE_TYPE s2 = xTaskCreate(MarlinUI_Thread,"MarlinUI_Thread", configMINIMAL_STACK_SIZE*2*3/*2KB*/, NULL, 1, &marlinui_task_handler);
  // check for creation errors
  if (s2 != pdPASS){
    Serial.println(F("FreeRtos: MarlinUI_Thread Creation problem"));
    while(1);
  }
#endif

  // start scheduler
  vTaskStartScheduler();
  Serial.println("FreeRtos: Insufficient RAM");
  while(1);
}

//------------------------------------------------------------------------------
void loop() {
  // Not used.

#ifdef NO_MARLIN
	Marlin_Thread(NULL);
#endif

}

#endif
