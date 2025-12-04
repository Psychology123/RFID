# RFID HTTP和WebSocket服务器

集成HTTP静态文件服务和WebSocket实时通信服务。

## 安装依赖

```bash
cd server
npm install
```

## 启动服务器

默认启动（端口8080）：
```bash
npm start
```

自定义端口：
```bash
PORT=3000 npm start
```

自定义主机和端口：
```bash
HOST=localhost PORT=3000 npm start
```

服务器启动后会同时提供：
- **HTTP服务**：`http://localhost:8080` - 提供前端静态文件访问
- **WebSocket服务**：`ws://localhost:8080` - 提供WebSocket连接

## 功能说明

### HTTP服务
- 提供前端静态文件服务（指向 `../client` 目录）
- 访问根路径 `/` 自动返回 `index.html`
- 支持CSS、JavaScript等静态资源

### WebSocket服务
- 接收客户端WebSocket连接
- 接收客户端发送的数据
- 将接收到的数据转发给所有其他连接的客户端
- 支持心跳检测，自动清理断开的连接
- 提供连接状态和消息转发日志

## 消息格式

服务器发送的消息为JSON格式：

### 系统消息（连接成功）
```json
{
  "type": "system",
  "message": "连接成功",
  "timestamp": "2025-12-02T00:00:00.000Z",
  "clientCount": 1
}
```

### 转发消息
```json
{
  "type": "forward",
  "data": "原始消息内容",
  "from": "客户端IP",
  "timestamp": "2025-12-02T00:00:00.000Z"
}
```

### 确认消息
```json
{
  "type": "ack",
  "message": "消息已转发",
  "forwardCount": 2,
  "timestamp": "2025-12-02T00:00:00.000Z"
}
```

### 错误消息
```json
{
  "type": "error",
  "message": "消息处理失败",
  "error": "错误详情",
  "timestamp": "2025-12-02T00:00:00.000Z"
}
```
