/**
 * @file     STM32FreeRTOS.c
 * @brief    Based on FreeRTOS for Due and Teensy 3.0
 * @modified by Frederic Pillon <frederic.pillon@st.com> for STMicroelectronics.
 */
#include <STM32FreeRTOS.h>
#include <Arduino.h>

#ifdef USE_FREERTOS
#ifndef DEBUG
extern void _watchdog_refresh();
#endif
#endif

//Use custom error handling
// see Marlin DebugMonitor.cpp
#define USE_CUSTOM_ERROR_HANDLING


//------------------------------------------------------------------------------
/** delay between led error flashes
 * \param[in] millis milliseconds to delay
 */
static void delayMS(uint32_t millis) {
  uint32_t iterations = millis * (F_CPU/72/1000);
  uint32_t i;
  for(i = 0; i < iterations; ++i) {
    __asm__("nop\n\t");
  }
}

//------------------------------------------------------------------------------
/** Blink error pattern
 *
 * \param[in] n  number of short pulses
 */
//static
void errorBlink(int n) {
#if defined(LED_BUILTIN) || defined(LED_ERROR)
	//NOTE:程序有可能卡在Pin的模式设置
//#ifdef LED_BUILTIN
//  noInterrupts();
//  pinMode(LED_BUILTIN, OUTPUT);
//#endif // LED_BUILTIN
//#ifdef LED_ERROR
//  pinMode(LED_ERROR, OUTPUT);
//#endif
  for (;;) {
    int i;
    for (i = 0; i < n; i++) {
#ifdef LED_BUILTIN
      digitalWrite(LED_BUILTIN, 1);
#endif
#ifdef LED_ERROR
      digitalWrite(LED_ERROR, 1);
      analogWrite(LED_ERROR, 255);
#endif
#ifndef DEBUG
    _watchdog_refresh();
#endif
      delayMS(300);
#ifdef LED_BUILTIN
      digitalWrite(LED_BUILTIN, 0);
#endif
#ifdef LED_ERROR
      digitalWrite(LED_ERROR, 0);
      analogWrite(LED_ERROR, 100);
#endif
#ifndef DEBUG
    _watchdog_refresh();
#endif
      delayMS(300);
    }
#ifndef DEBUG
    _watchdog_refresh();
#endif
    delayMS(2000);
#ifdef USE_FREERTOS
#ifndef DEBUG
    _watchdog_refresh();
#endif
#endif
  }
#else
  while(1);
#endif
}


//------------------------------------------------------------------------------
/** assertBlink
 * Blink one short pulse every two seconds if configASSERT fails.
*/
void assertBlink() {
  errorBlink(1);
}
//------------------------------------------------------------------------------
#if ( configUSE_MALLOC_FAILED_HOOK == 1 )
	/** vApplicationMallocFailedHook()
   Blink two short pulses if malloc fails.

	will only be called if
	configUSE_MALLOC_FAILED_HOOK is set to 1 in FreeRTOSConfig.h.  It is a hook
	function that will get called if a call to pvPortMalloc() fails.
	pvPortMalloc() is called internally by the kernel whenever a task, queue,
	timer or semaphore is created.  It is also called by various parts of the
	demo application.  If heap_1.c or heap_2.c are used, then the size of the
	heap available to pvPortMalloc() is defined by configTOTAL_HEAP_SIZE in
	FreeRTOSConfig.h, and the xPortGetFreeHeapSize() API function can be used
	to query the size of free heap space that remains (although it does not
	provide information on how the remaining heap might be fragmented). */
void vApplicationMallocFailedHook() {
  errorBlink(2);
}
#endif /* configUSE_MALLOC_FAILED_HOOK == 1 */

//------------------------------------------------------------------------------
#if ( configUSE_IDLE_HOOK == 1 )
	/** vApplicationIdleHook() will only be called if configUSE_IDLE_HOOK is set
	to 1 in FreeRTOSConfig.h.  It will be called on each iteration of the idle
	task.  It is essential that code added to this hook function never attempts
	to block in any way (for example, call xQueueReceive() with a block time
	specified, or call vTaskDelay()).  If the application makes use of the
	vTaskDelete() API function (as this demo application does) then it is also
	important that vApplicationIdleHook() is permitted to return to its calling
	function, because it is the responsibility of the idle task to clean up
	memory allocated by the kernel to any task that has since been deleted. */
void  __attribute__((weak)) vApplicationIdleHook( void ) {
  void loop();
  loop();
}
#endif /* configUSE_IDLE_HOOK == 1 */

/*-----------------------------------------------------------*/
#if ( configCHECK_FOR_STACK_OVERFLOW >= 1 )
	/**  Blink three short pulses if stack overflow is detected.
	Run time stack overflow checking is performed if
	configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
	function is called if a stack overflow is detected.
  \param[in] pxTask Task handle
  \param[in] pcTaskName Task name
  */
void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName) {
  (void) pcTaskName;
  (void) pxTask;
  errorBlink(3);
}
#endif /* configCHECK_FOR_STACK_OVERFLOW >= 1 */

#ifndef USE_CUSTOM_ERROR_HANDLING

//------------------------------------------------------------------------------
// catch exceptions
/** Hard fault - blink four short flash every two seconds */
void hard_fault_isr() {
  //printf("Hard fault isr\n");
  errorBlink(4);
}
/** Hard fault - blink four short flash every two seconds */
void HardFault_Handler() {
  errorBlink(4);
}

/** Bus fault - blink five short flashes every two seconds */
void bus_fault_isr() {
  errorBlink(5);
}
/** Bus fault - blink five short flashes every two seconds */
void BusFault_Handler() {
  errorBlink(5);
}

/** Usage fault - blink six short flashes every two seconds */
void usage_fault_isr() {
  errorBlink(6);
}
/** Usage fault - blink six short flashes every two seconds */
void UsageFault_Handler() {
  errorBlink(6);
}

#endif //USE_CUSTOM_ERROR_HANDLING

/*-----------------------------------------------------------*/
#if ( configUSE_TICK_HOOK == 1 )
	/** This function will be called by each tick interrupt if
	configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h.  User code can be
	added here, but the tick hook is called from an interrupt context, so
	code must not attempt to block, and only the interrupt safe FreeRTOS API
	functions can be used (those that end in FromISR()). */
void __attribute__((weak)) vApplicationTickHook() {
}
#endif /* configUSE_TICK_HOOK == 1 */

/*-----------------------------------------------------------*/
/** Dummy time stats gathering functions need to be defined to keep the
linker happy.  Could edit FreeRTOSConfig.h to remove these.*/
void vMainConfigureTimerForRunTimeStats( void ) {}
/** Dummy function
 *  \return zero
 */
unsigned long ulMainGetRunTimeCounterValue() {return 0UL;}
