
import EventEmitter from 'eventemitter3';

export default class Comm extends EventEmitter{
  constructor() {
    super()
    this.queue = {};
    this.reconnect = true;
    this.current_reconnects = 0;
    this.reconnect_interval = 2000;
    this.max_reconnects = 0;
    this.connected = false;
    this.id = 0;
    this.generateRequestId = () => {
      ++this.id;
      // id 不超出2^31
      if(this.id > Math.pow(2, 31)) this.id = 0

      return this.id
    }
  }

  connect(ip, port) {
    if (this.socket) return;

    this._connect(ip, port);
  }

  _connect(ip, port) {
    //Create WebSocket connection
    this.socket = new WebSocket(`ws://${ip}:${port}`);

    console.log('websocket connecting...');

    //连接建立成功后的回调
    this.socket.onopen = () => {
      console.log('connected');
      this.connected = true;
      this.current_reconnects = 0;

      this.emit('open');
    };

    //从服务器接收信息后的回调
    this.socket.onmessage = (event) => {
      // console.log(event)
      this.emit('message', event);
      try {
        const obj = JSON.parse(event.data);
        
        let id = obj['id'];
        if (this.queue[id].timeout) {
          clearTimeout(this.queue[id].timeout);
        }

        // if(this.queue[id].log) {
        //   if(window.g.showLog) {
        //     console.log(obj);
        //   }
        // }

        this.handleMsg(obj.res).then(() => {
          if (obj.res) {
            if (obj.res.success) {
              this.queue[id].promise[0](obj.res);
            } else {
              this.queue[id].promise[1](obj.res.error);
            }
          }
          delete this.queue[id];
        }).catch(() => {
          delete this.queue[id];
        })

      } catch (error) {
        console.log('err: ' + error);
      }
    };

    //连接失败的回调
    this.socket.onerror = (error) => { this.emit('error', error); };

    //关闭连接后的回调
    this.socket.onclose = ({ code, reason }) => {
      if (this.connected) this.emit('close', code, reason);

      this.connected = false;

      if (code === 1000) return; //close normal

      this.current_reconnects++;

      if (
        this.reconnect &&
        (this.max_reconnects > this.current_reconnects ||
          this.max_reconnects === 0)
      )
        setTimeout(() => this._connect(ip, port), this.reconnect_interval);
    };
  }

  send(msg) {
    try {
      this.socket.send(msg)
    } catch(error) {
      console.log(error)
    }
  }

  // 无返回值
  notify(task, params) {
    console.log('notify ' + task);

    return new Promise((resolve, reject) => {
      if (!this.connected) {
        return reject(new Error('websocket not ready'));
      }
      const message = {
        id: this.generateRequestId(),
        task: task,
        ret: false,
      };
      Object.assign(message, params);

      try {
        //发送消息 message
        this.socket.send(JSON.stringify(message));
        console.log(JSON.stringify(message));

        resolve();
      } catch (error) {
        reject();
      }
    });
  }

  //有返回值的请求
  call(task, params, option={ timeout : 0, log:true }) {
    return new Promise((resolve, reject) => {
      if (!this.connected) return reject(new Error('websocket not ready'));

      const id = this.generateRequestId();
      const message = {
        id: id,
        task: task,
        ret: true,
      };
      Object.assign(message, params);

      try {
        //发送消息 message
        this.socket.send(JSON.stringify(message));
        if(option.log) {
          console.log(JSON.stringify(message));
        }

        this.queue[id] = {
          promise: [resolve, reject],
          log:option.log
        };

        if (option.timeout) {
          this.queue[id].timeout = setTimeout(() => {
            this.queue[id] = null;
            reject(new Error('timeout'));
          }, option.timeout);
        }
      } catch (error) {
        return reject(error);
      }
    });
  }

  //关闭连接
  close(code, data) {
    this.socket.close(code || 1000, data);
  }
  handleMsg(res) {
    return new Promise((resolve, reject) => {
      if(!res) resolve()
      if(!res.property_out) resolve()
      resolve()
    })
  }
}
