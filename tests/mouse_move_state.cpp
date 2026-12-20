#include "../src/mouse_move_state.hpp"
#include <cstdio>

int main()
{
    constexpr auto normal = MouseMoveState::effective_rate(1000, false);
    constexpr auto eco = MouseMoveState::effective_rate(1000, true);
    static_assert(normal == 1000 && eco == 250);
    static_assert(MouseMoveState::effective_rate(125, true) == 125);

    for (double rate : {normal, eco}) {
        for (bool left : {false, true}) {
            for (bool slow : {false, true}) {
                MouseMoveState move;
                int events = 0, distance = 0;
                const int interval_ms = static_cast<int>(1000 / rate);
                for (int t = 0; t <= 1000; t += interval_ms) {
                    int dx = move.update(t, 1000, false, left, !left, slow, rate, 120, 0.67, 1, 0.022);
                    events += dx != 0;
                    distance += dx;
                    if (move.poll_interval(rate, 3500) != interval_ms * 10000) return 1;
                }
                const double expected = (left ? -120 : 120) * (slow ? 0.67 : 1) / 0.022;
                std::printf("%.0f Hz: %d events, %d counts\n", rate, events, distance);
                if (events != rate || std::abs(distance - expected) >= 1) return 2;
            }
        }
    }

    MouseMoveState move;
    auto step = [&](int ms, bool left, bool right, bool reset = false) {
        return move.update(ms, 1000, reset, left, right, false, eco, 100, 1, 1, 0.01);
    };
    if (step(0, false, true) || step(3, false, true) || step(5, false, true) != 50) return 3;
    if (step(6, true, true) || step(8, true, false) || step(12, true, false) != -40) return 4;
    if (step(13, false, true) || step(3000, false, true, true) || step(3004, false, true) != 40) return 5;
    if (step(3010, false, false) || move.poll_interval(normal, 3500) != 40000) return 6;
    if (move.poll_interval(eco, 50000) != 50000) return 7;
}
