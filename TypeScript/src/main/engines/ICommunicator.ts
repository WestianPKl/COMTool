export default interface ICommunicator {
  connect(): boolean
  disconnect(): boolean
  send(data: Uint8Array): boolean
  receive(buffer: Uint8Array, bytesRead: [number]): boolean
  isConnected(): boolean
  getLastError(): number
  dispose(): void
}
