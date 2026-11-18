#if !defined(ENERGY_TOTAL_H)
#define ENERGY_TOTAL_H

#include <cmath>
#include <cstdint>
#include "esphome/core/hal.h"

/**
 * @brief Lifetime energy counter that rises during the day.
 *
 *        The heat pump books the day counter (TAG: kWh + Wh) into the lifetime counter (SUM: MWh + kWh) once a day,
 *        at its midnight, in whole kWh; the day counter's kWh register falls back then. A sensor publishing SUM alone
 *        steps once a day by the previous day's energy, so Home Assistant books each day on the next one.
 *        The total is SUM + TAG. SUM and TAG are read at different times, so around the changeover one of them can
 *        already show the new day: the total is held from the first sign of the changeover (SUM rises or TAG's kWh
 *        falls) until both have been seen, and then continues from the new SUM. It never decreases. Until the day
 *        counter has been read, the total is SUM alone.
 */
class EnergyTotal {
   public:
    /**
     * @brief The lifetime counter (SUM) in MWh, as read.
     */
    void setSum(const float mwh) {
        if (std::isnan(mwh)) {
            return;
        }
        sum_ = mwh;
        if (std::isnan(base_) || std::isnan(today_)) {
            base_ = mwh;
        } else if (mwh > base_ && !sumRose_) {
            sumRose_ = true;
            startHold();
        }
        resolve();
    }

    /**
     * @brief The day counter (TAG): its kWh register and the Wh register read just before it.
     */
    void setToday(const std::uint16_t kwh, const float wh) {
        if (std::isnan(wh)) {
            return;
        }
        if (kwh_ >= 0 && kwh < kwh_ && !todayFell_) {
            todayFell_ = true;
            startHold();
        }
        kwh_ = kwh;
        today_ = kwh + 0.001f * wh;
        resolve();
    }

    /**
     * @brief The total in MWh, or NaN while SUM is unknown or the total is held at the changeover.
     */
    float total() {
        if (std::isnan(base_) || sumRose_ || todayFell_) {
            return NAN;
        }
        const float total{std::isnan(today_) ? base_ : base_ + 0.001f * today_};
        if (std::isnan(last_) || total > last_) {
            last_ = total;
        }
        return last_;
    }

   private:
    // After this long a changeover with only one sign seen (a read glitch, a reboot during the changeover) ends anyway.
    static constexpr std::uint32_t kMaxHoldMs{2U * 60U * 60U * 1000U};

    void startHold() {
        if (!(sumRose_ && todayFell_)) {
            holdSince_ = esphome::millis();
        }
    }

    void resolve() {
        const bool held{sumRose_ || todayFell_};
        if ((sumRose_ && todayFell_) || (held && esphome::millis() - holdSince_ > kMaxHoldMs)) {
            base_ = sum_;
            sumRose_ = false;
            todayFell_ = false;
        }
    }

    float base_{NAN};   // SUM the current day counter builds on (MWh)
    float sum_{NAN};    // SUM as last read (MWh)
    float today_{NAN};  // TAG as last read (kWh)
    float last_{NAN};   // last total returned (MWh)
    int kwh_{-1};       // TAG's kWh register as last read
    bool sumRose_{false};
    bool todayFell_{false};
    std::uint32_t holdSince_{0};
};

#endif
