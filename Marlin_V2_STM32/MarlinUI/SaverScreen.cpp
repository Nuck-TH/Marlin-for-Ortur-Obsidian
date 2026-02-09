#include "SaverScreen.h"
#include <core/lvstyle.hpp>
#include "theme.h"
#include "lv_fonts/lv_font_builtin.h"
#include <objx/lvbutton.hpp>
#include <objx/lvlabel.hpp>
#include "marlinui.h"

#ifdef MARLIN_UI_SIM
    #include <QTime>
#else
	#include <TFT_eSPI.h>
    extern TFT_eSPI tft;
    extern uint32_t last_touch_time;
#endif

#ifndef MARLIN_UI_SIM
#define SCREEN_SAVER_INTERVAL (10*60*1000)
#else
#define SCREEN_SAVER_INTERVAL (5*1000)
#endif

SaverScreen::SaverScreen()
{

}


bool SaverScreen::initScreen()
{
    int screenWidth = this->width();
    int screenHeight = this->height();

    styleButton =  THEME_STYLE_GET(Theme_screen_BlueDark);
    styleButton->body.radius = 0;
    styleButton->body.border.color = LV_COLOR_BLACK;
    styleButton->body.main_color = LV_COLOR_BLACK;
    styleButton->body.grad_color = LV_COLOR_BLACK;
    styleButton->text.color = LV_COLOR_WHITE;

    LVButton * touchBut = new LVButton(this,nullptr);
    touchBut->setSize(screenWidth,screenHeight);
    touchBut->setStyle(LV_BTN_STATE_PR,styleButton);
    touchBut->setStyle(LV_BTN_STATE_REL,styleButton);
    touchBut->setStyle(LV_BTN_STATE_TGL_REL,styleButton);
    touchBut->setStyle(LV_BTN_STATE_TGL_PR,styleButton);
    touchBut->setLayout(LV_LAYOUT_OFF);
    touchBut->align(LV_ALIGN_CENTER);

    touchBut->setAction([this](struct _lv_obj_t * obj)->lv_res_t
    {
        MarlinUi::getInstance()->showPrintingScreen();
    },LV_BTN_ACTION_CLICK);

    styleBrand = THEME_STYLE_GET(Theme_screen_ButtonArea);
    styleBrand->text.font = &lv_font_dejavu_30;

    m_labBrandName = new LVLabel(touchBut,nullptr);
    m_labBrandName->setStyle(styleBrand);
    m_labBrandName->setStaticText(
            #ifndef MARLIN_UI_SIM
                CUSTOM_MACHINE_NAME
            #else
                "Ortur Obsitian"
            #endif
                );
    m_labBrandName->setAlign(LV_LABEL_ALIGN_CENTER);
    m_labBrandName->align(LV_ALIGN_CENTER);

    m_relocationTask = new ScreenTask(this,500);
    m_relocationTask->setTaskFunc([&](){

    	static uint32_t counter = 0;
    	counter ++;
    	if(counter*500 >= SCREEN_SAVER_INTERVAL)
    	{
    		counter = 0;

    		lv_coord_t randWidth = this->width() - m_labBrandName->getWidth();
			lv_coord_t randHeight = this->height() - m_labBrandName->getHeight();

		  #ifndef MARLIN_UI_SIM
			// randomize using noise
			srand(millis());
		  #else
			srand(QTime::currentTime().msecsSinceStartOfDay());
		  #endif

			lv_coord_t x_offset = rand()%randWidth - randWidth/2;
			lv_coord_t y_offset = rand()%randHeight - randHeight/2;

			m_labBrandName->align(LV_ALIGN_CENTER,x_offset ,y_offset);
    	}

#ifndef MARLIN_UI_SIM
        //检测到点击之后跳转回打印界面
		if(last_touch_time + SCREEN_SAVER_TIME > millis())
			MarlinUi::getInstance()->showPrintingScreen();
#endif
    });

    return true;
}


void SaverScreen::afterShow()
{
#ifndef MARLIN_UI_SIM
    //降低屏幕亮度
	tft.setBackLight(50);
#endif
}

void SaverScreen::afterHide()
{
#ifndef MARLIN_UI_SIM
    //恢复屏幕亮度
	tft.setBackLight(255);
	last_touch_time = millis();
#endif
}
