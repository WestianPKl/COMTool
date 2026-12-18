export default interface ComAPI {
  connectSerial(port: string, baudRate: number, timeout: number): Promise<boolean>
  connectTcp(ip: string, port: number, timeout: number): Promise<boolean>
  disconnect(): Promise<boolean>
  isConnected(): Promise<boolean>
  getLastError(): Promise<number>
  send(data: Uint8Array): Promise<boolean>
  receive(maxLength: number): Promise<Uint8Array | null>
  listPorts(): Promise<string[]>
  saveLog(content: string, defaultName: string): Promise<string | null>
  onReceive(callback: (data: Uint8Array) => void): () => void
}
