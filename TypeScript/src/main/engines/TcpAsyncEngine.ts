import { createTcpAsync, sendAsync, receiveNonblocking } from '../native/native.js'
import ComEngineBase from './ComEngineBase.js'

export default class TcpAsyncEngine extends ComEngineBase {
  constructor(port: string, baudRate: number, timeout: number) {
    const handle = createTcpAsync(port, baudRate, timeout)
    super(handle)
  }

  public send(data: Uint8Array): boolean {
    return sendAsync(this.handle, data, data.length) == 0
  }

  public receive(buffer: Uint8Array, bytesRead: [number]): boolean {
    return receiveNonblocking(this.handle, buffer, buffer.length, bytesRead) == 0
  }
}
