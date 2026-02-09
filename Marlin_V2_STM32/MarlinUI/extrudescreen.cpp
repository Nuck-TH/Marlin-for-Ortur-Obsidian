#include "extrudescreen.h"
#include "marlinui.h"
#include "resources.h"
#include "multilang.h"
#include "theme.h"
#include "screentask.h"
#include <lvgl>
#include <ui_api.h>
#include "core/lvslot.hpp"

#ifndef MARLIN_UI_SIM
#include "src/MarlinCore.h"
#endif

using std::placeholders::_1;

#ifndef EXTRUDE_MINTEMP
#define EXTRUDE_MINTEMP 170
#endif

bool ExtrudeScreen::s_nozzleNeedpreheat = false;
uint32_t ExtrudeScreen::s_extrudeMinTemp = EXTRUDE_MINTEMP + 10;

lv_res_t closeUnloadMesgBox(lv_obj_t * btnm, const char *txt)
{
    if(!strcmp(txt,"Stop"))
    {
        #ifndef MARLIN_UI_SIM
    	quickstop_stepper();//停止所有电机转动
    	if(ExtrudeScreen::s_nozzleNeedpreheat)
    		ExtUI::setTargetTemp_celsius(0,ExtUI::E0);
    	Screen::showBubble("Unload filament done.");
        #endif
    }
    //lv_obj_set_hidden(btnm,true);
    Screen::messageBoxHide();
    return LV_RES_OK;
}

lv_res_t closeLoadMesgBox(lv_obj_t * btnm, const char *txt)
{
    if(!strcmp(txt,"Stop"))
    {
        #ifndef MARLIN_UI_SIM
    	quickstop_stepper();//停止所有电机转动
    	if(ExtrudeScreen::s_nozzleNeedpreheat)
    		ExtUI::setTargetTemp_celsius(0,ExtUI::E0);
    	Screen::showBubble("Load filament done.");
        #endif
    }
    //lv_obj_set_hidden(btnm,true);
    Screen::messageBoxHide();
    return LV_RES_OK;
}

//选择运动距离
lv_res_t ExtrudeScreen::onButMMClicked (struct _lv_obj_t * obj)
{
    LVButton * but = static_cast<LVButton*>(lv_obj_get_free_ptr(obj));

    if(but&&m_selectHit&&m_but01mm&&m_but1mm&&m_but10mm&&m_but50mm)
    {
        //互斥选中状态
        m_but01mm->setChecked(but == m_but01mm);
        m_but1mm->setChecked(but == m_but1mm);
        m_but10mm->setChecked(but == m_but10mm);
        m_but50mm->setChecked(but == m_but50mm);

        //更新提示位置
        m_selectHit->align(but,LV_ALIGN_IN_TOP_MID);

        //记录当前选中的单位
        storeSelectUnit(but);
    }

    return LV_RES_OK;
}


lv_res_t ExtrudeScreen::onButMoveClicked (struct _lv_obj_t * obj)
{
#ifndef MARLIN_UI_SIM
    if(ExtUI::isMoving())
    {
        //提示正在移动中
        showBubble("System is moving, busy!",500);
    }

    if(!ExtUI::canMove(ExtUI::E0))
    {
        showBubble("E can not move",500);
    }
    else
    {
        LVButton * but = static_cast<LVButton*>(lv_obj_get_free_ptr(obj));
        //点击
        if(but == m_butENeg)
        {
            LV_LOG_INFO("-E Clicked ");
            ExtUI::setFeedrate_mm_s(fastSpeed());
            ExtUI::setAxisPosition_mm(ExtUI::getAxisPosition_mm(ExtUI::E0) - m_unit ,ExtUI::E0);
        }

        if(but == m_butEPos)
        {
            LV_LOG_INFO("+E Clicked ");
            ExtUI::setFeedrate_mm_s(fastSpeed());
            ExtUI::setAxisPosition_mm(ExtUI::getAxisPosition_mm(ExtUI::E0) + m_unit ,ExtUI::E0);
        }
    }
#endif

    return LV_RES_OK;
}


