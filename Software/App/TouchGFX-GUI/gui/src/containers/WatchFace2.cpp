#include <gui/containers/WatchFace2.hpp>
#include <gui/model/Model.hpp>

namespace
{

// "--" for a value that is not known.
void print(touchgfx::Unicode::UnicodeChar *buffer, uint16_t size, int value)
{
    if (value == FaceData::kNone) {
        touchgfx::Unicode::snprintf(buffer, size, "--");
    } else {
        touchgfx::Unicode::snprintf(buffer, size, "%d", value);
    }
}

void printTime(touchgfx::Unicode::UnicodeChar *buffer, uint16_t size, int minutes)
{
    if (minutes == FaceData::kNone) {
        touchgfx::Unicode::snprintf(buffer, size, "--");
    } else {
        touchgfx::Unicode::snprintf(buffer, size, "%d:%02d", minutes / 60, minutes % 60);
    }
}

} // namespace

WatchFace2::WatchFace2()
{

}

void WatchFace2::initialize()
{
    WatchFace2Base::initialize();
}

// HomeView calls the next four on every face. This one has no activity bars,
// widget ring or alert icon, so there is nothing to draw.
void WatchFace2::setTopBarProgress(uint32_t, uint32_t)
{
}

void WatchFace2::setBotBarProgress(uint32_t, uint32_t)
{
}

void WatchFace2::setHomeWidget(const HomeWidgetData &)
{
}

void WatchFace2::setMuteAlerts(bool)
{
}

void WatchFace2::setTime(uint8_t h, uint8_t m, uint8_t s)
{
    clock.setTime(h, m, s);
}

void WatchFace2::setClockFormat(WatchSettingsLocal::Clock::Format format)
{
    clock.setFormat(format);
}

void WatchFace2::setClockSeconds(bool state)
{
    clock.setSeconds(state);
}

void WatchFace2::setClockDateOrder(WatchSettingsLocal::Clock::DateOrder order)
{
    clock.setDateOrder(order);
}

void WatchFace2::setDate(uint8_t m, uint8_t d, uint8_t wd)
{
    clock.setDate(m, d, wd);
}

void WatchFace2::setBatteryLevel(uint8_t level)
{
    Unicode::snprintf(batteryTextBuffer, BATTERYTEXT_SIZE, "%u", level);
    batteryText.invalidate();
}

void WatchFace2::setHeartRate(uint32_t bpm)
{
    if (bpm == 0) {
        Unicode::snprintf(pulseTextBuffer, PULSETEXT_SIZE, "--");
    } else {
        Unicode::snprintf(pulseTextBuffer, PULSETEXT_SIZE, "%u", static_cast<unsigned>(bpm));
    }
    pulseText.invalidate();
}

void WatchFace2::setFaceData(const FaceData &data)
{
    printTime(riseTextBuffer, RISETEXT_SIZE, data.sunriseMin);
    printTime(setTextBuffer, SETTEXT_SIZE, data.sunsetMin);
    print(restTextBuffer, RESTTEXT_SIZE, data.restingHr);
    print(hpaTextBuffer, HPATEXT_SIZE, data.hPa);
    print(altTextBuffer, ALTTEXT_SIZE, data.altitudeM);
    print(tempTextBuffer, TEMPTEXT_SIZE, data.degC);
    print(kcalTextBuffer, KCALTEXT_SIZE, data.kcal);
    if (data.walkedM == FaceData::kNone) {
        print(kmTextBuffer, KMTEXT_SIZE, data.walkedM);
    } else {
        Unicode::snprintf(kmTextBuffer, KMTEXT_SIZE, "%d,%d", data.walkedM / 1000, data.walkedM % 1000 / 100);
    }

    riseText.invalidate();
    setText.invalidate();
    restText.invalidate();
    hpaText.invalidate();
    altText.invalidate();
    tempText.invalidate();
    kcalText.invalidate();
    kmText.invalidate();
}
