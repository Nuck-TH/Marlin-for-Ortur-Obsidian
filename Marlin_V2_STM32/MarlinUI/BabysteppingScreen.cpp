#include "BabysteppingScreen.h"
#include "marlinui.h"
#include "resources.h"
#include "multilang.h"
#include "theme.h"
#include "screentask.h"
#include <lvgl>
#include <ui_api.h>
#include "core/lvslot.hpp"


//BUG: 10mm移动时会引发步进数溢出错误

using std::placeholders::_1;

float BabysteppingScreen::getUnit() const
{
    return m_unit;
}

void BabysteppingScreen::setUnit(float unit)
{
    m_unit = unit;
}

BabysteppingScreen::BabysteppingScreen()
{
    //设置按钮默认单位
    m_butUnits[0] = 0.01f;
    m_butUnits[1] = 0.1f;
    m_butUnits[2] = 1.0f;
    m_butUnits[3] = 10.0f;

    m_unit = 0.1f;
}

lv_res_t BabysteppingScreen::onButMMClicked(_lv_obj_t *obj)
{
    LVButton * but = static_cast<LVButton*>(lv_obj_get_free_ptr(obj));

    if(but&&m_selectHit&&m_but001mm&&m_but01mm&&m_but1mm&&m_but10mm)
    {
        //互斥选中状态
        m_but001mm->setChecked(but == m_but001mm);
        m_but01mm->setChecked(but == m_but01mm);
        m_but1mm->setChecked(but == m_but1mm);
        m_but10mm->setChecked(but == m_but10mm);


        //更新提示位置
        m_selectHit->align(but,LV_ALIGN_IN_TOP_MID);

        //记录当前选中的单位
        storeSelectUnit(but);
    }

    return LV_RES_OK;
}

void BabysteppingScreen::setButtonUnit(LVButton *but, LVLabel *lab, float unit)
{
    //保存单位到按钮中
    uint32_t freenum;
    memcpy(&freenum,&unit,sizeof(float));
    but->setFreeNumber(freenum);

    //更新按钮单位值
    char tempStr [16];
    sprintf(tempStr,"%smm",ftos(unit,2));
    lab->setText(tempStr);
}

float BabysteppingScreen::getButtonUnit(LVButton *but)
{
    float unit;
    uint32_t freenum = but->getFreeNumber();
    memcpy(&unit,&freenum,sizeof(float));
    return unit;
}

void BabysteppingScreen::storeSelectUnit(LVButton *but)
{
    m_unit = getButtonUnit(but);
}

void BabysteppingScreen::restoreSelectUnit()
{
    m_but001mm->setChecked(m_unit == getButtonUnit(m_but001mm));
    m_but01mm->setChecked(m_unit == getButtonUnit(m_but01mm));
    m_but1mm->setChecked(m_unit == getButtonUnit(m_but1mm));
    m_but10mm->setChecked(m_unit == getButtonUnit(m_but10mm));


    LVButton * but = nullptr;
    if(m_but001mm->checked()) but = m_but001mm;
    else if(m_but01mm->checked()) but = m_but01mm;
    else if(m_but1mm->checked()) but = m_but1mm;
    else if(m_but10mm->checked()) but = m_but10mm;

    if(but == nullptr)
    {
        but = m_but01mm;
        m_unit = getButtonUnit(m_but01mm);
    }

    m_selectHit->align(but,LV_ALIGN_IN_TOP_MID);
}


