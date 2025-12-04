// WebSocket客户端应用
class RFIDWebSocketClient {
    constructor() {
        // WebSocket实例
        this.ws = null;

        // 连接状态
        this.isConnected = false;

        // 统计数据
        this.stats = {
            sent: 0,
            received: 0,
            connectionStartTime: null
        };

        // 计时器
        this.connectionTimer = null;

        // 初始化DOM元素
        this.initElements();

        // 绑定事件
        this.bindEvents();

        // 初始化UI
        this.initUI();
    }

    // 初始化DOM元素引用
    initElements() {
        this.elements = {
            serverHost: document.getElementById('serverHost'),
            serverPort: document.getElementById('serverPort'),
            connectBtn: document.getElementById('connectBtn'),
            disconnectBtn: document.getElementById('disconnectBtn'),
            connectionStatus: document.getElementById('connectionStatus'),
            statusDot: document.getElementById('statusDot'),
            messageInput: document.getElementById('messageInput'),
            sendBtn: document.getElementById('sendBtn'),
            clearInputBtn: document.getElementById('clearInputBtn'),
            messageLog: document.getElementById('messageLog'),
            clearLogBtn: document.getElementById('clearLogBtn'),
            sentCount: document.getElementById('sentCount'),
            receivedCount: document.getElementById('receivedCount'),
            connectionTime: document.getElementById('connectionTime')
        };
    }

    // 绑定事件监听器
    bindEvents() {
        // 连接按钮
        this.elements.connectBtn.addEventListener('click', () => this.connect());

        // 断开连接按钮
        this.elements.disconnectBtn.addEventListener('click', () => this.disconnect());

        // 发送消息按钮
        this.elements.sendBtn.addEventListener('click', () => this.sendMessage());

        // 清空输入按钮
        this.elements.clearInputBtn.addEventListener('click', () => this.clearInput());

        // 清空日志按钮
        this.elements.clearLogBtn.addEventListener('click', () => this.clearLog());

        // 输入框回车发送
        this.elements.messageInput.addEventListener('keydown', (e) => {
            if (e.key === 'Enter' && e.ctrlKey) {
                this.sendMessage();
            }
        });

        // 服务器地址回车连接
        this.elements.serverHost.addEventListener('keydown', (e) => {
            if (e.key === 'Enter') {
                this.connect();
            }
        });

        this.elements.serverPort.addEventListener('keydown', (e) => {
            if (e.key === 'Enter') {
                this.connect();
            }
        });
    }

    // 初始化UI状态
    initUI() {
        this.updateConnectionStatus('未连接', 'disconnected');

        // 自动识别当前访问的域名和端口
        this.autoDetectServer();

        this.addLogEntry('系统', '系统已初始化，请配置服务器地址并连接', 'system');
    }

    // 自动检测服务器地址
    autoDetectServer() {
        const currentHost = window.location.hostname;
        const currentPort = window.location.port;

        // 如果当前不是通过文件协议访问（file://）
        if (window.location.protocol !== 'file:') {
            // 设置服务器地址为当前访问的域名
            this.elements.serverHost.value = currentHost;

            // 设置端口
            if (currentPort) {
                // 如果URL中有明确的端口，使用该端口
                this.elements.serverPort.value = currentPort;
            } else {
                // 如果没有端口（使用默认端口），根据协议判断
                if (window.location.protocol === 'https:') {
                    this.elements.serverPort.value = '443'; // HTTPS默认443
                } else {
                    this.elements.serverPort.value = '80'; // HTTP默认80
                }
            }

            this.addLogEntry('系统', `自动检测服务器地址：${this.elements.serverHost.value}:${this.elements.serverPort.value}`, 'system');
        } else {
            // 文件协议访问，使用默认值
            this.elements.serverHost.value = 'localhost';
            this.elements.serverPort.value = '8080';
            this.addLogEntry('系统', '使用默认服务器地址：localhost:8080', 'system');
        }
    }

