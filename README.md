# Lavaforming robot

Code for a small legged robot made for *Lavaforming*, s.ap arkitektar's project imagining cities built from flowing lava (Iceland's pavilion at the 2025 Venice Architecture Biennale). Part of Reykjavik Robotics. The robot is my rebuild of Toglefritz's [3D Printed Quadruped Robot](https://www.instructables.com/A-3D-Printed-Quadruped-Robot/).

The robot runs a looping playlist of moods rather than walking: it wakes up, gets jittery, sleeps (sometimes twitching), moves in slow motion, waves its lower legs like seaweed and dances.

## Files

- `LavaformingRobotMotion/LavaformingRobotMotion.ino` – the motion playlist. Runs on a Lynxmotion BotBoarduino and sends grouped moves to an SSC-32U servo controller over serial at 115200 baud.
- `config/Quad_CFG.h` – an earlier, unfinished attempt to run the robot on the Phoenix hexapod/quadruped code. Kept for reference; it is not needed by the playlist sketch.

## Setup

Four servos, on SSC-32U channels 0 and 1 (femur and tibia of one leg) and 4 and 5 (femur and tibia of the other). Each servo's centre position and direction can be tuned at the top of the sketch (`c_femur1`, `dir_tibia2` and so on), and pulses are kept between 900 and 2100 µs. The playlist's order and each mood's length are set in `playlist[]`.

## Licence and credits

The playlist sketch is [MIT](LICENSE) © 2026 Sam Rees. It was written in collaboration with ChatGPT (OpenAI).

`config/Quad_CFG.h` is adapted from a configuration file for the Phoenix code, originally by Jeroen Janssen and ported to Arduino by Kurt Eckhardt ([Arduino_Phoenix_Parts](https://github.com/KurtE/Arduino_Phoenix_Parts)); it keeps that project's licence and is not covered by the MIT licence.

The robot's body is based on [A 3D Printed Quadruped Robot](https://www.instructables.com/A-3D-Printed-Quadruped-Robot/) by Toglefritz on Instructables, licensed [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/); its design keeps that licence and is not covered by the MIT licence.

*Lavaforming* is a project by s.ap arkitektar.
