# Lavaforming robot

Code for a quadruped robot prototype built with s.ap arkitektar to test their needs for robotics, later shown in *Lavaforming* at Listasafn Reykjavíkur (Reykjavík Art Museum). *Lavaforming*, s.ap arkitektar's project imagining cities built from flowing lava, was Iceland's pavilion at the 2025 Venice Architecture Biennale. Part of Reykjavik Robotics, supported by Tækniþróunarsjóður (the Technology Development Fund), administered by RANNÍS, the Icelandic Centre for Research. The robot is my rebuild of Toglefritz's [3D Printed Quadruped Robot](https://www.instructables.com/A-3D-Printed-Quadruped-Robot/).

The robot runs a looping playlist of moods rather than walking: it wakes up, gets jittery, sleeps (sometimes twitching), moves in slow motion, waves its lower legs like seaweed and dances.

![Diagram: the BotBoarduino sends moves over serial to an SSC-32U, which drives four servos (femur and tibia of two legs); below, the ten moods of the playlist with their lengths, about four minutes in all, looping](docs/robot-diagram.svg)

## Files

- `LavaformingRobotMotion/LavaformingRobotMotion.ino` – the motion playlist. Runs on a Lynxmotion BotBoarduino and sends grouped moves to an SSC-32U servo controller over serial at 115200 baud.
- `config/Quad_CFG.h` – an earlier, unfinished attempt to run the robot on the Phoenix hexapod/quadruped code. Kept for reference; it is not needed by the playlist sketch.

## Setup

Four servos, on SSC-32U channels 0 and 1 (femur and tibia of one leg) and 4 and 5 (femur and tibia of the other). Each servo's centre position and direction can be tuned at the top of the sketch (`c_femur1`, `dir_tibia2` and so on), and pulses are kept between 900 and 2100 µs. The playlist's order and each mood's length are set in `playlist[]`.

## About Lavaforming

*Lavaforming* is a project by s.ap arkitektar (Arnhildur Pálmadóttir) imagining cities built from flowing lava. It was Iceland's pavilion at the 2025 Venice Architecture Biennale.

- [La Biennale di Venezia: Iceland, 2025](https://www.labiennale.org/en/architecture/2025/iceland)
- [Lavaforming at Reykjavík Art Museum](https://listasafnreykjavikur.is/en/syningar/lavaforming)
- [e-flux announcement](https://www.e-flux.com/announcements/660243/lavaforming)
- [Interview with s.ap arkitektar, designboom](https://www.designboom.com/architecture/interview-s-ap-architects-potential-lavaforming-future-cities-venice-biennale-2025-pavilion-09-21-2024/)
- [Arnhildur Pálmadóttir proposes building cities from lava, Dezeen](https://www.dezeen.com/2022/05/09/lava-cities-arnhildur-palmadottir-design-march/)
- [The future is lava, Reykjavík Grapevine](https://grapevine.is/icelandic-culture/art/2025/06/10/the-future-is-lava-a-revolutionary-vision-for-housing-in-iceland/)

Videos of the robot will be added here.

## Licence and credits

The playlist sketch is [MIT](LICENSE) © 2026 Sam Rees. It was written in collaboration with ChatGPT (OpenAI).

`config/Quad_CFG.h` is adapted from a configuration file for the Phoenix code, originally by Jeroen Janssen and ported to Arduino by Kurt Eckhardt ([Arduino_Phoenix_Parts](https://github.com/KurtE/Arduino_Phoenix_Parts)); it keeps that project's licence and is not covered by the MIT licence.

The robot's body is based on [A 3D Printed Quadruped Robot](https://www.instructables.com/A-3D-Printed-Quadruped-Robot/) by Toglefritz on Instructables, licensed [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/); its design keeps that licence and is not covered by the MIT licence.

*Lavaforming* is a project by s.ap arkitektar. Images and texts about it belong to s.ap arkitektar and the publications linked above.