bool BabysteppingScreen::initScreen()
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

    const int16_t butMMWidth = 65;
    const int16_t butMMHeight = 36;

    const int16_t butMoveWidth = 100;
    const int16_t butMoveHeight = 60;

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
        butBack->setAction([](lv_obj_t * obj)->lv_res_t {
            MarlinUi::getInstance()->showPrintingScreen();
        }
        ,LV_BTN_ACTION_CLICK);
        LVImage * imgBack = new LVImage(butBack,nullptr);
        imgBack->setSrc(&back_24);

        //标题
        LVLabel* labTitle = new LVLabel(titleBar,nullptr);
        labTitle->setText("Babystepping");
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
        m_but001mm = new LVButton(butArea,nullptr);
        m_but001mm->setSize(butMMWidth,butMMHeight);
        m_but001mm->setToggle(true);
        m_but001mm->setStyle(LV_BTN_STYLE_TGL_PR,styleDisBut);
        m_but001mm->setStyle(LV_BTN_STYLE_REL,styleDisBut);
        m_but001mm->setStyle(LV_BTN_STYLE_TGL_REL,styleDisButSelect);
        m_but001mm->setStyle(LV_BTN_STYLE_PR,styleDisButSelect);
        m_but001mm->align(LV_ALIGN_IN_TOP_LEFT,safeMargin+right_8_14.header.w+spacing/2,butAreaMargin);
        m_but001mm->setAction(std::bind(&BabysteppingScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab001mm = new LVLabel(m_but001mm,nullptr);
        m_lab001mm->setText("0.01mm");
        m_lab001mm->setAlign(LV_LABEL_ALIGN_CENTER);
        //布局提示
        m_selectHit->align(m_but001mm,LV_ALIGN_IN_TOP_MID);

        m_but01mm = new LVButton(butArea,m_but001mm);
        m_but01mm->align(m_but001mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but01mm->setAction(std::bind(&BabysteppingScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab01mm = new LVLabel(m_but01mm,m_lab001mm);
        m_lab01mm->setText("0.1mm");

        m_but1mm  = new LVButton(butArea,m_but001mm);
        m_but1mm->align(m_but01mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but1mm->setAction(std::bind(&BabysteppingScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab1mm = new LVLabel(m_but1mm,m_lab001mm);
        m_lab1mm->setText("1mm");

        m_but10mm = new LVButton(butArea,m_but001mm);
        m_but10mm->align(m_but1mm,LV_ALIGN_OUT_BOTTOM_LEFT,0,spacing);
        m_but10mm->setAction(std::bind(&BabysteppingScreen::onButMMClicked,this,_1),LV_BTN_ACTION_PR);
        m_lab10mm = new LVLabel(m_but10mm,m_lab001mm);
        m_lab10mm->setText("10mm");

        //图示
        LVImage * imgNozzle = new LVImage(butArea,nullptr);
        imgNozzle->setStyle(THEME_STYLE_GET(Theme_screen_Yellow));
        imgNozzle->setSrc(&nozzle_64_90);
        imgNozzle->align(LV_ALIGN_IN_TOP_MID,safeMargin*2+butMMWidth/2,spacing*3);

        LVObject * imgPlatform = new LVObject(butArea,nullptr);
        imgPlatform->setSize(imgNozzle->getWidth()+40,10);
        imgPlatform->setStyle(THEME_STYLE_GET(Theme_screen_Red));
        imgPlatform->align(imgNozzle,LV_ALIGN_OUT_BOTTOM_MID);

        LVButton * butUp = new LVButton(butArea,nullptr);
        butUp->setSize(butMoveWidth,butMoveHeight);
        butUp->align(LV_ALIGN_IN_BOTTOM_LEFT,safeMargin*3+butMMWidth+imgRightHit->getWidth()*2,-spacing*2);
        butUp->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butUp->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butUp->setAction([imgNozzle,this](struct _lv_obj_t * obj)->lv_res_t
        {
            lv_coord_t yPos = imgNozzle->getY();
            imgNozzle->setY(yPos-1);
#ifndef MARLIN_UI_SIM
            ExtUI::babystepAxis_steps(ExtUI::mmToWholeSteps(m_unit,ExtUI::Z),ExtUI::Z);
#endif

        },LV_BTN_ACTION_CLICK);
        LVImage * imgUp = new LVImage(butUp,nullptr);
        imgUp->setSrc(&moveUp_32);
        imgUp->align(LV_ALIGN_CENTER);

        LVButton * butDown = new LVButton(butArea,nullptr);
        butDown->setSize(butMoveWidth,butMoveHeight);
        butDown->align(butUp,LV_ALIGN_OUT_RIGHT_MID,safeMargin*2);
        butDown->setStyle(LV_BTN_STYLE_PR,styleButPr);
        butDown->setStyle(LV_BTN_STYLE_REL,styleButRel);
        butDown->setAction([imgNozzle,this](struct _lv_obj_t * obj)->lv_res_t
        {
            lv_coord_t yPos = imgNozzle->getY();
            imgNozzle->setY(yPos+1);
#ifndef MARLIN_UI_SIM
            ExtUI::babystepAxis_steps(ExtUI::mmToWholeSteps(-m_unit,ExtUI::Z),ExtUI::Z);
#endif

        },LV_BTN_ACTION_CLICK);
        LVImage * imgDown = new LVImage(butDown,nullptr);
        imgDown->setSrc(&moveDown_32);
        imgDown->align(LV_ALIGN_CENTER);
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
        stateMesg->setText("Babystep the Z axis (mm)");
        stateMesg->align(LV_ALIGN_IN_LEFT_MID,safeMargin,0);
    }

    return true;
}

bool BabysteppingScreen::beforeShow()
{
    bool wasInites = isInited();
    bool ret = Screen::beforeShow();
    if(ret)
    {
        //恢复按钮单位
        setButtonUnit(m_but001mm,m_lab001mm,m_butUnits[0]);
        setButtonUnit(m_but01mm,m_lab01mm,m_butUnits[1]);
        setButtonUnit(m_but1mm ,m_lab1mm ,m_butUnits[2]);
        setButtonUnit(m_but10mm,m_lab10mm,m_butUnits[3]);

        restoreSelectUnit();
    }

    return ret;
}

void BabysteppingScreen::beforeCleanScreen()
{
    //保存按钮的设定单位
    m_butUnits[0] = getButtonUnit(m_but001mm);
    m_butUnits[1] = getButtonUnit(m_but01mm);
    m_butUnits[2] = getButtonUnit(m_but1mm );
    m_butUnits[3] = getButtonUnit(m_but10mm);
}
