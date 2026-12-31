import EventEmitter from 'eventemitter3';

export class InfoWebsocket extends EventEmitter {
  constructor() {
    super();

    this.reconnect = true;
    this.current_reconnects = 0;
    this.reconnect_interval = 2000;
    this.max_reconnects = 0;
    this.connected = false;
  }

  connect(ip, port) {
    if (this.socket) return;

    this._connect(ip, port);
  }

  _connect(ip, port) {
    //创建Websocket连接
    this.socket = new WebSocket(`ws://${ip}:${port}`);

    //连接建立成功后的回调
    this.socket.onopen = () => {
      this.connected = true;
      this.current_reconnects = 0;

      this.emit('open');
    };

    //从服务器接收信息后的回调
    this.socket.onmessage = (event) => {
      this.emit('message', event);
    };

    //连接失败的回调
    this.socket.onerror = (error) => {
      this.emit('error', error);
    };

    //关闭连接后的回调
    this.socket.onclose = ({ code, reason }) => {
      if (this.connected) this.emit('close', code, reason);

      this.connected = false;

      if (code === 1000) return; //Normal Closure

      this.current_reconnects++;

      if (
        this.reconnect &&
        (this.max_reconnects > this.current_reconnects ||
          this.max_reconnects === 0)
      )
        setTimeout(() => this._connect(ip, port), this.reconnect_interval);
    };
  }

  //发送消息 message
  send(message) {
    this.socket.send(message);
  }

  //关闭连接
  close(code, data) {
    this.socket.close(code || 1000, data);
  }
}