void ExtrudeScreen::setButtonUnit(LVButton *but, LVLabel *lab, float unit)
{
    //保存单位到按钮中
    uint32_t freenum;
    memcpy(&freenum,&unit,sizeof(float));
    but->setFreeNumber(freenum);

    //更新按钮单位值
    char tempStr [16];
    sprintf(tempStr,"%smm",ftos(unit));
    lab->setText(tempStr);
}

float ExtrudeScreen::getButtonUnit(LVButton *but)
{
    float unit;
    uint32_t freenum = but->getFreeNumber();
    memcpy(&unit,&freenum,sizeof(float));
    return unit;
}

void ExtrudeScreen::storeSelectUnit(LVButton *but)
{
    m_unit = getButtonUnit(but);
}

void ExtrudeScreen::restoreSelectUnit()
{
    m_but01mm->setChecked(m_unit == getButtonUnit(m_but01mm));
    m_but1mm->setChecked(m_unit == getButtonUnit(m_but1mm));
    m_but10mm->setChecked(m_unit == getButtonUnit(m_but10mm));
    m_but50mm->setChecked(m_unit == getButtonUnit(m_but50mm));

    LVButton * but = nullptr;
    if(m_but01mm->checked()) but = m_but01mm;
    else if(m_but1mm->checked()) but = m_but1mm;
    else if(m_but10mm->checked()) but = m_but10mm;
    else if(m_but50mm->checked()) but = m_but50mm;

    if(but == nullptr)
    {
        but = m_but01mm;
        m_unit = getButtonUnit(m_but01mm);
    }

    m_selectHit->align(but,LV_ALIGN_IN_TOP_MID);
}

float ExtrudeScreen::getUnit() const
{
    return m_unit;
}

void ExtrudeScreen::setUnit(float unit)
{
    m_unit = unit;
}

float ExtrudeScreen::fastSpeed() const
{
    return m_fastSpeed;
}

void ExtrudeScreen::setFastSpeed(float fastSpeed)
{
    m_fastSpeed = fastSpeed;
}

float ExtrudeScreen::slowSpeed() const
{
    return m_slowSpeed;
}

void ExtrudeScreen::setSlowSpeed(float slowSpeed)
{
    m_slowSpeed = slowSpeed;
}

ExtrudeScreen::ExtrudeScreen()
{
    //设置按钮默认单位
    m_butUnits[0] = 0.1f;
    m_butUnits[1] = 1.0f;
    m_butUnits[2] = 10.0f;
    m_butUnits[3] = 50.0f;

    m_unit = 1.0f;

    m_fastSpeed = 3.0*60.0f; //!< 快速度
    m_slowSpeed = 1.5*60.0f; //!< 慢速度
}

