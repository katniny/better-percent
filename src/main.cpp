#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(PlayLayer) {
    void updateProgressbar() {
        PlayLayer::updateProgressbar();

        if (!m_percentageLabel)
            return;

        // get & ensure the decimal point value isnt set above 100.. fixes game freezing
        // may still freeze on lower end devices, but at what point is it the users fault?
        auto decimalInt = Mod::get()->getSettingValue<uint64_t>("decimal-points");
        if (decimalInt >= 100)
            decimalInt = 100;
        // set percentage
        float percentage = getCurrentPercent();
        m_percentageLabel->setString(fmt::format("{:.{}f}%", percentage, decimalInt).c_str());
    }
};