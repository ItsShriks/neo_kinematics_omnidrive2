// ADDED (Steve, 2026-12-24): Start + a colour button on the Logitech F710 starts a grasp / table probe
// (steve_wbc web_gui --joy). Those colour buttons are also this driver's homing / steer-reset buttons.
#ifndef INCLUDE_JOYBUTTONGUARD_H_
#define INCLUDE_JOYBUTTONGUARD_H_

#include <chrono>
#include <cstddef>
#include <vector>

// A joystick button that counts only when held ALONE for HOLD seconds. Two buttons pressed "together" arrive one
// after the other: with a colour button a moment before Start, the wheels re-homed at once (2026-12-24). A press
// with Start held at any time stays ignored until the button itself is released.
class JoyButtonGuard
{
public:
  using Clock = std::chrono::steady_clock;
  static constexpr double HOLD = 2.0;     // s  held alone
  static constexpr double MAX_GAP = 1.0;  // s  without a joystick message: counted from the start again

  // buttons / num_axes from sensor_msgs/Joy (joy_node repeats them while held); true: `button` counts
  bool pressed(
    const std::vector<int> & buttons, std::size_t num_axes, int button,
    Clock::time_point now = Clock::now())
  {
    if (button < 0 || button >= static_cast<int>(buttons.size()) || !buttons[button]) {
      m_blocked = m_down = false;
      return false;
    }
    if (!m_down || seconds(now - m_last) > MAX_GAP) {
      m_since = now;
    }
    m_down = true;
    m_last = now;
    // F710: XInput has 8 axes and Start = 7, DirectInput 6 axes and Start = 9 (7 is the right trigger there)
    const std::size_t start = num_axes == 8 ? 7 : 9;
    if (start < buttons.size() && buttons[start]) {
      m_blocked = true;
    }
    return !m_blocked && seconds(now - m_since) >= HOLD;
  }

private:
  static double seconds(Clock::duration d) {return std::chrono::duration<double>(d).count();}

  bool m_blocked = false;
  bool m_down = false;
  Clock::time_point m_since{};
  Clock::time_point m_last{};
};

#endif  // INCLUDE_JOYBUTTONGUARD_H_