bool ExtrudeScreen::initScreen()
{

    //初始化挤出界面

    const int16_t screenWidth = width();
    const int16_t screenHeight = height();
    const int16_t screendpi = dpi();

#if SCREEN_SIZE ==28
    const int16_t safeMargin = 6;
    const int16_t spacing = 6;
    const int16_t titleBarHeight = 32;
    const int16_t stateBarHeight = 26;

    const int16_t butMMWidth = 54;
    const int16_t butMMHeight = 36;

    const int16_t butMoveWidth = 80;
    const int16_t butMoveHeight = 20;

    const int16_t butAreaMargin = 10;

    const int16_t butLoadSize = 75;

    const int16_t arcWidrh = 20;
    const int16_t arcSize = 160;

    const int16_t labPosWidth = 80;

    const int16_t fontSize = 16;
    const int16_t iconSize = 24;
#elif SCREEN_SIZE ==35
    const int16_t safeMargin = 7;
    const int16_t spacing = 7;
    const int16_t titleBarHeight = 38;
    const int16_t stateBarHeight = 32;

    const int16_t butMMWidth = 80;
    const int16_t butMMHeight = 50;

    const int16_t butMoveWidth = 140;
    const int16_t butMoveHeight = 26;

    const int16_t butAreaMargin = 16;

    const int16_t butLoadSize = 100;

    const int16_t arcWidrh = 28;
    const int16_t arcSize = 230;

    const int16_t labPosWidth = 100;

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
        butBack->setAction(LV_BTN_ACTION_CLICK,onButBackHomeClicked);
        LVImage * imgBack = new LVImage(butBack,nullptr);
        imgBack->setSrc(&back_24);

        //标题
        LVLabel* labTitle = new LVLabel(titleBar,nullptr);
        labTitle->setText(Lang_ExtrudeScreen_LabTitle);
        labTitle->align(butBack,LV_ALIGN_OUT_RIGHT_MID);

        //设置按钮
        LVButton * butSetting = new LVButton(titleBar,nullptr);
        butSetting->setSize(titleBarHeight,titleBarHeight);
        butSetting->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butSetting->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonBack));
        butSetting->align(LV_ALIGN_IN_RIGHT_MID,-safeMargin,0);
        //butHistory->setAction(LV_BTN_ACTION_CLICK,onButBackHomeClicked);
