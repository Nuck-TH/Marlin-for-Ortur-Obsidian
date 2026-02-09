#include "menuscreen.h"
#include "marlinui.h"
#include "resources.h"
#include "multilang.h"
#include "theme.h"
#include "screentask.h"
#include <lvgl>
#include <ui_api.h>
#include "core/lvslot.hpp"
#include "extuiextend.h"


#ifndef MARLIN_UI_SIM
#include "lvgl/lvgl.h"
extern void touch_calibrate(bool force);
#endif


MenuScreen::MenuScreen()
{

}

#if ENABLED(PSU_CONTROL)
lv_res_t closePowerMesgBox(lv_obj_t * btnm, const char *txt)
{
    if(!strcmp(txt,"Yes"))
    {
        #ifndef MARLIN_UI_SIM
        //ExtUI::injectCommands_P("M81 /n");
    	ExtUI::forcePowerOff();
        #endif
        Screen::showBubble("Power Off");
    }
    //lv_obj_set_hidden(btnm,true);
    Screen::messageBoxHide();
    return LV_RES_OK;
}
#endif

bool MenuScreen::initScreen()
{
    //初始化界面

    /*
     * 实现菜单工具界面

    ==============================================
    +++XXXXXXX++++++++++++++++++++++++++++++++++++
    ++++++++++++++++++++++++++++++++++++++++++++++
    =                                            =
    =   0000000   1111111   222222222222222222   =
    =   0000000   1111111   222222222222222222   =
    =   0000000   1111111   222222222222222222   =
    =                                            =
    =   3333333   4444444   5555555   66666666   =
    =   3333333   4444444   5555555   66666666   =
    =   3333333   4444444   5555555   66666666   =
    =                                            =
    =   77777777777777777   888888888888888888   =
    =   77777777777777777   888888888888888888   =
    =                                            =
    ==============================================

    */

    const int16_t screenWidth = width();
    const int16_t screenHeight = height();
    const int16_t screendpi = dpi();

    #if SCREEN_SIZE ==28
    const int16_t safeMargin = 6;
    const int16_t spacing = 4;
    const int16_t titleBarHeight = 32;

    const int16_t butWidth = 74;
    const int16_t butHeight = 74;
    const int16_t but2Height = 44;

    const int16_t fontSize = 16;
    const int16_t iconSize = 24;
    #elif SCREEN_SIZE ==35
    const int16_t safeMargin = 7;
    const int16_t spacing = 7;
    const int16_t titleBarHeight = 38;

    const int16_t butWidth = 111;
    const int16_t butHeight = 100;
    const int16_t but2Height = 55;

    const int16_t fontSize = 20;
    const int16_t iconSize = 28;
    #endif


    LVObject * reference = nullptr; //布局参考对象

    {
        //标题栏
        LVObject * titleBar = new LVObject(this,nullptr);
        titleBar->setStyle(THEME_STYLE_GET(Theme_Screen_TitleBar));
        titleBar->setSize(screenWidth,titleBarHeight);
        titleBar->align(LV_ALIGN_IN_TOP_LEFT,0,0);
        reference = titleBar;

        //标题返回按钮
        //标题返回按钮
        LVButton * butBack = new LVButton(titleBar,nullptr);
        butBack->setSize(titleBarHeight * 1.5f,titleBarHeight);
        butBack->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butBack->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butBack->align(LV_ALIGN_IN_LEFT_MID,safeMargin,0);
        butBack->setAction(LV_BTN_ACTION_CLICK,onButBackHomeClicked);
        LVImage * imgBack = new LVImage(butBack,nullptr);
        imgBack->setSrc(&back_24);

        //标题
        labTitle = new LVLabel(titleBar,nullptr);
        labTitle->setText(Lang_MenuScreen_ButTitle);
        labTitle->align(butBack,LV_ALIGN_OUT_RIGHT_MID,0,0);

        //其他功能按钮

    }



    //按钮区域样式
    static LVStyle styleButArea(&lv_style_plain);
    styleButArea->body.radius = 0;
    styleButArea->body.main_color = LV_COLOR_MAKE(0x00,0x00,0x00); //TODO: 更改按钮区域颜色
    styleButArea->body.grad_color = LV_COLOR_MAKE(0x00,0x00,0x00);
    styleButArea->text.color = LV_COLOR_WHITE;
    styleButArea->body.border.width = 0;

    //按钮样式
    static LVStyle styleButRel(&lv_style_btn_rel);
    styleButRel->body.main_color = LV_COLOR_MAKE(0x1d,0x21,0x26);
    styleButRel->body.grad_color = LV_COLOR_MAKE(0x1d,0x21,0x26);
    styleButRel->body.radius = 0;
    styleButRel->text.color = LV_COLOR_WHITE;
    styleButRel->body.border.width = 0;

    static LVStyle styleButPr(styleButRel);
    styleButPr->body.border.color = LV_COLOR_MAKE(0x2d,0x32,0x38);
    styleButPr->body.border.width = 5;

    //按钮区域
    //TODO: 可以去掉这个对象,节省内存
    LVObject * butArea = new LVObject(this,nullptr);
    butArea->setSize(screenWidth,screenHeight - titleBarHeight);
    butArea->align(reference,LV_ALIGN_OUT_BOTTOM_LEFT);
    butArea->setStyle(styleButArea);

    //工具按钮////////////

    {
        //调平
        LVButton * butLeveling = new LVButton(butArea,nullptr);
        butLeveling->setSize(butWidth,butHeight);
        butLeveling->align(LV_ALIGN_IN_TOP_LEFT,safeMargin,spacing);
        butLeveling->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butLeveling->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butLeveling->setAction([](struct _lv_obj_t * obj)->lv_res_t
        {
            MarlinUi::getInstance()->showLevelingScreen();
        },LV_BTN_ACTION_CLICK);
        LVImage * imgLeveling = new LVImage(butLeveling,nullptr);
        imgLeveling->setSrc(&levelling_24);
        imgLeveling->align(LV_ALIGN_CENTER);
        labLeveling = new LVLabel(butLeveling,nullptr);
        labLeveling->setText(Lang_MenuScreen_ButLeveling);//"Leveling"
        labLeveling->align(butLeveling,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butLeveling;
    }

#if ENABLED(POWER_LOSS_RECOVERY) || defined(MARLIN_UI_SIM)
    {
         //断电续打
        LVButton * butPLR = new LVButton(butArea,nullptr);
        butPLR->setSize(butWidth,butHeight);
        butPLR->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butPLR->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butPLR->setStyle(LV_BTN_STYLE_REL,styleButRel);
#ifndef MARLIN_UI_SIM
        butPLR->setAction([this](struct _lv_obj_t * obj)->lv_res_t
        {
            bool plrEnable = ExtUI::getPowerLossRecoveryEnabled();
            ExtUI::setPowerLossRecoveryEnabled(!plrEnable);
            plrEnable = ExtUI::getPowerLossRecoveryEnabled();
            Screen::showBubble(plrEnable ? "Power Loss Recovery On":"Power Loss Recovery Off");
            labPLR->setText(ExtUI::getPowerLossRecoveryEnabled()?"PLR On":"PLR Off");
            imgPLR->setStyle(ExtUI::getPowerLossRecoveryEnabled()?(THEME_STYLE_GET(Theme_screen_Blue)):nullptr);
            imgPLR->setFreeNumber(ExtUI::getPowerLossRecoveryEnabled()?1:0);
            ExtUI::injectCommands_P("M500");//保存设置
            return LV_RES_OK;
        },LV_BTN_ACTION_CLICK);
#endif
        imgPLR = new LVImage(butPLR,nullptr);
        imgPLR->setSrc(&powerloss_24);
        imgPLR->align(LV_ALIGN_CENTER);
        labPLR = new LVLabel(butPLR,nullptr);
        labPLR->setText(
#ifndef MARLIN_UI_SIM
                    ExtUI::getPowerLossRecoveryEnabled()
#else
                    true
#endif
                    ?"PLR On":"PLR Off");
        imgPLR->setStyle(
            #ifndef MARLIN_UI_SIM
                    ExtUI::getPowerLossRecoveryEnabled()
            #else
                                true
            #endif
                    ?(THEME_STYLE_GET(Theme_screen_Blue)):nullptr);
#ifndef MARLIN_UI_SIM
        imgPLR->setFreeNumber(ExtUI::getPowerLossRecoveryEnabled()?1:0);
#endif
        labPLR->align(imgPLR,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butPLR;
     }
#endif

//    {
//         //Gcode
//         LVButton * butGCode = new LVButton(butArea,nullptr);
//         butGCode->setSize(butWidth,butHeight);
//         butGCode->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
//         butGCode->setStyle(LV_BTN_STYLE_PR,styleButPr);
//         butGCode->setStyle(LV_BTN_STYLE_REL,styleButRel);
//         LVImage * imgGCode = new LVImage(butGCode,nullptr);
//         imgGCode->setSrc(&cmd_24);
//         imgGCode->align(LV_ALIGN_CENTER);
//         labGcode = new LVLabel(butGCode,nullptr);
//         labGcode->setText(Lang_MenuScreen_ButGCode); //"GCode"
//         labGcode->align(imgGCode,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
//         reference = butGCode;
//     }

//    {
//        //自定义
//        LVButton * butCustom = new LVButton(butArea,nullptr);
//        butCustom->setSize(butWidth*2+spacing,butHeight);
//        butCustom->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
//        butCustom->setStyle(LV_BTN_STYLE_PR,styleButPr);
//        butCustom->setStyle(LV_BTN_STYLE_REL,styleButRel);
//        LVImage * imgCustom = new LVImage(butCustom,nullptr);
//        imgCustom->setSrc(&custom_24);
//        imgCustom->align(LV_ALIGN_CENTER);
//        labCustom = new LVLabel(butCustom,nullptr);
//        labCustom->setText(Lang_MenuScreen_ButCustom);//"Custom"
//        labCustom->align(imgCustom,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
//        reference = butCustom;
//    }

	{
		//恢复工厂设置
        LVButton * butReset = new LVButton(butArea,nullptr);
        butReset->setSize(butWidth*2+spacing,butHeight);
        butReset->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butReset->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butReset->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butReset->setAction([](struct _lv_obj_t * obj)->lv_res_t
        {
            #ifndef MARLIN_UI_SIM
            ExtUI::injectCommands_P("M502\nM500");//恢复默认设置
            #endif

        },LV_BTN_ACTION_CLICK);
        LVImage * imgReset = new LVImage(butReset,nullptr);
        imgReset->setSrc(&reset_24);
        imgReset->align(LV_ALIGN_CENTER);
        labReset = new LVLabel(butReset,nullptr);
        labReset->setText("Factory Reset");
        labReset->align(imgReset,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butReset;
	}


    {
        //检测诊断
        LVButton * butCheck = new LVButton(butArea,nullptr);
        butCheck->setSize(butWidth,butHeight);
        butCheck->align(LV_ALIGN_IN_TOP_LEFT,safeMargin,spacing+butHeight+spacing);
        butCheck->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butCheck->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butCheck->setAction([](struct _lv_obj_t * obj)->lv_res_t
        {
            MarlinUi::getInstance()->showCheckScreen();
        },LV_BTN_ACTION_CLICK);
        LVImage * imgCheck = new LVImage(butCheck,nullptr);
        imgCheck->setSrc(&check_24);
        imgCheck->align(LV_ALIGN_CENTER);
        labCheck = new LVLabel(butCheck,nullptr);
        labCheck->setText("Diagnose");//"Check"
        labCheck->align(imgCheck,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butCheck;
    }

#if HAS_FILAMENT_SENSOR || defined(MARLIN_UI_SIM)
    {
        //断料检测
        LVButton * butFRS = new LVButton(butArea,nullptr);
        butFRS->setSize(butWidth,butHeight);
        butFRS->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butFRS->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butFRS->setStyle(LV_BTN_STYLE_REL,styleButRel);
#ifndef MARLIN_UI_SIM
        butFRS->setAction([this](struct _lv_obj_t * obj)->lv_res_t
        {
            bool frsEnable = ExtUI::getFilamentRunoutEnabled();
            ExtUI::setFilamentRunoutEnabled(!frsEnable);
            frsEnable = ExtUI::getFilamentRunoutEnabled();
            Screen::showBubble(frsEnable ? "Filament Runout Sensor On":"Filament Runout Sensor Off");
            labFRS->setText(ExtUI::getFilamentRunoutEnabled()?"FRS On":"FRS Off");
            imgFRS->setStyle(ExtUI::getFilamentRunoutEnabled()?(THEME_STYLE_GET(Theme_screen_Cyan)):nullptr);
            imgFRS->setFreeNumber(ExtUI::getFilamentRunoutEnabled()?1:0);
            ExtUI::injectCommands_P("M500");//保存设置
            return LV_RES_OK;
        },LV_BTN_ACTION_CLICK);
#endif
        imgFRS = new LVImage(butFRS,nullptr);
        imgFRS->setSrc(&frs_24);
        imgFRS->align(LV_ALIGN_CENTER);
        labFRS = new LVLabel(butFRS,nullptr);
        labFRS->setText(
            #ifndef MARLIN_UI_SIM
                    ExtUI::getFilamentRunoutEnabled()
            #else
                    true
            #endif
                    ?"FRS On":"FRS Off");
        imgFRS->setStyle(
            #ifndef MARLIN_UI_SIM
                    ExtUI::getFilamentRunoutEnabled()
            #else
                    true
            #endif
                    ?(THEME_STYLE_GET(Theme_screen_Cyan)):nullptr);
#ifndef MARLIN_UI_SIM
        imgFRS->setFreeNumber(ExtUI::getFilamentRunoutEnabled()?1:0);
#endif
        labFRS->align(imgFRS,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butFRS;
    }
#endif

//    {
//        //设置
//        LVButton * butSetting = new LVButton(butArea,nullptr);
//        butSetting->setSize(butWidth,butHeight);
//        butSetting->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
//        butSetting->setStyle(LV_BTN_STYLE_PR,styleButPr);
//        butSetting->setStyle(LV_BTN_STYLE_REL,styleButRel);
//        LVImage * imgSetting = new LVImage(butSetting,nullptr);
//        imgSetting->setSrc(&setting_24);
//        imgSetting->align(LV_ALIGN_CENTER);
//        labSetting = new LVLabel(butSetting,nullptr);
//        labSetting->setText(Lang_MenuScreen_ButSetting);//"Setting"
//        labSetting->align(imgSetting,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
//        reference = butSetting;
//    }

//    {
//        //WiFi
//        LVButton * butWifi = new LVButton(butArea,nullptr);
//        butWifi->setSize(butWidth,butHeight);
//        butWifi->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
//        butWifi->setStyle(LV_BTN_STYLE_PR,styleButPr);
//        butWifi->setStyle(LV_BTN_STYLE_REL,styleButRel);
//        LVImage * imgWifi = new LVImage(butWifi,nullptr);
//        imgWifi->setSrc(&wifi_24);
//        imgWifi->align(LV_ALIGN_CENTER);
//        labLight = new LVLabel(butWifi,nullptr);
//        labLight->setText("WiFi");//"Connect" Lang_MenuScreen_ButConnect
//        labLight->align(imgWifi,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
//        reference = butWifi;
//    }


#if ENABLED(CASE_LIGHT_ENABLE) || defined(MARLIN_UI_SIM)
    {
        //灯光
        LVButton * butLight = new LVButton(butArea,nullptr);
        butLight->setSize(butWidth,butHeight);
        butLight->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butLight->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butLight->setStyle(LV_BTN_STYLE_REL,styleButRel);
#ifndef MARLIN_UI_SIM
        butLight->setAction([this](struct _lv_obj_t * obj)->lv_res_t
		{
			//关闭照明灯

        	bool caseLight = ExtUI::getCaseLightState();
        	ExtUI::setCaseLightState(caseLight ? false : true);
        	caseLight = ExtUI::getCaseLightState();
			Screen::showBubble(caseLight ? "Light On.":"Light Off.");
			labLight->setText(caseLight ? "LightOn":"LightOff");
			imgLight->setSrc(caseLight ? &light_on_24:&light_off_24);
			imgLight->setStyle(caseLight ? THEME_STYLE_GET(Theme_screen_Yellow):nullptr);
			imgLight->setFreeNumber(caseLight?1:0);
			return LV_RES_OK;
		},LV_BTN_ACTION_CLICK);
#endif
        imgLight = new LVImage(butLight,nullptr);
        imgLight->setSrc(
#ifndef MARLIN_UI_SIM
                    ExtUI::getCaseLightState()
#else
                    true
#endif
                    ?(&light_on_24):(&light_on_24));
        imgLight->align(LV_ALIGN_CENTER);
        labLight = new LVLabel(butLight,nullptr);
        labLight->setText(
#ifndef MARLIN_UI_SIM
                    ExtUI::getCaseLightState()
#else
                    true
#endif
                    ?"LightOn":"LightOff");
        imgLight->setStyle(
#ifndef MARLIN_UI_SIM
                    ExtUI::getCaseLightState()
#else
                    true
#endif
                    ?(THEME_STYLE_GET(Theme_screen_Yellow)):nullptr);
#ifndef MARLIN_UI_SIM
        imgLight->setFreeNumber(ExtUI::getCaseLightState()?1:0);
#endif
        labLight->align(imgLight,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butLight;
    }
#endif

#if  ENABLED(PSU_CONTROL)
    {
        //关机
        LVButton * butShutdown = new LVButton(butArea,nullptr);
        butShutdown->setSize(butWidth,butHeight);
        butShutdown->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butShutdown->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butShutdown->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butShutdown->setAction([](struct _lv_obj_t * obj)->lv_res_t
        {
            //关闭打印机电源
            if(ExtUI::getPowerState())
        	{
        		static const char * closePowerbuts[] = {"Yes","No",""};
        		showMessageBox("Confirm power off?",closePowerbuts,closePowerMesgBox);
        	}
        	else
        	{
				//ExtUI::injectCommands_P("M80 /n");
        		ExtUI::forcePowerOn();
				Screen::showBubble("Power On.");
        	}

            return LV_RES_OK;
        },LV_BTN_ACTION_CLICK);
        imgShutdown = new LVImage(butShutdown,nullptr);
        imgShutdown->setSrc(&shutdown_24);
        imgShutdown->align(LV_ALIGN_CENTER);
        labShutdown = new LVLabel(butShutdown,nullptr);
        labShutdown->setText(ExtUI::getPowerState()?"PowerOn":"PowerOff");//"ShutDown"
        imgShutdown->setStyle(ExtUI::getPowerState()?(THEME_STYLE_GET(Theme_screen_Green)):nullptr);
        imgShutdown->setFreeNumber(ExtUI::getPowerState()?1:0);
        labShutdown->align(imgShutdown,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butShutdown;
    }
#else
    //屏幕校准
    {
        //关机
        LVButton * butTouchCalib = new LVButton(butArea,nullptr);
        butTouchCalib->setSize(butWidth,butHeight);
        butTouchCalib->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butTouchCalib->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butTouchCalib->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butTouchCalib->setAction([](struct _lv_obj_t * obj)->lv_res_t
        {
            //触发屏幕校准
        	touch_calibrate(true);

        	//完全刷新界面
			lv_area_t area;
			area.x1 = 0;
			area.y1 = 0;
			area.x2 = LV_HOR_RES - 1;
			area.y2 = LV_VER_RES - 1;
			lv_inv_area(&area);
			lv_refr_now();

            return LV_RES_OK;
        },LV_BTN_ACTION_CLICK);
        LVImage * imgTouchCalib = new LVImage(butTouchCalib,nullptr);
        imgTouchCalib->setSrc(&custom_24);
        imgTouchCalib->align(LV_ALIGN_CENTER);
        LVLabel * labTouchCalib = new LVLabel(butTouchCalib,nullptr);
        labTouchCalib->setText("Calibration");//"ShutDown"
        labTouchCalib->align(imgTouchCalib,LV_ALIGN_OUT_BOTTOM_MID,0,spacing);
        reference = butTouchCalib;
    }

#endif

    static LVStyle styleBut2Rel(&lv_style_btn_rel);
    styleBut2Rel->body.main_color = LV_COLOR_MAKE(0x17,0x28,0x45);
    styleBut2Rel->body.grad_color = LV_COLOR_MAKE(0x17,0x28,0x45);
    styleBut2Rel->body.radius = 0;
    styleBut2Rel->text.color = LV_COLOR_WHITE;

    static LVStyle styleBut2Pr(styleBut2Rel);
    styleBut2Pr->body.border.color = LV_COLOR_MAKE(0x2d,0x32,0x38);
    styleBut2Pr->body.border.width = 5;


    {
        //固件信息
        LVButton * butFirmware = new LVButton(butArea,nullptr);
        butFirmware->setSize(butWidth+spacing+butWidth,but2Height);
        butFirmware->align(LV_ALIGN_IN_TOP_LEFT,safeMargin,spacing+butHeight+spacing+butHeight+spacing);
        butFirmware->setStyle(LV_BTN_STYLE_PR,styleBut2Pr);
        butFirmware->setStyle(LV_BTN_STYLE_REL,styleBut2Rel);
        butFirmware->setLayout(LV_LAYOUT_OFF);
        labFirmware = new LVLabel(butFirmware,nullptr);
        labFirmware->setText(Lang_MenuScreen_ButFirmware);//"Firmware"
        labFirmware->align(LV_ALIGN_IN_TOP_MID,0,spacing);
        LVLabel * labFirmwareVersion = new LVLabel(butFirmware,nullptr);
        labFirmwareVersion->setText("Marlin " SHORT_BUILD_VERSION);
        labFirmwareVersion->align(labFirmware,LV_ALIGN_OUT_BOTTOM_MID,0,0);
        reference = butFirmware;
    }

    {
        //关于机器
        LVButton * butAbout = new LVButton(butArea,nullptr);
        butAbout->setSize(butWidth+spacing+butWidth,but2Height);
        butAbout->align(reference,LV_ALIGN_OUT_RIGHT_TOP,spacing,0);
        butAbout->setStyle(LV_BTN_STYLE_PR,styleBut2Pr);
        butAbout->setStyle(LV_BTN_STYLE_REL,styleBut2Rel);
        butAbout->setLayout(LV_LAYOUT_OFF);
        labAbout = new LVLabel(butAbout,nullptr);
        labAbout->setText(Lang_MenuScreen_ButAbout);//"About"
        labAbout->align(LV_ALIGN_IN_TOP_MID,0,spacing);
        LVLabel * labVersion = new LVLabel(butAbout,nullptr);
        labVersion->setText(
            #ifndef MARLIN_UI_SIM
                    CUSTOM_MACHINE_NAME
            #else
                    "MACHINE NAME"
            #endif
                    );
        labVersion->align(labAbout,LV_ALIGN_OUT_BOTTOM_MID,0,0);
        reference = butAbout;
    }

    stateSyncTask = new ScreenTask(this);
    stateSyncTask->setTaskFunc([&]()
    {

#if ENABLED(POWER_LOSS_RECOVERY)
    	if(imgPLR->getFreeNumber() != (ExtUI::getPowerLossRecoveryEnabled()?1:0))
    	{
    		labPLR->setText(ExtUI::getPowerLossRecoveryEnabled()?"PLR On":"PLR Off");
    		imgPLR->setStyle(ExtUI::getPowerLossRecoveryEnabled()?(THEME_STYLE_GET(Theme_screen_Blue)):nullptr);
    		imgPLR->setFreeNumber(ExtUI::getPowerLossRecoveryEnabled()?1:0);
    	}

#endif

#if HAS_FILAMENT_SENSOR
    	if(imgFRS->getFreeNumber() != (ExtUI::getFilamentRunoutEnabled()?1:0))
    	{
			labFRS->setText(ExtUI::getFilamentRunoutEnabled()?"FRS On":"FRS Off");
			imgFRS->setStyle(ExtUI::getFilamentRunoutEnabled()?(THEME_STYLE_GET(Theme_screen_Cyan)):nullptr);
			imgFRS->setFreeNumber(ExtUI::getFilamentRunoutEnabled()?1:0);
    	}

#endif

#if ENABLED(PSU_CONTROL)
    	if(imgShutdown->getFreeNumber() != (ExtUI::getPowerState()?1:0))
    	{
    		labShutdown->setText(ExtUI::getPowerState()?"PowerOn":"PowerOff");
			imgShutdown->setStyle(ExtUI::getPowerState()?(THEME_STYLE_GET(Theme_screen_Green)):nullptr);
			imgShutdown->setFreeNumber(ExtUI::getPowerState()?1:0);
    	}
#endif

#if ENABLED(CASE_LIGHT_ENABLE)
        if(imgLight->getFreeNumber() != (ExtUI::getCaseLightState()?1:0) )
        {
			labLight->setText(ExtUI::getCaseLightState() ? "LightOn":"LightOff");
			imgLight->setSrc(ExtUI::getCaseLightState() ? &light_on_24:&light_off_24);
			imgLight->setStyle(ExtUI::getCaseLightState() ? THEME_STYLE_GET(Theme_screen_Yellow):nullptr);
			imgLight->setFreeNumber(ExtUI::getCaseLightState()?1:0);
        }
#endif
    });
    stateSyncTask->startAndRun();

    LV_LOG_INFO(__FUNCTION__);

    return true;

}
