#include "levelingscreen.h"
#include "marlinui.h"
#include "resources.h"
#include "multilang.h"
#include "theme.h"
#include "screentask.h"
#include <lvgl>
#include "core/lvslot.hpp"
#include "numberimputscreen.h"
#include "extuiextend.h"

#include <ui_api.h>
#ifndef MARLIN_UI_SIM
#include <../../gcode/queue.h>
#endif


//NOTE:临时处理办法
#if defined(MACHINE_U20) || defined(MACHINE_U20PLUS)
  #undef HAS_LEVELING
#endif

#ifdef MACHINE_U20PLUS
  #undef HAS_LEVELING
#endif

#ifndef MIN_PROBE_EDGE
	#define MIN_PROBE_EDGE 20
#endif

#ifndef BED_FILM_THICKNESS
	#define BED_FILM_THICKNESS 0.1 //mm
#endif

using std::placeholders::_1;

lv_res_t detectAnsLevelingMesgBox(lv_obj_t * btnm, const char *txt)
{
#ifndef MARLIN_UI_SIM
    if(!strcmp(txt,"Yes"))
    	 //先探测Z-Offset 再自动调平
        ExtUI::injectCommands_P("M117Home.\nG28\nM117Test Probe Z-Offset\nG0Z"  STRINGIFY(Z_CLEARANCE_DEPLOY_PROBE) "F" STRINGIFY(Z_PROBE_SPEED_FAST) "\nG30X100Y100\nG4P500\nM851P" STRINGIFY(BED_FILM_THICKNESS) "\nG4P500\nG29\n");
    else
    	ExtUI::injectCommands_P("G28\nG29\n");

#endif

    Screen::messageBoxHide();
    return LV_RES_OK;
}

lv_res_t onSwitchLevelingModeClicked(struct _lv_obj_t * obj)
{
//    LVSwitch * sw = static_cast<LVSwitch *>(lv_obj_get_free_ptr(obj));
//    if(sw)
//    {
//        if(sw->isOn())
//        {
//
//            MarlinUi::getInstance()->getLevelingScreen()->automaticGui();
//        }
//        else
//        {
//            MarlinUi::getInstance()->getLevelingScreen()->manualGui();
//        }
//    }

	LVButton * sw = static_cast<LVButton *>(lv_obj_get_free_ptr(obj));
	if(sw)
	{
		if(sw->checked())
		{

			MarlinUi::getInstance()->getLevelingScreen()->automaticGui();
		}
		else
		{
			MarlinUi::getInstance()->getLevelingScreen()->manualGui();
		}
	}
}

