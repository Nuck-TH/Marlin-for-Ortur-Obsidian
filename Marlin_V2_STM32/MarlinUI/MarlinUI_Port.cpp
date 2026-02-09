#include <Arduino.h>

///////////LVGL /////////////////
#include "lvgl/lvgl.h"
#include "lv_conf.h"
#include <lvapplication.h>
#include <themes/lvtheme.h>
#include <lvgl>
#include <marlinui.h>

//#include <SerialFlash.h>

#include <src/MarlinCore.h>
#if USE_BEEPER
  #include "src/libs/buzzer.h"
#endif

#include <spiflash.h>

#include <TFT_eSPI.h>

//#undef STM32_DMA

static bool lcd_reset = false; //重置LCD,应对白屏时彩屏界面的恢复

TFT_eSPI tft = TFT_eSPI();       // instance TFT library

#define RGB888_T_BGR565(RGB) (((((RGB>>16)&0xff)>>3)<<11 + (((RGB>>8)&0xff)>>2)<<5 + (((RGB>>0)&0xff)>>2)))
#define BGCOLOR  RGB888_T_BGR565(0x111417)  // 0b0001000010100010    //0x111417          // background color black
#define TFT_ORI    1             // Landscape orientation

#define CAL_DATA_ADDR  1000      // 存在1KB的倒数24B中

#ifdef USE_FREERTOS
extern "C"{
extern void	system_suspend();
extern void	system_resume();
}
#endif

uint32_t last_touch_time = 0;

//请求屏幕重置
void request_lcd_reset()
{
	lcd_reset = true;
}

//屏幕重置初始化
void do_lcd_reset()
{
	if(lcd_reset)
	{
		//读取此时的屏幕状态寄存器
		uint64_t tft_rddst_0 = tft.readcommand40(ILI9341_RDDST);

#if defined(USE_FREERTOS)
		system_suspend();
#endif
		//重新初始化屏幕
		tft.init();
		tft.setRotation(TFT_ORI);
#if defined(USE_FREERTOS)
	system_resume();
#endif

		//读取此时的屏幕状态寄存器
		uint64_t tft_rddst_1 = tft.readcommand40(ILI9341_RDDST);

		//char tempStr[96] = "";
		//sprintf(tempStr,"%" PRIu64 " - %" PRIu64,tft_rddst_0,tft_rddst_1);

#if defined(USE_FREERTOS)
		system_suspend();
#endif
		//重新初始化屏幕
		tft.init();
		tft.setRotation(TFT_ORI);
#if defined(USE_FREERTOS)
	system_resume();
#endif

		Screen::showBubble("Screen reinitialize.");

		//刷新界面
		lv_area_t area;
		area.x1 = 0;
		area.y1 = 0;
		area.x2 = LV_HOR_RES - 1;
		area.y2 = LV_VER_RES - 1;
		lv_inv_area(&area);
		lv_refr_now();
		lcd_reset = false;
	}
}

