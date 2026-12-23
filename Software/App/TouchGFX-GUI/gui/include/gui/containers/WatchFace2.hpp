#ifndef WATCHFACE2_HPP
#define WATCHFACE2_HPP

#include <gui_generated/containers/WatchFace2Base.hpp>
#include "../../../../Libs/Header/Components/Shared/FaceData.hpp"
#include "../../../../Libs/Header/Components/Shared/HomeWidget.hpp"

class WatchFace2 : public WatchFace2Base
{
public:
    WatchFace2();
    virtual ~WatchFace2() {}

    virtual void initialize();

    void setTopBarProgress(uint32_t c, uint32_t t);
    void setBotBarProgress(uint32_t c, uint32_t t);

    void setHomeWidget(const HomeWidgetData &widget);

    void setMuteAlerts(bool muted);
    void setTime(uint8_t h, uint8_t m, uint8_t s);
    void setDate(uint8_t m, uint8_t d, uint8_t wd);
    void setClockFormat(WatchSettingsLocal::Clock::Format format);
    void setClockSeconds(bool state);
    void setClockDateOrder(WatchSettingsLocal::Clock::DateOrder order);
    void setBatteryLevel(uint8_t level);
    void setHeartRate(uint32_t bpm);   ///< 0: never measured
    void setFaceData(const FaceData &data);

};

#endif // WATCHFACE2_HPP
