#pragma once

#include <algorithm>
#include <cmath>
#include <limits>

struct MouseMoveState
{
    static constexpr double effective_rate(double rate, bool eco_mode)
    {
        return eco_mode ? std::min(rate, 250.0) : rate;
    }

    long long poll_interval(double rate, double sleep) const
    {
        // Keep polling keys at least every 4 ms unless a longer sleep was requested.
        constexpr double idle = 40000.0; // 100 ns units
        return static_cast<long long>(std::max(sleep, direction ? std::min(10000000.0 / rate, idle) : idle));
    }

    int update(long long time, long long frequency, bool reset, bool left, bool right, bool speed,
               double rate, double yawspeed, double anglespeedkey, double sensitivity, double yaw)
    {
        const int next = int(right) - int(left);
        if (reset || next != direction) {
            direction = next;
            last_time = time;
            remaining = 0.0;
            return 0;
        }

        const auto elapsed = time - last_time;
        if (!direction || elapsed < frequency / rate) {
            return 0;
        }
        last_time = time;

        // Integrate the elapsed time, not a fixed step, so batching retains turn speed.
        remaining += direction * (yawspeed / (sensitivity * yaw)) * (speed ? anglespeedkey : 1.0) * elapsed / frequency;
        if (!std::isfinite(remaining) || std::abs(remaining) > std::numeric_limits<int>::max()) {
            remaining = 0.0;
            return 0;
        }
        const auto amount = static_cast<int>(remaining);
        remaining -= amount;
        return amount;
    }

private:
    long long last_time = 0;
    double remaining = 0.0;
    int direction = 0;
};