lv_res_t LevelingScreen::onPosButClicked(lv_obj_t * obj)
{
    LVButton * but = static_cast<LVButton*>(lv_obj_get_free_ptr(obj));

    posFrontLeft ->setChecked(but == posFrontLeft  || but == butFrontLeft);
    posFrontRight->setChecked(but == posFrontRight || but == butFrontRight);
    posBackLeft  ->setChecked(but == posBackLeft   || but == butBackLeft);
    posBackRight ->setChecked(but == posBackRight  || but == butBackRight);

    butFrontLeft ->setChecked(but == posFrontLeft  || but == butFrontLeft);
    butFrontRight->setChecked(but == posFrontRight || but == butFrontRight);
    butBackLeft  ->setChecked(but == posBackLeft   || but == butBackLeft);
    butBackRight ->setChecked(but == posBackRight  || but == butBackRight);

    if(but == posFrontLeft  || but == butFrontLeft )
    {
#ifndef MARLIN_UI_SIM
        if(ExtUI::isPositionKnown())
        {
            char temp[40];
            const char templa[] = "G0 X%d Y%d F3000\n";

#if ENABLED(DELTA)
            sprintf(temp,templa,int(X_MIN_POS*1.141421/2+MIN_PROBE_EDGE),int(Y_MIN_POS*1.141421/2+MIN_PROBE_EDGE));
#else
            sprintf(temp,templa,int(X_MIN_POS+MIN_PROBE_EDGE),int(Y_MIN_POS+MIN_PROBE_EDGE));
#endif

            queue.enqueue_one_now("G90\n");
            queue.enqueue_one_now("G0 Z20 F600\n");
            queue.enqueue_one_now(temp);
            queue.enqueue_one_now("G0 Z0 F240\n");
        }
        else
#endif
        {
            showBubble("Need Home!");
        }
    }
    else if(but == posFrontRight || but == butFrontRight)
    {
#ifndef MARLIN_UI_SIM
        if(ExtUI::isPositionKnown())
        {
            char temp[40];
            const char templa[] = "G0 X%d Y%d F3000\n";
#if ENABLED(DELTA)
            sprintf(temp,templa,int(X_MAX_POS*1.141421/2-MIN_PROBE_EDGE),int(Y_MIN_POS*1.141421/2+MIN_PROBE_EDGE));
#else
            sprintf(temp,templa,int(X_MAX_POS-MIN_PROBE_EDGE),int(Y_MIN_POS+MIN_PROBE_EDGE));
#endif

            queue.enqueue_one_now("G90\n");
            queue.enqueue_one_now("G0 Z20 F600\n");
            queue.enqueue_one_now(temp);
            queue.enqueue_one_now("G0 Z0 F240\n");
        }
        else
#endif
        {
            showBubble("Need Home!");
        }
    }
    else if(but == posBackLeft   || but == butBackLeft  )
    {
#ifndef MARLIN_UI_SIM
        if(ExtUI::isPositionKnown())
        {
            char temp[40];
            const char templa[] = "G0 X%d Y%d F3000\n";
#if ENABLED(DELTA)
            sprintf(temp,templa,int(X_MIN_POS*1.141421/2+MIN_PROBE_EDGE),int(Y_MAX_POS*1.141421/2-MIN_PROBE_EDGE));
#else
            sprintf(temp,templa,int(X_MIN_POS+MIN_PROBE_EDGE),int(Y_MAX_POS-MIN_PROBE_EDGE));
#endif

            queue.enqueue_one_now("G90\n");
            queue.enqueue_one_now("G0 Z20 F600\n");
            queue.enqueue_one_now(temp);
            queue.enqueue_one_now("G0 Z0 F240\n");
        }
        else
#endif
        {
            showBubble("Need Home!");
        }
    }
    else if(but == posBackRight  || but == butBackRight )
    {
#ifndef MARLIN_UI_SIM
        if(ExtUI::isPositionKnown())
        {
            char temp[40];
            const char templa[] = "G0 X%d Y%d F3000\n";
#if ENABLED(DELTA)
            sprintf(temp,templa,int(X_MAX_POS*1.141421/2-MIN_PROBE_EDGE),int(Y_MAX_POS*1.141421/2-MIN_PROBE_EDGE));
#else
            sprintf(temp,templa,int(X_MAX_POS-MIN_PROBE_EDGE),int(Y_MAX_POS-MIN_PROBE_EDGE));
#endif

            queue.enqueue_one_now("G90\n");
            queue.enqueue_one_now("G0 Z20 F600\n");
            queue.enqueue_one_now(temp);
            queue.enqueue_one_now("G0 Z0 F240\n");
        }
#endif
        {
            showBubble("Need Home!");
        }
    }

    return LV_RES_OK;
}

lv_res_t LevelingScreen::onButMotionClicked(lv_obj_t *obj)
{
    MarlinUi::getInstance()->showMotionScreen();
}

float LevelingScreen::getProbeZOffset()
{
#if HAS_LEVELING
    return ExtUI::getProbeZOffset();
#else
    return 0;
#endif
}

void LevelingScreen::setProbeZOffset(float value)
{
#if HAS_LEVELING
    ExtUI::setProbeZOffset(value);
#endif
}

