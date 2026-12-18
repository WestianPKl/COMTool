import { createTcp, send, receive } from '../native/native.js'
import ComEngineBase from './ComEngineBase.js'

export default class TcpEngine extends ComEngineBase {
  constructor(port: string, baudRate: number, timeout: number) {
    const handle = createTcp(port, baudRate, timeout)
    super(handle)
  }

  public send(data: Uint8Array): boolean {
    return send(this.handle, data, data.length) == 0
  }

  public receive(buffer: Uint8Array, bytesRead: [number]): boolean {
    return receive(this.handle, buffer, buffer.length, bytesRead) == 0
  }
}
