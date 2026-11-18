// Host test of components/wp_core/energy_total.h (fork only). Run: bash dev/test/run.sh
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>

// stub for "esphome/core/hal.h"
namespace esphome {
std::uint32_t fakeMillis = 0;
std::uint32_t millis() { return fakeMillis; }
}  // namespace esphome

#include "energy_total.h"

static int failures = 0;
#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++failures;                                                \
        }                                                              \
    } while (0)

static bool near(float a, float b) { return std::fabs(a - b) < 2e-6f; }  // MWh; float at ~13 MWh: ~1 Wh

// Day 1: SUM 13.372 MWh, TAG rises to 18.435 kWh.
static EnergyTotal dayOne() {
    EnergyTotal t;
    t.setSum(13.372f);
    CHECK(near(t.total(), 13.372f));  // no TAG yet: SUM alone
    t.setToday(5, 200);
    CHECK(near(t.total(), 13.3772f));
    t.setToday(18, 435);
    CHECK(near(t.total(), 13.390435f));
    return t;
}

int main() {
    {  // SUM rises first, then TAG falls: held, then continues without double count
        EnergyTotal t = dayOne();
        t.setSum(13.390f);  // +18 kWh booked, TAG not re-read yet
        CHECK(std::isnan(t.total()));
        t.setToday(18, 435);  // stale TAG read in between
        CHECK(std::isnan(t.total()));
        t.setToday(0, 435);  // TAG fell, remainder kept
        CHECK(near(t.total(), 13.390435f));
        t.setToday(2, 100);
        CHECK(near(t.total(), 13.3921f));
    }
    {  // TAG falls first, then SUM rises: held, no dip
        EnergyTotal t = dayOne();
        t.setToday(0, 435);
        CHECK(std::isnan(t.total()));
        t.setSum(13.372f);  // old SUM read again
        CHECK(std::isnan(t.total()));
        t.setSum(13.390f);
        CHECK(near(t.total(), 13.390435f));
    }
    {  // TAG resets to 0 without remainder and SUM got the rounded day: never decreases
        EnergyTotal t = dayOne();
        t.setToday(0, 0);
        t.setSum(13.390f);
        CHECK(near(t.total(), 13.390435f));  // held at the last value, not 13.390
        t.setToday(1, 0);
        CHECK(near(t.total(), 13.391f));
    }
    {  // a day under 1 kWh: no kWh fall, no SUM change, keeps counting
        EnergyTotal t;
        t.setSum(13.390f);
        t.setToday(0, 435);
        t.setToday(0, 900);
        CHECK(near(t.total(), 13.3909f));
    }
    {  // only one sign seen (SUM read glitch): the hold ends after 2 h
        esphome::fakeMillis = 1000;
        EnergyTotal t = dayOne();
        t.setSum(14.371f);  // glitch: MWh register already +1, kWh part stale
        CHECK(std::isnan(t.total()));
        esphome::fakeMillis += 2U * 60U * 60U * 1000U + 1U;
        t.setSum(13.372f);  // the correct value again
        CHECK(!std::isnan(t.total()));
        CHECK(t.total() >= 13.390435f - 2e-6f);  // never below what was published
    }
    {  // no day counter at all: SUM alone, following SUM's daily steps without a hold
        EnergyTotal t;
        t.setSum(13.372f);
        CHECK(near(t.total(), 13.372f));
        t.setSum(13.390f);
        CHECK(near(t.total(), 13.390f));
    }
    {  // nothing read yet
        EnergyTotal t;
        CHECK(std::isnan(t.total()));
    }
    {  // NaN inputs are ignored
        EnergyTotal t = dayOne();
        t.setSum(NAN);
        t.setToday(19, NAN);
        CHECK(near(t.total(), 13.390435f));
    }
    std::printf(failures == 0 ? "energy_total_test: OK\n" : "energy_total_test: %d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
