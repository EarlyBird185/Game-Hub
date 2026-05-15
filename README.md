# 🎮 Game Hub – Classic Console Games Collection

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org/)
[![Made with Love](https://img.shields.io/badge/Made%20with-❤️-red.svg)](https://github.com/EarlyBird185)

> A collection of three classic games – **Number Guessing**, **Tic Tac Toe**, and **Hangman** – built in C++ with persistent score tracking and an AI opponent.

![Demo GIF](screenshots/demo.gif)

## 🕹️ Games Included

| Game | Description | Mode |
|------|-------------|------|
| 🔢 **Number Guessing** | Guess a random number between 1-100 in ≤7 attempts | Single Player |
| ⭕ **Tic Tac Toe** | Classic 3×3 board game | Single Player (vs AI) or Two Players |
| 🔤 **Hangman** | Guess programming-related words letter by letter | Single Player |

## ✨ Features

- 🧠 **Smart AI** – Tic Tac Toe AI tries to win and block your moves
- 📊 **Persistent Leaderboard** – All scores saved to `game_scores.txt`
- 🛡️ **Input Validation** – Handles invalid entries gracefully
- 📁 **File I/O** – Score history stored across game sessions
- 🎯 **Score Calculation** – Points based on attempts and performance

## 🖥️ How to Compile & Run

### Requirements
- C++17 compiler (g++, clang++, MinGW, or MSVC)

### Compilation

```bash
g++ game_hub.cpp -o gamehub