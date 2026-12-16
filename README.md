# neo_kinematics_omnidrive2
ROS 2 packages for kinematics of MPO-700

Neobotix omnidrive kinematics + SocketCAN drive driver, with Steve's changes (marked
`MODIFIED (Steve)` in the sources). Parameters for Steve: `steve_hardware_bringup/config/kinematics.yaml`
(`neo_omnidrive_node`) and `socket.yaml` (`neo_omnidrive_socketcan_node`).

| Change | Why |
|---|---|
| `neo_omnidrive_node`: executor `spin_all` instead of `spin_some`; `/joint_states` queue 50 | wheel states were dropped behind the arm's 500 Hz joint states (odometry ~13 Hz, gaps > 0.25 s) |
| `neo_omnidrive_node`: `cmd_timeout` really zeroes the command (2026-12-16) | the reset line was commented out: a dead `/cmd_vel` publisher left the base driving with its last command |
| socketcan: scanner stop handled like an EM stop, motors reactivated `m_reactivate_delay` after both are clear | drives stayed off after a scanner stop until the bringup was restarted |
| socketcan: "No CAN replies ..." when drives go silent | silent drives looked operational |
| socketcan: executor `spin_all`; the trajectory-timeout warning prints the gap, delivery latency and longest control loop (2026-12-16) | stop-and-go while driving (commands up to 0.5 s late), cause still to be found |
| socketcan: drives in failure with no EM / scanner stop reported are reactivated automatically (`failure_recover_delay` 2 s, `failure_recover_max` 3 per `failure_recover_window` 60 s), only while the base is commanded zero (2026-12-16) | a motor-power dip without an EM stop latched "drive error under voltage" on all drives: the base stayed dead until a bringup restart |
