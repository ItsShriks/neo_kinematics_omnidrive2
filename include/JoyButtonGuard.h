// ADDED (Steve, 2026-12-24): Start + a colour button on the Logitech F710 starts a grasp / table probe
// (steve_wbc web_gui --joy). Those colour buttons are also this driver's homing / steer-reset buttons.
#ifndef INCLUDE_JOYBUTTONGUARD_H_
#define INCLUDE_JOYBUTTONGUARD_H_

#include <cstddef>
#include <vector>

// A joystick button that does nothing while Start is held. A press made with Start held stays ignored
// until the button itself is released, so letting go of Start first does not trigger it either.
class JoyButtonGuard
{
public:
  // buttons / num_axes from sensor_msgs/Joy; true: `button` is pressed and counts
  bool pressed(const std::vector<int> & buttons, std::size_t num_axes, int button)
  {
    if (button < 0 || button >= static_cast<int>(buttons.size()) || !buttons[button]) {
      m_blocked = false;
      return false;
    }
    // F710: XInput has 8 axes and Start = 7, DirectInput 6 axes and Start = 9 (7 is the right trigger there)
    const std::size_t start = num_axes == 8 ? 7 : 9;
    if (start < buttons.size() && buttons[start]) {
      m_blocked = true;
    }
    return !m_blocked;
  }

private:
  bool m_blocked = false;
};

#endif  // INCLUDE_JOYBUTTONGUARD_H_