    // 连接到WebSocket服务器
    connect() {
        const host = this.elements.serverHost.value.trim();
        const port = this.elements.serverPort.value.trim();

        if (!host || !port) {
            alert('请输入服务器地址和端口');
            return;
        }

        if (this.isConnected) {
            alert('已经连接到服务器');
            return;
        }

        const wsUrl = `ws://${host}:${port}`;
        this.addLogEntry('系统', `正在连接到 ${wsUrl}...`, 'system');
        this.updateConnectionStatus('连接中...', 'connecting');

        try {
            this.ws = new WebSocket(wsUrl);

            // 连接成功
            this.ws.onopen = () => {
                this.isConnected = true;
                this.updateConnectionStatus('已连接', 'connected');
                this.addLogEntry('系统', `成功连接到 ${wsUrl}`, 'system');

                // 更新UI状态
                this.elements.connectBtn.disabled = true;
                this.elements.disconnectBtn.disabled = false;
                this.elements.sendBtn.disabled = false;
                this.elements.serverHost.disabled = true;
                this.elements.serverPort.disabled = true;

                // 开始计时
                this.startConnectionTimer();
            };

            // 接收消息
            this.ws.onmessage = (event) => {
                try {
                    const data = JSON.parse(event.data);
                    this.handleServerMessage(data);
                } catch (error) {
                    // 如果不是JSON格式，直接显示原始消息
                    this.addLogEntry('接收', event.data, 'received');
                    this.stats.received++;
                    this.updateStats();
                }
            };

            // 连接关闭
            this.ws.onclose = () => {
                this.handleDisconnect();
                this.addLogEntry('系统', '连接已关闭', 'system');
            };

            // 连接错误
            this.ws.onerror = (error) => {
                this.addLogEntry('错误', `WebSocket错误: ${error.message || '未知错误'}`, 'error');
                console.error('WebSocket错误:', error);
            };

        } catch (error) {
            this.addLogEntry('错误', `连接失败: ${error.message}`, 'error');
            this.updateConnectionStatus('连接失败', 'disconnected');
        }
    }

    // 断开连接
    disconnect() {
        if (this.ws && this.isConnected) {
            this.ws.close();
            this.addLogEntry('系统', '主动断开连接', 'system');
        }
    }

    // 处理断开连接
    handleDisconnect() {
        this.isConnected = false;
        this.updateConnectionStatus('未连接', 'disconnected');

        // 更新UI状态
        this.elements.connectBtn.disabled = false;
        this.elements.disconnectBtn.disabled = true;
        this.elements.sendBtn.disabled = true;
        this.elements.serverHost.disabled = false;
        this.elements.serverPort.disabled = false;

        // 停止计时
        this.stopConnectionTimer();

        // 清空WebSocket实例
        this.ws = null;
    }

    // 发送消息
    sendMessage() {
        const message = this.elements.messageInput.value.trim();

        if (!message) {
            alert('请输入消息内容');
            return;
        }

        if (!this.isConnected || !this.ws) {
            alert('未连接到服务器');
            return;
        }

        try {
            this.ws.send(message);
            this.addLogEntry('发送', message, 'sent');
            this.stats.sent++;
            this.updateStats();

            // 清空输入框
            this.elements.messageInput.value = '';
        } catch (error) {
            this.addLogEntry('错误', `发送失败: ${error.message}`, 'error');
        }
    }

    // 处理服务器消息
    handleServerMessage(data) {
        switch (data.type) {
            case 'system':
                this.addLogEntry('系统', data.message, 'system');
                break;

            case 'forward':
                this.addLogEntry('接收', `来自 ${data.from}: ${data.data}`, 'received');
                this.stats.received++;
                this.updateStats();
                break;

            case 'ack':
                this.addLogEntry('系统', `${data.message} (转发给${data.forwardCount}个客户端)`, 'system');
                break;

            case 'error':
                this.addLogEntry('错误', `${data.message}: ${data.error}`, 'error');
                break;

            default:
                this.addLogEntry('接收', JSON.stringify(data), 'received');
                this.stats.received++;
                this.updateStats();
                break;
        }
    }

