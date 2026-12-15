import { connect, disconnect, isConnected, getLastError, destroy } from '../native/native.js'
import type ICommunicator from './ICommunicator.js'

export default abstract class ComEngineBase implements ICommunicator {
  public handle: unknown

  public constructor(handle: unknown) {
    this.handle = handle

    if (!this.handle) {
      throw new Error('Invalid handle')
    }
  }

  public dispose(): void {
    if (this.handle) {
      destroy(this.handle)
      this.handle = null
    }
  }

  public connect(): boolean {
    return connect(this.handle) == 0
  }

  public disconnect(): boolean {
    return disconnect(this.handle) == 0
  }

  public abstract send(data: Uint8Array): boolean
  public abstract receive(buffer: Uint8Array, bytesRead: [number]): boolean

  public isConnected(): boolean {
    return isConnected(this.handle) == 1
  }

  public getLastError(): number {
    return getLastError(this.handle)
  }
}
