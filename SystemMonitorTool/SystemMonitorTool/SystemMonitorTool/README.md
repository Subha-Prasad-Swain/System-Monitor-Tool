# 🖥️ System Monitor Tool (C++)

### 📘 Overview
A console-based **System Monitor Tool** built in **C++** that displays real-time CPU and memory usage for all running processes on Linux — similar to the `top` command.

---

### ⚙️ Features
- Real-time CPU & memory monitoring  
- Process listing (PID, name, CPU%, MEM%)  
- Sorting by CPU usage  
- Kill process command (`k <PID>`)  
- Auto-refresh every 2 seconds  

---

### 🧠 Technologies Used
- C++17  
- Linux `/proc` filesystem  
- GCC Compiler  

---

### 🧾 Files Included
| File | Description |
|------|--------------|
| `system_monitor.cpp` | Source code for the project |
| `System_Monitor_Tool_Project_Report.pdf` | Project report with objectives, features, and screenshots |

---

### 🧰 How to Run
```bash
g++ system_monitor.cpp -o system_monitor -std=c++17
./system_monitor

