#ifndef BABYSTEPPINGSCREEN_H
#define BABYSTEPPINGSCREEN_H

#include <screen.h>
#include "screentask.h"
#include <core/lvstyle.hpp>

#include "motionunit.h"

class LVButton;
class LVLabel;
class LVImage;

/**
 * @brief 微步调节
 */
class BabysteppingScreen : public Screen
{
    LV_OBJECT
protected:
    float m_unit;   //!< 移动单位
    float m_butUnits[4]; //!< 记录四个按钮的单位

    LVObject * m_selectHit = nullptr;

    LVButton * m_but001mm = nullptr;
    LVButton * m_but01mm = nullptr;
    LVButton * m_but1mm = nullptr;
    LVButton * m_but10mm = nullptr;

    LVLabel * m_lab001mm = nullptr;
    LVLabel * m_lab01mm = nullptr;
    LVLabel * m_lab1mm = nullptr;
    LVLabel * m_lab10mm = nullptr;

    LVStyle styleDisBut;
    LVStyle styleDisButSelect;
    LVStyle styleHit;
//    LVStyle styleArcRed;
    LVStyle styleButTransp;

public:
    BabysteppingScreen();

    // Screen interface
    float getUnit() const;
    void setUnit(float getUnit);

    /**
     * @brief 当单位按钮被点击时
     * @param obj
     * @return
     */
    lv_res_t onButMMClicked (struct _lv_obj_t * obj);

    /**
     * @brief 把单位放置在按钮的自由数中
     * @param but
     * @param unit
     */
    void setButtonUnit(LVButton * but, LVLabel *lab, float unit);

    /**
     * @brief 获取按钮中存储的单位
     * @param but
     * @return
     */
    float getButtonUnit(LVButton * but);

    /**
     * @brief 记录选中的单位
     * @param but
     */
    void storeSelectUnit(LVButton * but);

    /**
     * @brief 恢复选中的单位按钮状态
     */
    void restoreSelectUnit();

protected:
    virtual bool initScreen() override;
    virtual bool beforeShow() override;
    virtual void beforeCleanScreen() override;
};

#endif // BABYSTEPPINGSCREEN_H
