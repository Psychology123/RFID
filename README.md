# README（简要版）

本项目是一个 **RFID 物联网卡片识别系统**，采用三层架构：**STM32 嵌入式设备 + Node.js WebSocket 服务器 + Web 前端页面**，实现 RFID 读卡数据的实时传输与展示。 

---

## 项目结构

* `RFID/`：STM32F103 固件（RC522 驱动、任务调度、OLED、LED、串口与缓冲区等）
* `server/`：Node.js 服务（Express 提供静态资源 + WebSocket 实时通信，默认端口 8080）
* `client/`：浏览器前端（HTML/CSS/JS，通过 WebSocket 与服务器交互） 

---

## 环境要求

* Node.js（用于运行 `server/`）
* Keil MDK-ARM（用于编译/烧录 STM32 工程）
* 硬件：STM32F103C8T6 + RC522（SPI）+ OLED（I2C，可选）+ 指示灯/按键（可选） 

---

## 快速启动

### 1) 启动服务器

```bash
cd server
npm install
npm start
```

### 2) 打开前端

浏览器访问：

```text
http://localhost:8080
```

### 3) 编译/烧录固件

用 Keil 打开 `RFID/MDK-ARM/` 下工程并编译烧录到 STM32。 

---

## 核心功能

* RC522 读卡（UID/读写/认证等，SPI 通信）
* WebSocket 实时通信：支持多客户端连接、消息转发、心跳保活
* 前端实时展示：连接状态、日志、统计信息等 

---

## 常见问题

* **前端连不上**：确认服务器已启动、端口为 8080、浏览器/防火墙未拦截 WebSocket。
* **读不到卡**：检查 RC522 接线（SCK/MISO/MOSI/NSS/RST）与供电、SPI 配置是否一致。 
