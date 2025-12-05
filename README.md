# C++ Multithreaded TCP Chat Server

This project is a simple but fully functional **TCP chat system** written in modern C++.  
It includes a multithreaded server and a lightweight client that can connect, send messages, and receive broadcasts from other users.

The goal of the project was to learn how real networking software works under the hood — using raw sockets, threads, and clean C++ design — the same concepts used in embedded systems and telecom networking.

---

## What the Server Does

- Opens a TCP port and listens for incoming connections.
- Accepts multiple clients at the same time.
- Creates a dedicated thread for each connected client.
- Receives messages from one client and broadcasts them to the rest.
- Cleans up safely when a client disconnects.

The server is built using:
- POSIX socket functions (`socket`, `bind`, `listen`, `accept`, `read`, `write`)
- `std::thread` for concurrency
- `std::mutex` to protect shared data
- A small logging system to print status updates

---

## What the Client Does

- Connects to the server over TCP.
- Lets the user type messages in real time.
- Runs a background thread that listens for incoming messages.
- Prints anything the server broadcasts.

This creates a basic real-time chat experience between multiple terminals.

---