// Code to run a screen calibration, not needed when calibration values set in setup()
void touch_calibrate(bool force = false)
{
	uint16_t calData[5+1];
	uint8_t calDataOK = 0;
	uint16_t calDataCrc = 0;

	uint16_t x = 0;
	uint16_t y = 0;

	if(!force)
	{
		uint16_t threshold = 20;// 20 * 10 ms delay 200 ms
		while(tft.getTouch(&x,&y) && --threshold)
		  delay(10);
		if(threshold)
		{
			//没有触发校准,读取设置中的触摸参数
			W25QXX_Read((uint8_t*)calData,(uint32_t)(EEPROM_ADDR+CAL_DATA_ADDR),sizeof(uint16_t)*6);
			calcu_crc16(&calDataCrc,calData,sizeof(uint16_t)*5);
			calDataOK = calDataCrc == calData[5];
			if(calDataOK)
			{
				tft.setTouch(calData);
				return;
			}
		}
	}

  // Calibrate
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(20, 0);
  tft.setTextFont(2);
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  tft.println("Calibrate Touch");
  printf("Calibrate Touch\n");

  tft.setCursor(tft.width()/4, tft.height()/2);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.println("Touch corners as indicated");

  printf("Wait for release.\n");
  while(tft.getTouch(&x,&y)) delay(10); //等待松手
  delay(1000);

  tft.calibrateTouch(calData, TFT_MAGENTA, TFT_BLACK, 15);

  //TODO:保存触摸数据
  calData[5] = 0;
  calcu_crc16(calData+5,calData,sizeof(uint16_t)*5);
  W25QXX_Write((uint8_t*)calData,(uint32_t)(EEPROM_ADDR+CAL_DATA_ADDR),sizeof(uint16_t)*6);

  printf("// Use this calibration code in setup():\n");
  printf("  uint16_t calData[5] = ");
  printf("{ ");

  for (uint8_t i = 0; i < 5; i++)
  {
	  printf("%d",calData[i]);
    if (i < 4) printf(", ");
  }

  printf(" };\n");
  printf("  tft.setTouch(calData);\n");

  tft.fillScreen(TFT_BLACK);
  tft.setCursor(tft.width()/4, tft.height()/2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.println("Calibration complete!");
  printf("Calibration complete!\n");

  delay(2000);
}

extern "C" {

/* Flush the content of the internal buffer the specific area on the display
 * You can use DMA or any hardware acceleration to do this operation in the background but
 * 'lv_flush_ready()' has to be called when finished
 * This function is required only when LV_VDB_SIZE != 0 in lv_conf.h*/
void ex_disp_flush(int32_t x1, int32_t y1, int32_t x2, int32_t y2, const lv_color_t * color_p)
{
    /*The most simple case (but also the slowest) to put all pixels to the screen one-by-one*/

#ifdef STM32_DMA
	if(tft.DMA_Enabled)
		while(tft.dmaBusy());
#if defined(USE_FREERTOS) && defined(STM32_DMA)
	system_suspend();
#endif

	// Grab exclusive use of the SPI bus
	tft.startWrite();
	tft.pushImageDMA(x1,y1,x2-x1+1,y2-y1+1,(uint16_t *)color_p);

#if !LV_VDB_DOUBLE || !defined(STM32_DMA)
	// Release exclusive use of SPI bus ( here as a reminder... forever loop prevents execution)
	tft.endWrite();
#endif

#if defined(USE_FREERTOS) && defined(STM32_DMA)
	system_resume();
#endif

#else

	// Grab exclusive use of the SPI bus
	tft.startWrite();
	tft.pushImage(x1,y1,x2-x1+1,y2-y1+1,(uint16_t *)color_p);
	// Release exclusive use of SPI bus ( here as a reminder... forever loop prevents execution)
	tft.endWrite();

    /* IMPORTANT!!!
     * Inform the graphics library that you are ready with the flushing*/
    lv_flush_ready();
#endif



}


/* Write a pixel array (called 'map') to the a specific area on the display
 * This function is required only when LV_VDB_SIZE == 0 in lv_conf.h*/
void ex_disp_map(int32_t x1, int32_t y1, int32_t x2, int32_t y2, const lv_color_t * color_p)
{
    /*The most simple case (but also the slowest) to put all pixels to the screen one-by-one*/
}


/* Write a pixel array (called 'map') to the a specific area on the display
 * This function is required only when LV_VDB_SIZE == 0 in lv_conf.h*/
void ex_disp_fill(int32_t x1, int32_t y1, int32_t x2, int32_t y2,  lv_color_t color)
{
    /*The most simple case (but also the slowest) to put all pixels to the screen one-by-one*/

}

#if USE_LV_GPU

/* If your MCU has hardware accelerator (GPU) then you can use it to blend to memories using opacity
 * It can be used only in buffered mode (LV_VDB_SIZE != 0 in lv_conf.h)*/
void ex_mem_blend(lv_color_t * dest, const lv_color_t * src, uint32_t length, lv_opa_t opa)
{
    /*It's an example code which should be done by your GPU*/

    int32_t i;
    for(i = 0; i < length; i++) {
        dest[i] = lv_color_mix(dest[i], src[i], opa);
    }
}

/* If your MCU has hardware accelerator (GPU) then you can use it to fill a memory with a color
 * It can be used only in buffered mode (LV_VDB_SIZE != 0 in lv_conf.h)*/
void ex_mem_fill(lv_color_t * dest, uint32_t length, lv_color_t color)
{
    /*It's an example code which should be done by your GPU*/

    int32_t i;
    for(i = 0; i < length; i++) {
        dest[i] = color;
    }
}

#endif

/* Read the touchpad and store it in 'data'
 * Return false if no more data read; true for ready again */
bool ex_tp_read(lv_indev_data_t * data)
{
    /* Read your touchpad */
    /* data->state = LV_INDEV_STATE_REL or LV_INDEV_STATE_PR */
    /* data->point.x = tp_x; */
    /* data->point.y = tp_y; */

	static bool pressed = false;
	static uint32_t last_pressed_time = 0;

	static uint16_t x = 0;
	static uint16_t y = 0;

#if LV_VDB_DOUBLE && defined(STM32_DMA)
	#if defined(USE_FREERTOS) && defined(STM32_DMA)
		system_suspend();
	#endif

	// Release exclusive use of SPI bus
	tft.endWrite();

	#if defined(USE_FREERTOS) && defined(STM32_DMA)
		system_resume();
	#endif
#endif

//	data->point.x = 0;
//	data->point.y = 0;

#if defined(TOUCH_INT_PIN)
	if(!digitalRead(TOUCH_INT_PIN))
	{
#endif
		pressed = tft.getTouch((uint16_t*)&data->point.x,(uint16_t*)&data->point.y,350);
		x = data->point.x;
		y = data->point.y;

#if defined(TOUCH_INT_PIN)
	}
	else
	{
		pressed = false;
		data->point.x = x;
		data->point.y = y;
	}
#endif

	if(pressed)
	{
		data->state = LV_INDEV_STATE_PR;
		if(!last_pressed_time)
		{
			last_pressed_time = getCurrentMillis();
			last_touch_time = last_pressed_time;

#if USE_BEEPER
			//触摸提示音
			buzzer.tone(25,2700);
#endif
		}
		else if(getCurrentMillis() - last_pressed_time > 2500) //5秒后触发屏幕重启
		{
			//重新初始化屏幕
			request_lcd_reset();
			last_pressed_time = 0;
		}
	}
	else
	{
		data->state=LV_INDEV_STATE_REL;
		last_pressed_time = 0;
	}

	return false;// no more data to read because we are no buffering*/
}

}


#ifdef USE_SPI_FLASH_FONT
extern "C"
{
#ifdef USE_FREERTOS
	extern void spi_mutex_lock();
	extern void spi_mutex_unlock();
#endif
	extern void W25QXX_Init(void);
}
#endif

void memory_monitor(void*)
{}


void marlinUiInit(void)
{
	lv_indev_t IN;
	lv_theme_t theme;


	//NOTE:初始化屏幕触摸硬件
	tft.init(0,0);
	tft.setRotation(TFT_ORI);
	tft.setSwapBytes(false);
	// Draw initial framebuffer contents:
	tft.fillScreen(BGCOLOR);
	tft.setBackLight(255); //调节背光亮度
#ifdef STM32_DMA
#if defined(USE_FREERTOS)
	system_suspend();
#endif
  tft.initDMA(); // Initialise the DMA engine
#if defined(USE_FREERTOS)
	system_resume();
#endif
#endif

#if defined(TOUCH_INT_PIN)
  //初始化触摸中断脚
  pinMode(TOUCH_INT_PIN,INPUT_PULLUP);
#endif

  //校准触摸
  touch_calibrate();

#ifdef USE_SPI_FLASH_FONT
//#ifdef USE_FREERTOS
//	spi_mutex_lock();
//#endif

	W25QXX_Init();
	//SerialFlash.begin(PA15); //初始化图形库用到的SPIFlash资源

//#ifdef USE_FREERTOS
//	spi_mutex_unlock();
//#endif
#endif

	/***********************
     * Initialize LittlevGL
     ***********************/
    lv_init();

    /***********************
     * Tick interface
     ***********************/
    /* Initialize a Timer for 1 ms period and
     * in its interrupt call
     * lv_tick_inc(1); */
    //TIM2_Init(10-1,9000-1);
    /***********************
     * Display interface
     ***********************/
    /* your_display_init();*/                       /*Initialize your display*/

    lv_disp_drv_t disp_drv;                         /*Descriptor of a display driver*/
    lv_disp_drv_init(&disp_drv);                    /*Basic initialization*/

    /*Set up the functions to access to your display*/
    disp_drv.disp_flush = ex_disp_flush;            /*Used in buffered mode (LV_VDB_SIZE != 0  in lv_conf.h)*/

    disp_drv.disp_fill = ex_disp_fill;              /*Used in unbuffered mode (LV_VDB_SIZE == 0  in lv_conf.h)*/
    disp_drv.disp_map = ex_disp_map;                /*Used in unbuffered mode (LV_VDB_SIZE == 0  in lv_conf.h)*/

#if USE_LV_GPU
    /*Optionally add functions to access the GPU. (Only in buffered mode, LV_VDB_SIZE != 0)*/
    disp_drv.mem_blend = ex_mem_blend;              /*Blend two color array using opacity*/
    disp_drv.mem_fill = ex_mem_fill;                /*Fill a memory array with a color*/
#endif

    /*Finally register the driver*/
    lv_disp_drv_register(&disp_drv);


    /*************************
     * Input device interface
     *************************/
    /*Add a touchpad in the example*/
    /*touchpad_init();*/                            /*Initialize your touchpad*/
    lv_indev_drv_t indev_drv;                       /*Descriptor of an input device driver*/
    lv_indev_drv_init(&indev_drv);                  /*Basic initialization*/
    indev_drv.type = LV_INDEV_TYPE_POINTER;         /*The touchpad is pointer type device*/
    indev_drv.read = ex_tp_read;                 /*Library ready your touchpad via this function*/
    lv_indev_drv_register(&indev_drv);              /*Finally register the driver*/

    /*************************************
     * Run the task handler of LittlevGL
     *************************************/

    MarlinUi * marlinUi = MarlinUi::getInstance();
	marlinUi->initMarlinUI();
	marlinUi->showSplashScreen();

}

void marlinUiRun()
{
	do_lcd_reset();
	lv_task_handler();
}