//        LVImage * imgSetting = new LVImage(butSetting,nullptr);
//        imgSetting->setSrc(&setting2_24);
//        imgSetting->setStyle(THEME_STYLE_GET(Theme_screen_Cyan));
        //NOTE: 屏蔽

        //温度
        LVButton * butTemp = new LVButton(titleBar,butSetting);
        butTemp->setSize(titleBarHeight,titleBarHeight);
        butTemp->align(butSetting,LV_ALIGN_OUT_LEFT_TOP,-spacing,0);
        butTemp->setAction([](struct _lv_obj_t *)->lv_res_t{
            MarlinUi::getInstance()->showTemperatureScreen();
        },LV_BTN_ACTION_CLICK);
        LVImage * imgTemp = new LVImage(butTemp,nullptr);
        imgTemp->setSrc(&temp_24);
        imgTemp->setStyle(THEME_STYLE_GET(Theme_screen_Blue));
    }

    {
        //功能区域

        LVObject * butArea = new LVObject(this,nullptr);
        butArea->align(LV_ALIGN_IN_TOP_LEFT,0,titleBarHeight);
        butArea->setSize(screenWidth,screenHeight - titleBarHeight - stateBarHeight);
        butArea->setStyle(THEME_STYLE_GET(Theme_screen_ButtonArea));


        styleDisBut = (THEME_STYLE_GET(Theme_screen_Cyan));
        styleDisBut->body.empty = true;
        styleDisBut->body.border.width = 1;

        styleDisButSelect = (THEME_STYLE_GET(Theme_screen_Cyan));
        styleDisButSelect->text.color = LV_COLOR_WHITE;

        styleHit = (THEME_STYLE_GET(Theme_screen_Cyan));
        styleHit->body.empty = true;

        //选中标识
        m_selectHit = new LVObject(butArea,nullptr);
        m_selectHit->setSize(right_8_14.header.w + butMMWidth + left_8_14.header.w+spacing,butMMHeight);
        m_selectHit->setStyle(styleHit);
        LVImage * imgRightHit = new LVImage(m_selectHit,nullptr);
        imgRightHit->setSrc(&right_8_14);
        imgRightHit->setStyle(THEME_STYLE_GET(Theme_screen_Cyan));
        imgRightHit->align(LV_ALIGN_IN_LEFT_MID,0,-imgRightHit->getWidth()/2);
        LVImage * imgLeftHit = new LVImage(m_selectHit,nullptr);
        imgLeftHit->setSrc(&left_8_14);
        imgLeftHit->setStyle(THEME_STYLE_GET(Theme_screen_Cyan));
        imgLeftHit->align(LV_ALIGN_IN_RIGHT_MID,0,-imgLeftHit->getWidth()/2);

        //速度按钮
        m_but01mm = new LVButton(butArea,nullptr);
        m_but01mm->setSize(butMMWidth,butMMHeight);
        m_but01mm->setToggle(true);
        m_but01mm->setStyle(LV_BTN_STYLE_TGL_PR,styleDisBut);
        m_but01mm->setStyle(LV_BTN_STYLE_REL,styleDisBut);
        m_but01mm->setStyle(LV_BTN_STYLE_TGL_REL,styleDisButSelect);
        m_but01mm->setStyle(LV_BTN_STYLE_PR,styleDisButSelect);
        m_but01mm->align(LV_ALIGN_IN_TOP_LEFT,safeMargin+right_8_14.header.w+spacing/2,butAreaMargin);
        m_but01mm->setAction(std::bind(&ExtrudeScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab01mm = new LVLabel(m_but01mm,nullptr);
        m_lab01mm->setText("0.1mm");
        m_lab01mm->setAlign(LV_LABEL_ALIGN_CENTER);
        //布局提示
        m_selectHit->align(m_but01mm,LV_ALIGN_IN_TOP_MID);

        m_but1mm  = new LVButton(butArea,m_but01mm);
        m_but1mm->align(m_but01mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but1mm->setAction(std::bind(&ExtrudeScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab1mm = new LVLabel(m_but1mm,m_lab01mm);
        m_lab1mm->setText("1mm");

        m_but10mm = new LVButton(butArea,m_but01mm);
        m_but10mm->align(m_but1mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but10mm->setAction(std::bind(&ExtrudeScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab10mm = new LVLabel(m_but10mm,m_lab01mm);
        m_lab10mm->setText("10mm");

        m_but50mm = new LVButton(butArea,m_but01mm);
        m_but50mm->align(m_but10mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but50mm->setAction(std::bind(&ExtrudeScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab50mm = new LVLabel(m_but50mm,m_lab01mm);
        m_lab50mm->setText("50mm");


//        styleArcRed = THEME_STYLE_GET(Theme_screen_Red);
//        styleArcRed->line.width = arcWidrh;

        styleButTransp = &lv_style_plain;
        styleButTransp->body.empty = true; //按钮全透明
        styleButTransp->body.border.width = 0;
        styleButTransp->image.color = LV_COLOR_WHITE;
        styleButTransp->image.intense = LV_OPA_100;

        //显示圆弧图像
        LVImage * arcENeg = new LVImage(butArea,nullptr);
        arcENeg->setSrc(&eNegArc_108_54);
        arcENeg->align(LV_ALIGN_CENTER,0,-60);
        arcENeg->setStyle(THEME_STYLE_GET(Theme_screen_Red));

        LVImage * arcEPos = new LVImage(butArea,arcENeg);
        arcEPos->setSrc(&ePosArc_108_54);
        arcEPos->align(LV_ALIGN_CENTER,0,60);

        LVImage * imgExtrude = new LVImage(butArea,nullptr);
        imgExtrude->setSrc(&extrude_24);
        imgExtrude->align(LV_ALIGN_CENTER);

        //实际的运动按钮
        m_butENeg = new LVButton(butArea,nullptr);
        m_butENeg->setSize(arcENeg->getWidth(),arcENeg->getHeight());
        m_butENeg->setStyle(LV_BTN_STYLE_PR,styleButTransp);
        m_butENeg->setStyle(LV_BTN_STYLE_REL,styleButTransp);
        m_butENeg->align(arcENeg,LV_ALIGN_CENTER,0,-5);
        m_butENeg->setAction(std::bind(&ExtrudeScreen::onButMoveClicked,this,_1),LV_BTN_ACTION_CLICK);
        LVImage * imgENegF = new LVImage(m_butENeg,nullptr);
        imgENegF->setSrc(&upCornor_20_10);

        LVLabel * labENeg = new LVLabel(butArea,nullptr);
        labENeg->setText("-E");
        labENeg->align(m_butENeg,LV_ALIGN_OUT_BOTTOM_MID,0,spacing/2);
        labENeg->setStyle(THEME_STYLE_GET(Theme_screen_Red));

        m_butEPos = new LVButton(butArea,m_butENeg);
        m_butEPos->setSize(arcEPos->getWidth(),arcEPos->getHeight());
        m_butEPos->align(arcEPos,LV_ALIGN_CENTER,0,5);
        m_butEPos->setAction(std::bind(&ExtrudeScreen::onButMoveClicked,this,_1),LV_BTN_ACTION_CLICK);
        LVImage * imgEPosF = new LVImage(m_butEPos,nullptr);
        imgEPosF->setSrc(&downCornor_20_10);

        LVLabel * labEPos = new LVLabel(butArea,nullptr);
        labEPos->setText("+E");
        labEPos->align(m_butEPos,LV_ALIGN_OUT_TOP_MID,0,-spacing/2);
        labEPos->setStyle(THEME_STYLE_GET(Theme_screen_Red));

        LVButton * butUnload = new LVButton(butArea,nullptr);
        butUnload->setSize(butLoadSize,butLoadSize);
        butUnload->align(LV_ALIGN_IN_TOP_RIGHT,-spacing*2,spacing);
        butUnload->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonPr));
        butUnload->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonRel));
        butUnload->setAction([this](struct _lv_obj_t * obj)->lv_res_t{
            //耗材卸载
#ifndef MARLIN_UI_SIM

#if ENABLED(PREVENT_COLD_EXTRUSION)
        	char tempCmd0[MAX_CMD_SIZE+1];
        	char tempCmd1[MAX_CMD_SIZE+1];
        	char tempCmd2[MAX_CMD_SIZE+1];
        	char tempCmd3[MAX_CMD_SIZE+1];

        	int32_t extrudeTemp = s_extrudeMinTemp; //挤出温度
        	int32_t originalTargetTemp = ExtUI::getTargetTemp_celsius(ExtUI::E0); //原本的目标温度
        	//目标温度小于最小挤出温度
        	s_nozzleNeedpreheat = ( originalTargetTemp < s_extrudeMinTemp );
        	extrudeTemp = s_nozzleNeedpreheat ? s_extrudeMinTemp : originalTargetTemp;
        	//现在的温度小于挤出温度
        	s_nozzleNeedpreheat = s_nozzleNeedpreheat || ( ExtUI::getActualTemp_celsius(ExtUI::E0) < (s_extrudeMinTemp - TEMP_HYSTERESIS));
        	if(s_nozzleNeedpreheat)
        	{
        		//显示加热提示
        		showBubble("Waiting for nozzle preheating.",30000);
        		//预热命令
        		sprintf(tempCmd1,"M109 N T0 S%d\n",extrudeTemp);
        		sprintf(tempCmd2,"M104 N T0 S%d\n",originalTargetTemp);
        	}

        	sprintf(tempCmd3,"M300S2040P100\nG92 E0\nG1 E%d F%d\nG4\n",-(EXTRUDE_MAXLENGTH),FILAMENT_CHANGE_UNLOAD_FEEDRATE*60);

        	sprintf(tempCmd0,"%s%s%s",//先加热,后退料
        			s_nozzleNeedpreheat ? tempCmd1 : "",
					//"M702 T0 U" STRINGIFY(EXTRUDE_MAXLENGTH) " Z0\n",
        			tempCmd3,
					s_nozzleNeedpreheat?tempCmd2:"");
            ExtUI::injectCommands(tempCmd0);
#else
            ExtUI::injectCommands_P("M702 T0 U" STRINGIFY(EXTRUDE_MAXLENGTH) " Z0\n");
#endif

#endif
            //显示停止提示
            static const char * unloadPowerbuts[] = {"Stop",""};
            showMessageBox("Click to stop unloading.",unloadPowerbuts,closeUnloadMesgBox);

        },LV_BTN_ACTION_CLICK);
        LVImage * imgUnload = new LVImage(butUnload,nullptr);
        imgUnload->setSrc(&loadFilament_24);
        LVLabel * labUnload = new LVLabel(butUnload,nullptr);
        labUnload->setText("Unload");

        LVButton * butLoad = new LVButton(butArea,nullptr);
        butLoad->setSize(butLoadSize,butLoadSize);
        butLoad->align(LV_ALIGN_IN_BOTTOM_RIGHT,-spacing*2,-spacing);
        butLoad->setStyle(LV_BTN_STYLE_PR,THEME_STYLE_GET(Theme_Screen_ButtonPr));
        butLoad->setStyle(LV_BTN_STYLE_REL,THEME_STYLE_GET(Theme_Screen_ButtonRel));
        butLoad->setAction([this](struct _lv_obj_t * obj)->lv_res_t{
            //耗材加载
#ifndef MARLIN_UI_SIM
#if ENABLED(PREVENT_COLD_EXTRUSION)
        	char tempCmd0[MAX_CMD_SIZE+1];
			char tempCmd1[MAX_CMD_SIZE+1];
			char tempCmd2[MAX_CMD_SIZE+1];
			char tempCmd3[MAX_CMD_SIZE+1];

			int32_t extrudeTemp = s_extrudeMinTemp; //挤出温度
			int32_t originalTargetTemp = ExtUI::getTargetTemp_celsius(ExtUI::E0); //原本的目标温度
			//目标温度小于最小挤出温度
			s_nozzleNeedpreheat = ( originalTargetTemp < s_extrudeMinTemp );
			extrudeTemp = s_nozzleNeedpreheat ? s_extrudeMinTemp : originalTargetTemp;
			//现在的温度小于挤出温度
			s_nozzleNeedpreheat = s_nozzleNeedpreheat || ( ExtUI::getActualTemp_celsius(ExtUI::E0) < (s_extrudeMinTemp - TEMP_HYSTERESIS));
			if(s_nozzleNeedpreheat)
			{
				//显示加热提示
				showBubble("Waiting for nozzle preheating.",30000);
				//预热命令
				sprintf(tempCmd1,"M109 N T0 S%d\n",extrudeTemp);
				sprintf(tempCmd2,"M104 N T0 S%d\n",originalTargetTemp);
			}

			sprintf(tempCmd3,"M300S2040P100\nG92 E0\nG1 E%d F%d\nG4\n",(EXTRUDE_MAXLENGTH),FILAMENT_CHANGE_FAST_LOAD_FEEDRATE*60);

			sprintf(tempCmd0,"%s%s%s",//先加热,后进料
					s_nozzleNeedpreheat ? tempCmd1 : "",
					//"M701 T0 L" STRINGIFY(EXTRUDE_MAXLENGTH) " Z0\n",
					tempCmd3,
					s_nozzleNeedpreheat?tempCmd2:"");
			ExtUI::injectCommands(tempCmd0);
#else
            ExtUI::injectCommands_P("M701 T0 L" STRINGIFY(EXTRUDE_MAXLENGTH) " Z0\n");
#endif
#endif
            //显示停止提示
			static const char * loadPowerbuts[] = {"Stop",""};
			showMessageBox("Click to stop loading",loadPowerbuts,closeLoadMesgBox);
        },LV_BTN_ACTION_CLICK);
        LVImage * imgLoad = new LVImage(butLoad,nullptr);
        imgLoad->setSrc(&loadFilament_24);
        LVLabel * labLoad = new LVLabel(butLoad,nullptr);
        labLoad->setText("Load");

    }

    {
        //状态栏
        LVObject * stateBar = new LVObject(this,nullptr);
        stateBar->setSize(screenWidth,stateBarHeight);
        stateBar->align(LV_ALIGN_IN_BOTTOM_LEFT,0,0);
        //状态栏样式
        stateBar->setStyle(THEME_STYLE_GET(Theme_Screen_StateBar));

        //状态栏信息
        LVLabel * stateMesg = new LVLabel(stateBar,nullptr);
        stateMesg->align(LV_ALIGN_IN_LEFT_MID,safeMargin,0);
        stateMesg->setText(Lang_ExtrudeScreen_MesgHit); //"Connected!"
        stateMesg->align(LV_ALIGN_IN_LEFT_MID,safeMargin,0);

        //喷嘴温度
        m_labHeatend = new LVLabel(stateBar,nullptr);
        m_labHeatend->setText("999");
        m_labHeatend->align(LV_ALIGN_IN_RIGHT_MID,-safeMargin,0);
        m_labHeatend->setValue(
            #ifndef MARLIN_UI_SIM
                    ExtUI::getActualTemp_celsius(ExtUI::E0)
            #else
                    25
            #endif
                    );

        //喷嘴温度图标
        m_imgHeatend = new LVImage(stateBar,nullptr);
        m_imgHeatend->setSrc(&heatend_20_12);
        m_imgHeatend->align(m_labHeatend,LV_ALIGN_OUT_LEFT_MID,-spacing,0);

        m_labEPos = new LVLabel(stateBar,nullptr);
        m_labEPos->setText("E: 0");
        m_labEPos->setWidth(labPosWidth);
        m_labEPos->align(m_imgHeatend,LV_ALIGN_IN_LEFT_MID,-labPosWidth,0);

    }

    //初始化温度查询任务
    m_queryTask = new ScreenTask(this,1000);//任务启停由屏幕显隐控制
    m_queryTask->setTaskFunc([=](){
#ifndef MARLIN_UI_SIM
        //更新热床/喷嘴温度
        m_labHeatend->setValue(ExtUI::getActualTemp_celsius(ExtUI::E0));
        //更新图标颜色
        if(ExtUI::getTargetTemp_celsius(ExtUI::E0) > 5)
            m_imgHeatend->setStyle(THEME_STYLE_GET(Theme_screen_Red));
        else
            m_imgHeatend->setStyle(nullptr); //白色

        char tempStr[16];
        //查询运动轴位置
        sprintf(tempStr,"E: %s",ftos(ExtUI::getAxisPosition_mm(ExtUI::E0)) );
        m_labEPos->setText(tempStr);
#endif

    });
    m_queryTask->startAndRun();

    LV_LOG_INFO(__FUNCTION__);

    return true;

}

void ExtrudeScreen::onLangChanged()
{
}

void ExtrudeScreen::onThemeChanged()
{
}



bool ExtrudeScreen::beforeShow()
{
    bool wasInites = isInited();
    bool ret = Screen::beforeShow();
    if(ret)
    {
        //恢复按钮单位
        setButtonUnit(m_but01mm,m_lab01mm,m_butUnits[0]);
        setButtonUnit(m_but1mm ,m_lab1mm ,m_butUnits[1]);
        setButtonUnit(m_but10mm,m_lab10mm,m_butUnits[2]);
        setButtonUnit(m_but50mm,m_lab50mm,m_butUnits[3]);

        restoreSelectUnit();
    }

    return ret;
}

void ExtrudeScreen::beforeCleanScreen()
{
    //保存按钮的设定单位
    m_butUnits[0] = getButtonUnit(m_but01mm);
    m_butUnits[1] = getButtonUnit(m_but1mm);
    m_butUnits[2] = getButtonUnit(m_but10mm);
    m_butUnits[3] = getButtonUnit(m_but50mm);
}


void ExtrudeScreen::afterCleanScreen()
{
    m_selectHit = nullptr;

    m_but01mm = nullptr;
    m_but1mm = nullptr;
    m_but10mm = nullptr;
    m_but50mm = nullptr;

    m_lab01mm = nullptr;
    m_lab1mm = nullptr;
    m_lab10mm = nullptr;
    m_lab50mm = nullptr;

    m_butENeg = nullptr;
    m_butEPos = nullptr;

    m_imgHeatend = nullptr;
    m_labHeatend = nullptr;
    m_labEPos = nullptr;
}