void LevelingScreen::manualGui()
{
    m_mode = manualLeveling;

    if(m_LevelingSynchTask)
        m_LevelingSynchTask->stop();

    //初始化手动模式界面
    butFrontLeft->clean();
    butFrontLeft->setStyle(LV_BTN_STYLE_TGL_PR,platformStyle);
    butFrontLeft->setStyle(LV_BTN_STYLE_REL,platformStyle);
    butFrontLeft->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
    butFrontLeft->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
    butFrontLeft->setToggle(true);
    butFrontLeft->setChecked(false);
    butFrontLeft->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
    LVLabel * labFontLeft = new LVLabel(butFrontLeft,nullptr);
    char temp[50];
    const char templa[] = "X:%-3d   Y:%-3d";
#ifndef MARLIN_UI_SIM
#if ENABLED(DELTA)
    sprintf(temp,templa,int(X_MIN_POS*1.141421/2+MIN_PROBE_EDGE),int(Y_MIN_POS*1.141421/2+MIN_PROBE_EDGE));
#else
    sprintf(temp,templa,int(X_MIN_POS+MIN_PROBE_EDGE),int(Y_MIN_POS+MIN_PROBE_EDGE));
#endif
#endif
    labFontLeft->setText(temp);

    butFrontRight->clean();
    butFrontRight->setStyle(LV_BTN_STYLE_TGL_PR,platformStyle);
    butFrontRight->setStyle(LV_BTN_STYLE_REL,platformStyle);
    butFrontRight->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
    butFrontRight->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
    butFrontRight->setToggle(true);
    butFrontRight->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
    LVLabel * labFrontRight = new LVLabel(butFrontRight,nullptr);
#ifndef MARLIN_UI_SIM
#if ENABLED(DELTA)
    sprintf(temp,templa,int(X_MAX_POS*1.141421/2-MIN_PROBE_EDGE),int(Y_MIN_POS*1.141421/2+MIN_PROBE_EDGE));
#else
    sprintf(temp,templa,int(X_MAX_POS-MIN_PROBE_EDGE),int(Y_MIN_POS+MIN_PROBE_EDGE));
#endif
#endif
    labFrontRight->setText(temp);

    butBackLeft->clean();
    butBackLeft->setStyle(LV_BTN_STYLE_TGL_PR,platformStyle);
    butBackLeft->setStyle(LV_BTN_STYLE_REL,platformStyle);
    butBackLeft->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
    butBackLeft->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
    butBackLeft->setToggle(true);
    butBackLeft->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
    LVLabel * labBackLeft = new LVLabel(butBackLeft,nullptr);
#ifndef MARLIN_UI_SIM
#if ENABLED(DELTA)
    sprintf(temp,templa,int(X_MIN_POS*1.141421/2+MIN_PROBE_EDGE),int(Y_MAX_POS*1.141421/2-MIN_PROBE_EDGE));
#else
    sprintf(temp,templa,int(X_MIN_POS+MIN_PROBE_EDGE),int(Y_MAX_POS-MIN_PROBE_EDGE));
#endif
#endif
    labBackLeft->setText(temp);

    butBackRight->clean();
    butBackRight->setStyle(LV_BTN_STYLE_TGL_PR,platformStyle);
    butBackRight->setStyle(LV_BTN_STYLE_REL,platformStyle);
    butBackRight->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
    butBackRight->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
    butBackRight->setToggle(true);
    butBackRight->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
    LVLabel * labBackRight = new LVLabel(butBackRight,nullptr);
#ifndef MARLIN_UI_SIM
#if ENABLED(DELTA)
    sprintf(temp,templa,int(X_MAX_POS*1.141421/2-MIN_PROBE_EDGE),int(Y_MAX_POS*1.141421/2-MIN_PROBE_EDGE));
#else
    sprintf(temp,templa,int(X_MAX_POS-MIN_PROBE_EDGE),int(Y_MAX_POS-MIN_PROBE_EDGE));
#endif
#endif
    labBackRight->setText(temp);

    //位置按钮
    posFrontLeft  ->setToggle(true);
    posFrontRight ->setToggle(true);
    posBackLeft   ->setToggle(true);
    posBackRight  ->setToggle(true);

    posFrontLeft  ->setClick(true);
    posFrontRight ->setClick(true);
    posBackLeft   ->setClick(true);
    posBackRight  ->setClick(true);

    posFrontLeft  ->setState(LV_BTN_STATE_TGL_PR);
    posFrontRight ->setState(LV_BTN_STATE_TGL_PR);
    posBackLeft   ->setState(LV_BTN_STATE_TGL_PR);
    posBackRight  ->setState(LV_BTN_STATE_TGL_PR);
}

