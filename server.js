const express = require('express');
const http = require('http');
const WebSocket = require('ws');
const path = require('path');

// 默认配置
const DEFAULT_PORT = 8080;
const DEFAULT_HOST = '0.0.0.0';

// 从命令行参数获取端口，或使用默认端口
const port = process.env.PORT || DEFAULT_PORT;
const host = process.env.HOST || DEFAULT_HOST;

// 创建Express应用
const app = express();

// 配置静态文件服务 - 指向client目录
const clientPath = path.join(__dirname, '..', 'client');
app.use(express.static(clientPath));

// 根路径返回index.html
app.get('/', (req, res) => {
  res.sendFile(path.join(clientPath, 'index.html'));
});

// 创建HTTP服务器
const server = http.createServer(app);

// 将WebSocket服务器附加到HTTP服务器
const wss = new WebSocket.Server({ server });

// 存储所有连接的客户端
const clients = new Set();

// 服务器启动
server.listen(port, host, () => {
  console.log('=================================');
  console.log('RFID服务器已启动');
  console.log(`HTTP服务: http://${host === '0.0.0.0' ? 'localhost' : host}:${port}`);
  console.log(`WebSocket服务: ws://${host === '0.0.0.0' ? 'localhost' : host}:${port}`);
  console.log('=================================');
});

// 客户端连接
wss.on('connection', (ws, req) => {
  const clientIp = req.socket.remoteAddress;
  console.log(`[连接] 新客户端连接: ${clientIp}`);

  // 将客户端添加到集合
  clients.add(ws);
  console.log(`[状态] 当前连接数: ${clients.size}`);

  // 发送欢迎消息
  ws.send(JSON.stringify({
    type: 'system',
    message: '连接成功',
    timestamp: new Date().toISOString(),
    clientCount: clients.size
  }));

  // 接收消息
  ws.on('message', (data) => {
    try {
      const message = data.toString();
      console.log(`[接收] 来自 ${clientIp}: ${message}`);

      // 转发消息给所有其他客户端（不包括发送者）
      let forwardCount = 0;
      clients.forEach((client) => {
        if (client !== ws && client.readyState === WebSocket.OPEN) {
          client.send(JSON.stringify({
            type: 'forward',
            data: message,
            from: clientIp,
            timestamp: new Date().toISOString()
          }));
          forwardCount++;
        }
      });

      console.log(`[转发] 已转发给 ${forwardCount} 个客户端`);

      // 发送确认消息给发送者
      ws.send(JSON.stringify({
        type: 'ack',
        message: '消息已转发',
        forwardCount: forwardCount,
        timestamp: new Date().toISOString()
      }));

    } catch (error) {
      console.error(`[错误] 处理消息时出错: ${error.message}`);
      ws.send(JSON.stringify({
        type: 'error',
        message: '消息处理失败',
        error: error.message,
        timestamp: new Date().toISOString()
      }));
    }
  });

  // 处理错误
  ws.on('error', (error) => {
    console.error(`[错误] 客户端 ${clientIp} 发生错误: ${error.message}`);
  });

  // 客户端断开连接
  ws.on('close', () => {
    clients.delete(ws);
    console.log(`[断开] 客户端断开连接: ${clientIp}`);
    console.log(`[状态] 当前连接数: ${clients.size}`);
  });

  // 心跳检测
  ws.isAlive = true;
  ws.on('pong', () => {
    ws.isAlive = true;
  });
});

// 心跳检测 - 每30秒检查一次
const heartbeatInterval = setInterval(() => {
  clients.forEach((ws) => {
    if (ws.isAlive === false) {
      clients.delete(ws);
      return ws.terminate();
    }

    ws.isAlive = false;
    ws.ping();
  });
}, 30000);

// 优雅关闭
wss.on('close', () => {
  clearInterval(heartbeatInterval);
  console.log('[关闭] WebSocket服务器已关闭');
});

// 处理进程退出
process.on('SIGTERM', () => {
  console.log('\n[信号] 收到SIGTERM信号，正在关闭服务器...');
  clearInterval(heartbeatInterval);
  server.close(() => {
    console.log('[关闭] 服务器已安全关闭');
    process.exit(0);
  });
});

process.on('SIGINT', () => {
  console.log('\n[信号] 收到SIGINT信号，正在关闭服务器...');
  clearInterval(heartbeatInterval);
  server.close(() => {
    console.log('[关闭] 服务器已安全关闭');
    process.exit(0);
  });
});

// 错误处理
server.on('error', (error) => {
  console.error(`[错误] 服务器错误: ${error.message}`);
  if (error.code === 'EADDRINUSE') {
    console.error(`[错误] 端口 ${port} 已被占用，请更换端口`);
    process.exit(1);
  }
});