    // 更新连接状态
    updateConnectionStatus(text, status) {
        this.elements.connectionStatus.textContent = text;
        this.elements.connectionStatus.className = `status-text status-${status}`;

        // 更新状态点样式
        if (this.elements.statusDot) {
            this.elements.statusDot.className = 'status-dot';
            // 触发重绘以重新启动动画
            void this.elements.statusDot.offsetWidth;
        }
    }

    // 添加日志条目
    addLogEntry(type, content, category) {
        const timestamp = new Date().toLocaleTimeString('zh-CN', {
            hour12: false,
            hour: '2-digit',
            minute: '2-digit',
            second: '2-digit'
        });

        const entry = document.createElement('div');
        entry.className = `log-entry log-entry-${category}`;

        entry.innerHTML = `
            <span class="log-timestamp">[${timestamp}]</span>
            <span class="log-type log-type-${category}">[${type}]</span>
            <span class="log-content">${this.escapeHtml(content)}</span>
        `;

        this.elements.messageLog.appendChild(entry);

        // 自动滚动到底部
        this.elements.messageLog.scrollTop = this.elements.messageLog.scrollHeight;

        // 如果是第一条日志，移除空日志提示
        const emptyMsg = this.elements.messageLog.querySelector('.log-empty');
        if (emptyMsg) {
            emptyMsg.remove();
        }
    }

    // HTML转义
    escapeHtml(text) {
        const div = document.createElement('div');
        div.textContent = text;
        return div.innerHTML;
    }

    // 清空输入框
    clearInput() {
        this.elements.messageInput.value = '';
        this.elements.messageInput.focus();
    }

    // 清空日志
    clearLog() {
        // 添加淡出动画
        this.elements.messageLog.style.opacity = '0';
        this.elements.messageLog.style.transform = 'scale(0.95)';

        setTimeout(() => {
            this.elements.messageLog.innerHTML = `
                <div class="log-empty">
                    <svg class="log-empty-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                        <path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/>
                        <path d="M14 2v6h6M16 13H8m8 4H8m2-8H8"/>
                    </svg>
                    <p>暂无消息日志</p>
                </div>
            `;
            this.elements.messageLog.style.opacity = '1';
            this.elements.messageLog.style.transform = 'scale(1)';
        }, 200);
    }

    // 更新统计信息
    updateStats() {
        // 数字更新动画
        this.animateNumber(this.elements.sentCount, this.stats.sent);
        this.animateNumber(this.elements.receivedCount, this.stats.received);
    }

    // 数字动画效果
    animateNumber(element, newValue) {
        const currentValue = parseInt(element.textContent) || 0;

        if (currentValue === newValue) return;

        // 添加缩放动画
        element.style.transform = 'scale(1.2)';
        element.style.color = 'var(--primary-color)';

        setTimeout(() => {
            element.textContent = newValue;
            element.style.transform = 'scale(1)';
            element.style.color = '';
        }, 150);
    }

    // 开始连接计时
    startConnectionTimer() {
        this.stats.connectionStartTime = Date.now();

        this.connectionTimer = setInterval(() => {
            const elapsed = Date.now() - this.stats.connectionStartTime;
            const hours = Math.floor(elapsed / 3600000);
            const minutes = Math.floor((elapsed % 3600000) / 60000);
            const seconds = Math.floor((elapsed % 60000) / 1000);

            const timeStr = `${String(hours).padStart(2, '0')}:${String(minutes).padStart(2, '0')}:${String(seconds).padStart(2, '0')}`;
            this.elements.connectionTime.textContent = timeStr;
        }, 1000);
    }

    // 停止连接计时
    stopConnectionTimer() {
        if (this.connectionTimer) {
            clearInterval(this.connectionTimer);
            this.connectionTimer = null;
        }
        this.stats.connectionStartTime = null;
        this.elements.connectionTime.textContent = '00:00:00';
    }
}

// 页面加载完成后初始化应用
document.addEventListener('DOMContentLoaded', () => {
    window.rfidClient = new RFIDWebSocketClient();
});
