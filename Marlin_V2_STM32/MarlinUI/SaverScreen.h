#ifndef SAVERSCREEN_H
#define SAVERSCREEN_H

#include <core/lvstyle.hpp>
#include <screen.h>
#include <screentask.h>

#ifndef SCREEN_SAVER_TIME
	#define SCREEN_SAVER_TIME (5*60*1000)
#endif

/**
 * @brief 屏保界面,当打印机长时间未操作后,就触发屏保显示
 */
class SaverScreen : public Screen
{
    LV_OBJECT

private:
    LVLabel * m_labBrandName = nullptr;
    LVStyle styleBrand;
    LVStyle styleButton;
    ScreenTask * m_relocationTask = nullptr;

public:
    SaverScreen();

    // Screen interface
protected:
    virtual bool initScreen() override;
    virtual void afterShow() override;
    virtual void afterHide() override;
};

#endif // SAVERSCREEN_H