void LevelingScreen::automaticGui()
{
    //初始化自动模式界面

    m_mode = automaticLeveling;

    LVButton * butLeveling = butFrontLeft;
    LVButton * butEnable   = butFrontRight;
    LVButton * butZOffset  = butBackLeft;
    LVButton * butSave     = butBackRight;

    posFrontLeft  ->setToggle(false);
    posFrontRight ->setToggle(false);
    posBackLeft   ->setToggle(false);
    posBackRight  ->setToggle(false);

    posFrontLeft  ->setClick(false);
    posFrontRight ->setClick(false);
    posBackLeft   ->setClick(false);
    posBackRight  ->setClick(false);

    posFrontLeft  ->setState(LV_BTN_STATE_REL);
    posFrontRight ->setState(LV_BTN_STATE_REL);
    posBackLeft   ->setState(LV_BTN_STATE_REL);
    posBackRight  ->setState(LV_BTN_STATE_REL);


    butLeveling->clean();
    butLeveling->setStyle(LV_BTN_STYLE_PR,butPressStyle);
    butLeveling->setToggle(false);
    butLeveling->setState(LV_BTN_STATE_REL);
    butLeveling->setAction([&](struct _lv_obj_t * obj)->lv_res_t
    {

    	static const char * levelingbuts[] = {"No","Yes",""};
    	showMessageBox("Detect Z-Offset before leveling.",levelingbuts,detectAnsLevelingMesgBox);
    },LV_BTN_ACTION_CLICK);
    LVLabel * labLeveling = new LVLabel(butLeveling,nullptr);
    labLeveling->setText("Auto leveling");

    butEnable->clean();
    butEnable->setStyle(LV_BTN_STYLE_PR,butPressStyle);
    butEnable->setToggle(false);
    butEnable->setState(LV_BTN_STATE_REL);
    butEnable->setAction([&](struct _lv_obj_t * obj)->lv_res_t
    {
        #ifndef MARLIN_UI_SIM
#if HAS_LEVELING
        ExtUI::setLevelingActive(!ExtUI::getLevelingActive());
        showBubble(ExtUI::getLevelingActive()?"Auto Leveling: Enable" : "Auto Leveling: Disable");
#endif
        #endif
    },LV_BTN_ACTION_CLICK);
    LVLabel * labEnable = new LVLabel(butEnable,nullptr);
    labEnable->setRecolor(true);

    butZOffset->clean();
    butZOffset->setStyle(LV_BTN_STYLE_PR,butPressStyle);
    butZOffset->setToggle(false);
    butZOffset->setState(LV_BTN_STATE_REL);
    butZOffset->setAction([&](struct _lv_obj_t * obj)->lv_res_t
    {
            //TODO:设置高度差值
            NumberImputScreen * numImput = MarlinUi::getInstance()->numberImputScreen();
            numImput->setTitle("Set Z-Offset");
            numImput->setMin(-10);
            numImput->setMax(+10);
#if HAS_LEVELING
            numImput->setValue(ExtUI::getProbeZOffset());
#endif

            //设置回调函数
            numImput->setNumInputFunc([](float value,const bool ok)
            {
                LevelingScreen * levelingScreen = MarlinUi::getInstance()->getLevelingScreen();
                if(ok)
                {
#if HAS_LEVELING
                    ExtUI::setProbeZOffset(value);
#endif
                }
                levelingScreen->show();
            });

            numImput->show();

            return LV_RES_INV;
    },LV_BTN_ACTION_CLICK);
    LVLabel * labZOffset = new LVLabel(butZOffset,nullptr);
    labZOffset->setRecolor(true);


    butSave->clean();
    butSave->setStyle(LV_BTN_STYLE_PR,butPressStyle);
    butSave->setToggle(false);
    butSave->setState(LV_BTN_STATE_REL);
    butSave->setAction([&](struct _lv_obj_t * obj)->lv_res_t
    {
#ifndef MARLIN_UI_SIM
        ExtUI::injectCommands_P("M500\n");
#endif
        showBubble("Leveling Mesh Saved");
    },LV_BTN_ACTION_CLICK);
    LVLabel * labSave = new LVLabel(butSave,nullptr);
    labSave->setText("Save Mesh");

    if(!m_LevelingSynchTask)
        m_LevelingSynchTask = new ScreenTask(this);
    m_LevelingSynchTask->setPeriod(250);
    m_LevelingSynchTask->setTaskFunc([=](){
        char temp[40];

        sprintf(temp,"States: #%s#",
                #ifndef MARLIN_UI_SIM
#if HAS_LEVELING
                ExtUI::getLevelingActive()?"00aeff Enable ":
#endif
                #endif
                    "414345 Disable ");
        labEnable->setText(temp);
#if HAS_LEVELING
        sprintf(temp,"Z-Offset:#00aeff  %.3f #",ExtUI::getProbeZOffset());
        labZOffset->setText(temp);
#endif
    });
    m_LevelingSynchTask->startAndRun();

}

