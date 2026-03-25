# 🚀 ThreadTalk – Distributed Multithreaded Chat Server (C++)

ThreadTalk is a high-performance, modular chat server built in **C++17/20**, designed to demonstrate real-world system programming concepts including **TCP/IP networking, multithreading, event-driven architecture, and design patterns**.

It supports concurrent client communication with a scalable architecture and thread-safe message handling, making it a strong foundation for distributed systems.

---

## ✨ Features

* 🔌 **TCP/IP Socket Programming** – Reliable client-server communication
* ⚡ **Multithreading & Thread Pool** – Concurrent handling of multiple clients
* 🔄 **Producer–Consumer Model** – Efficient task scheduling using queues
* 🧠 **Event-Driven Architecture (Observer Pattern)** – Decoupled message broadcasting
* 🗂️ **Client Registry (Thread-Safe)** – Tracks active users
* 💬 **Command System**

  * `/users` → List active users
  * `/msg <user> <message>` → Private messaging (extendable)
* 🛠️ **Memory Safety** – RAII, smart pointers, clean resource management
* 📜 **Centralized Logging System** – Thread-safe logs for debugging and monitoring
* 🧱 **Modular Architecture** – Clean separation of concerns (network, system, core, concurrency)
* ⚙️ **CMake Build System** – Easy build and portability

---

## 🏗️ Architecture Overview

ThreadTalk follows a **modular and layered architecture**:

* **Network Layer** → Handles socket connections and client sessions
* **System Layer** → Command handling, client registry, event bus
* **Concurrency Layer** → Thread pool and task queue
* **Core Layer** → Logging and shared utilities

The server uses an **Observer-based EventBus** to broadcast messages across clients while maintaining thread safety.

---

## 📁 Project Structure

```
ThreadTalk/
├── include/
│   ├── core/            # Logger, shared utilities
│   ├── network/         # Server, ClientSession
│   ├── system/          # Registry, CommandHandler, EventBus
│   ├── concurrency/     # ThreadPool, MessageQueue
├── src/
├── CMakeLists.txt
```

---

## ▶️ Build & Run

```bash
git clone <your-repo-url>
cd ThreadTalk
mkdir build && cd build
cmake ..
make
./ThreadTalk
```

---

## 🧪 Testing

Open multiple terminals and connect using:

```bash
telnet localhost 8080
```

You can:

* Send messages → broadcast to all clients
* Run `/users` → list connected users

---

## 📌 Design Highlights

* **Thread Pool** ensures efficient CPU utilization
* **Mutex + Condition Variables** enable safe concurrency
* **Observer Pattern** decouples message producers and consumers
* **RAII Principles** prevent resource leaks
* **Extensible Command System** for future features

---

## 🎯 Why This Project?

ThreadTalk demonstrates **production-grade C++ backend engineering skills**, including:

* Systems programming
* Concurrency & synchronization
* Network programming
* Scalable architecture design
