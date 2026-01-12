# Multiplayer Tic-Tac-Toe Server (Multithreaded)

## Project Overview
This project is a multiplayer Tic-Tac-Toe game implementation in C++ designed for the Operating Systems course. It demonstrates key OS concepts including:
- **Multithreading:** Handling multiple game rooms concurrently using `std::thread`.
- **Synchronization:** Preventing race conditions using `std::mutex`.
- **Socket Programming:** Communication between server and clients via TCP sockets (Winsock).

## Features
- **Thread-per-Room Architecture:** Each game pair is handled by a dedicated thread.
- **Race Condition Handling:** Console output and client queue are protected by mutexes.
- **Auto-Restart:** - If a player wins/loses: The game ends and connection closes.
  - If it's a DRAW: The game automatically restarts with a cleared board.
- **Performance Logging:** Server logs game start/end times.

## How to Compile & Run (Windows)

### Prerequisites
- Visual Studio (with C++ Desktop Development workload)
- Windows OS

### 1. Start the Server
1. Compile `TicTacToeServer.cpp`.
2. Run the executable.
3. The server will start listening on port **8080**.

### 2. Connect Clients
1. Compile `TicTacToeClient.cpp`.
2. Run the executable (Player 1).
3. Run another instance of the executable (Player 2).
4. The game will start automatically when two players are connected.

## Design Details
- **Server:** Accepts connections and pushes sockets into a waiting queue. When queue size >= 2, it pops two sockets and spawns a detached thread (`game_session`).
- **Client:** Connects to localhost:8080 and listens for board updates and input requests ("Your Turn").
- **Protocol:** Simple text-based protocol (e.g., "START", "Your Turn", "VICTORY", "DRAW").