LevelingScreen::LevelingScreen()
    : m_mode(manualLeveling)
{
#ifndef MARLIN_UI_SIM
#if HAS_LEVELING
    if(ExtUI::getLevelingActive())
    	m_mode=automaticLeveling ;
#endif
#endif
}

void LevelingScreen::onLangChanged()
{
}

void LevelingScreen::onThemeChanged()
{
}

bool LevelingScreen::initScreen()
{
    //初始化挤出界面

    const int16_t screenWidth = width();
    const int16_t screenHeight = height();
    const int16_t screendpi = dpi();

#if SCREEN_SIZE == 28
    const int16_t safeMargin = 6;
    const int16_t spacing = 6;
    const int16_t titleBarHeight = 32;
    const int16_t stateBarHeight = 26;

    const int16_t platformWidth = 190;
    const int16_t platformHeight = 190;

    const int16_t posButSpacing = 6;
    const int16_t posButWidth = 110;
    const int16_t posButHeight = 43;

    const int16_t fontSize = 16;
    const int16_t iconSize = 24;
#elif SCREEN_SIZE == 35
    const int16_t safeMargin = 7;
    const int16_t spacing = 7;
    const int16_t titleBarHeight = 38;
    const int16_t stateBarHeight = 32;

    const int16_t platformWidth = 260;
    const int16_t platformHeight = 260;

    const int16_t posButSpacing = 6;
    const int16_t posButWidth = 200;
    const int16_t posButHeight = (platformHeight-posButSpacing*3)/4;


    const int16_t fontSize = 20;
    const int16_t iconSize = 28;
#endif

    LVObject * reference = nullptr; //布局参考对象

    {
        //标题栏
        LVObject * titleBar = new LVObject(this,nullptr);
        titleBar->setStyle(THEME_STYLE_GET(Theme_Screen_TitleBar));
        titleBar->setSize(screenWidth,titleBarHeight);
        titleBar->align(LV_ALIGN_IN_TOP_LEFT);
        reference = titleBar;

        //标题返回按钮
        LVButton * butBack = new LVButton(titleBar,nullptr);
        butBack->setSize(titleBarHeight * 1.5f,titleBarHeight);
        butBack->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butBack->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butBack->align(LV_ALIGN_IN_LEFT_MID,safeMargin,0);
        butBack->setAction(LV_BTN_ACTION_CLICK,onButBackMenuClicked);
        LVImage * imgBack = new LVImage(butBack,nullptr);
        imgBack->setSrc(&back_24);

        //标题
        LVLabel* labTitle = new LVLabel(titleBar,nullptr);
        labTitle->setText("Leveling");
        labTitle->align(butBack,LV_ALIGN_OUT_RIGHT_MID);

        //设置按钮
        LVButton * butSetting = new LVButton(titleBar,nullptr);
        butSetting->setSize(titleBarHeight,titleBarHeight);
        butSetting->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butSetting->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butSetting->align(LV_ALIGN_IN_RIGHT_MID,-safeMargin,0);
        //butSetting->setAction(LV_BTN_ACTION_CLICK,onButSettingClicked);
//        LVImage * imgSetting = new LVImage(butSetting,nullptr);
//        imgSetting->setSrc(&setting2_24);
//        imgSetting->setStyle(THEME_STYLE_GET(Theme_screen_Cyan));
        //NOTE: 屏蔽

        //运动界面按钮
        LVButton * butMotion = new LVButton(titleBar,nullptr);
        butMotion->setSize(titleBarHeight,titleBarHeight);
        butMotion->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butMotion->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butMotion->align(butSetting,LV_ALIGN_OUT_LEFT_TOP,-spacing,0);\
        butMotion->setAction(std::bind(&LevelingScreen::onButMotionClicked,this,_1),LV_BTN_ACTION_CLICK);
        LVImage * imgLeveling = new LVImage(butMotion,nullptr);
        imgLeveling->setSrc(&move_24);
        imgLeveling->setStyle(THEME_STYLE_GET(Theme_screen_Cyan));

        static lv_style_t bg_style;
        static lv_style_t indic_style;
        static lv_style_t knob_on_style;
        static lv_style_t knob_off_style;
        lv_style_copy(&bg_style, &lv_style_pretty);
        bg_style.body.radius = LV_RADIUS_CIRCLE;

        lv_style_copy(&indic_style, &lv_style_pretty_color);
        indic_style.body.radius = LV_RADIUS_CIRCLE;
        indic_style.body.main_color = LV_COLOR_HEX(0x9fc8ef);
        indic_style.body.grad_color = LV_COLOR_HEX(0x9fc8ef);
        indic_style.body.padding.hor = 0;
        indic_style.body.padding.ver = 0;

        lv_style_copy(&knob_off_style, &lv_style_pretty);
        knob_off_style.body.radius = LV_RADIUS_CIRCLE;
        knob_off_style.body.shadow.width = 4;
        knob_off_style.body.shadow.type = LV_SHADOW_BOTTOM;

        lv_style_copy(&knob_on_style, THEME_STYLE_GET(Theme_Screen_ButtonBlue));
        knob_on_style.body.radius = LV_RADIUS_CIRCLE;
        knob_on_style.body.shadow.width = 4;
        knob_on_style.body.shadow.type = LV_SHADOW_BOTTOM;

        //模式切换
//        LVSwitch * switchLevelingMode = new LVSwitch(titleBar,nullptr);
//        switchLevelingMode->setStyle(LV_SW_STYLE_BG, &bg_style);
//        switchLevelingMode->setStyle(LV_SW_STYLE_INDIC, &indic_style);
//        switchLevelingMode->setStyle(LV_SW_STYLE_KNOB_ON, &knob_on_style);
//        switchLevelingMode->setStyle(LV_SW_STYLE_KNOB_OFF, &knob_off_style);
//        switchLevelingMode->setSize(titleBarHeight*1.5f,titleBarHeight*0.8f);
//        switchLevelingMode->align(LV_ALIGN_CENTER);
//        m_mode == automaticLeveling ? switchLevelingMode->on() : switchLevelingMode->off();
//        switchLevelingMode->setAction(onSwitchLevelingModeClicked);
//        LVLabel * labManual = new LVLabel(titleBar,nullptr);
//        labManual->setText("手动");
//        labManual->setClick(true);
//        labManual->align(switchLevelingMode,LV_ALIGN_OUT_LEFT_MID,-spacing);
//        LVLabel * labAutomatic = new LVLabel(titleBar,nullptr);
//        labAutomatic->setText("自动");
//        labAutomatic->align(switchLevelingMode,LV_ALIGN_OUT_RIGHT_MID,spacing);

#if HAS_LEVELING
        LVButton * switchLevelingMode = new LVButton(titleBar,nullptr);
        switchLevelingMode->setToggle(true);
        switchLevelingMode->setSize(titleBarHeight*1.5f,titleBarHeight*0.8f);
        switchLevelingMode->align(LV_ALIGN_CENTER);
        m_mode == automaticLeveling ? switchLevelingMode->setChecked(true) : switchLevelingMode->setChecked(false);
        switchLevelingMode->setAction(onSwitchLevelingModeClicked,LV_BTN_ACTION_CLICK);
        LVLabel * labManual = new LVLabel(titleBar,nullptr);
        labManual->setText("ML");
        labManual->setClick(true);
        labManual->align(switchLevelingMode,LV_ALIGN_OUT_LEFT_MID,-spacing);
        LVLabel * labAutomatic = new LVLabel(titleBar,nullptr);
        labAutomatic->setText("AL");
        labAutomatic->align(switchLevelingMode,LV_ALIGN_OUT_RIGHT_MID,spacing);
#endif
    }

    {
        //功能区域

        LVObject * butArea = new LVObject(this,nullptr);
        butArea->align(LV_ALIGN_IN_TOP_LEFT,0,titleBarHeight);
        butArea->setSize(screenWidth,screenHeight - titleBarHeight);
        butArea->setStyle(THEME_STYLE_GET(Theme_screen_ButtonArea));

        platformStyle = &lv_style_plain;
        platformStyle->body.main_color = LV_COLOR_HEX(0x141e2e);
        platformStyle->body.grad_color = LV_COLOR_HEX(0x141e2e);
        platformStyle->body.border.width = 0;
        platformStyle->text.color = LV_COLOR_WHITE;

        posButSelectedStyle = &lv_style_plain;
        posButSelectedStyle->body.main_color = LV_COLOR_HEX(0x00aeff);
        posButSelectedStyle->body.grad_color = LV_COLOR_HEX(0x00aeff);
        posButSelectedStyle->body.border.width = 0;
        posButSelectedStyle->text.color = LV_COLOR_WHITE;
        posButSelectedStyle->body.border.width = 4;
        posButSelectedStyle->body.border.color = LV_COLOR_HEX(0Xe9492c);

        posButNormalStyle = &lv_style_plain;
        posButNormalStyle->body.main_color = LV_COLOR_WHITE;
        posButNormalStyle->body.grad_color = LV_COLOR_WHITE;
        posButNormalStyle->body.border.width = 4;
        posButNormalStyle->text.color = LV_COLOR_HEX(0x141e2e);

        butPressStyle = lv_style_btn_pr;
        butPressStyle->body.main_color = LV_COLOR_HEX(0x141e2e);
        butPressStyle->body.grad_color = LV_COLOR_HEX(0x141e2e);
        butPressStyle->body.radius = 0;
        butPressStyle->body.border.width = 4;
        butPressStyle->text.color = LV_COLOR_HEX(0xffffff);
        butPressStyle->body.border.color = LV_COLOR_HEX(0Xe9492c);
        butPressStyle->image.color = LV_COLOR_WHITE;
        butPressStyle->image.intense = LV_OPA_100;

        platform = new LVObject(butArea,nullptr);
        platform->setSize(platformWidth,platformHeight);
        platform->setStyle(platformStyle);
        platform->align(LV_ALIGN_IN_LEFT_MID,safeMargin);

        posFrontLeft = new LVButton(platform,nullptr);
        posFrontLeft->setSize(platformWidth/10,platformHeight/10);
        posFrontLeft->align(LV_ALIGN_IN_BOTTOM_LEFT,platformWidth/10,-platformHeight/10);
        posFrontLeft->setToggle(true);
        posFrontLeft->setChecked(false);
        posFrontLeft->setStyle(LV_BTN_STYLE_TGL_PR,posButNormalStyle);
        posFrontLeft->setStyle(LV_BTN_STYLE_REL,posButNormalStyle);
        posFrontLeft->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
        posFrontLeft->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
        posFrontLeft->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);

        posFrontRight = new LVButton(platform,posFrontLeft);
        posFrontRight->align(LV_ALIGN_IN_BOTTOM_RIGHT,-platformWidth/10,-platformHeight/10);
        posFrontRight->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
        posBackLeft = new LVButton(platform,posFrontLeft);
        posBackLeft->align(LV_ALIGN_IN_TOP_LEFT,platformWidth/10,platformHeight/10);
        posBackLeft->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);
        posBackRight = new LVButton(platform,posFrontLeft);
        posBackRight->align(LV_ALIGN_IN_TOP_RIGHT,-platformWidth/10,platformHeight/10);
        posBackRight->setAction(std::bind(&LevelingScreen::onPosButClicked,this,_1),LV_BTN_ACTION_CLICK);


        butFrontLeft = new LVButton(butArea,nullptr);
        butFrontLeft->setStyle(LV_BTN_STYLE_TGL_PR,platformStyle);
        butFrontLeft->setStyle(LV_BTN_STYLE_REL,platformStyle);
        butFrontLeft->setStyle(LV_BTN_STYLE_TGL_REL,posButSelectedStyle);
        butFrontLeft->setStyle(LV_BTN_STYLE_PR,posButSelectedStyle);
        butFrontLeft->setSize(posButWidth,posButHeight);
        butFrontLeft->align(platform,LV_ALIGN_OUT_RIGHT_TOP,safeMargin);


        butFrontRight = new LVButton(butArea,butFrontLeft);
        butFrontRight->align(butFrontLeft,LV_ALIGN_OUT_BOTTOM_MID,0,posButSpacing);


        butBackLeft = new LVButton(butArea,butFrontLeft);
        butBackLeft->align(butFrontRight,LV_ALIGN_OUT_BOTTOM_MID,0,posButSpacing);


        butBackRight = new LVButton(butArea,butFrontLeft);
        butBackRight->align(butBackLeft,LV_ALIGN_OUT_BOTTOM_MID,0,posButSpacing);

#if HAS_LEVELING
        //根据模式初始化界面按钮
        m_mode==automaticLeveling ? automaticGui() :
#endif
        		manualGui();

    }

    return true;
}


void LevelingScreen::afterCleanScreen()
{
    //重置为空指针
    m_LevelingSynchTask = nullptr;
}
