#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include "screen.h"
#include "screentask.h"

class LVLabel;
class LVImage;

/**
 * @brief MenuScreen
 */
class MenuScreen : public Screen
{
    LV_OBJECT
protected:
    LVLabel * labTitle = nullptr;
    LVLabel * labGcode = nullptr;
    LVLabel * labFRS = nullptr;
    LVLabel * labPLR = nullptr;
    LVLabel * labLeveling = nullptr;
    LVLabel * labCustom = nullptr;
    LVLabel * labReset = nullptr;
    LVLabel * labCheck = nullptr;
    LVLabel * labLight = nullptr;
    LVLabel * labShutdown = nullptr;
    LVLabel * labFirmware = nullptr;
    LVLabel * labAbout = nullptr;

    LVImage * imgLight = nullptr;
    LVImage * imgShutdown = nullptr;
    LVImage * imgFRS = nullptr;
    LVImage * imgPLR = nullptr;

    ScreenTask * stateSyncTask = nullptr; //同步一些状态,例如电源状态
public:
    MenuScreen();

    /**
     * @brief 初始化屏幕
     */
    bool initScreen() override;
};



#endif // MENUSCREEN_H
