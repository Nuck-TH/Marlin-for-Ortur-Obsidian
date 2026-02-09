#ifndef LEVELINGSCREEN_H
#define LEVELINGSCREEN_H

#include "core/lvstyle.hpp"
#include "screen.h"
#include "screentask.h"

class LVButton;

/**
 * @brief 限位开关检查界面
 * 除了检查限位开关,也可以检查断料开关
 * 调平探针等
 *
 */
class LevelingScreen : public Screen
{
    friend lv_res_t onSwitchLevelingModeClicked(struct _lv_obj_t * obj);

public:
    enum LevelingMode
    {
        manualLeveling,   //!< 手动模式
        automaticLeveling, //! 自动模式

    };

protected:
    LVStyle platformStyle;
    LVStyle posButSelectedStyle;
    LVStyle posButNormalStyle;
    LVStyle butPressStyle;

    LVObject * platform = nullptr;

    LVButton * posFrontLeft  = nullptr;
    LVButton * posFrontRight = nullptr;
    LVButton * posBackLeft   = nullptr;
    LVButton * posBackRight  = nullptr;

    LVButton * butFrontLeft  = nullptr;
    LVButton * butFrontRight = nullptr;
    LVButton * butBackLeft   = nullptr;
    LVButton * butBackRight  = nullptr;

    LevelingMode m_mode; //!< 调平模式

    ScreenTask *m_LevelingSynchTask = nullptr; //!< 调平状态同步任务

public:
    LevelingScreen();

    LVStyle m_activeStyle;
    LVStyle m_inactiveStyle;

    lv_res_t onPosButClicked(lv_obj_t * obj);
    lv_res_t onButMotionClicked(lv_obj_t * obj);

    float getProbeZOffset();
    void setProbeZOffset(float value);

    // Screen interface
protected:
    virtual void onLangChanged() override;
    virtual void onThemeChanged() override;
    virtual bool initScreen() override;

    void manualGui();
    void automaticGui();

    virtual void afterCleanScreen() override;
};

#endif // LEVELINGSCREEN_H
