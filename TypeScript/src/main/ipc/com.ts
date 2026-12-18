import { dialog, ipcMain, type WebContents } from 'electron'
import { writeFile } from 'fs/promises'
import SerialAsyncEngine from '../engines/SerialAsyncEngine'
import TcpAsyncEngine from '../engines/TcpAsyncEngine'
import type ICommunicator from '../engines/ICommunicator'
import { SerialPort } from 'serialport'

const MAX_RECEIVE_LENGTH = 65536
const MAX_LOG_SIZE = 50 * 1024 * 1024

let protocol: ICommunicator | null = null
let receiveTimer: ReturnType<typeof setInterval> | null = null

const RX_INTERVAL = 20
const RX_BUFFER_SIZE = 1024
const RX_MAX_CHUNKS = 64

function stopReceiving(): void {
  if (receiveTimer !== null) {
    clearInterval(receiveTimer)
    receiveTimer = null
  }
}

function startReceiving(sender: WebContents): void {
  stopReceiving()

  const buffer = new Uint8Array(RX_BUFFER_SIZE)
  const bytesRead: [number] = [0]

  receiveTimer = setInterval(() => {
    if (sender.isDestroyed()) {
      disposeCom()
      return
    }

    if (!protocol) {
      stopReceiving()
      return
    }

    try {
      for (let i = 0; i < RX_MAX_CHUNKS; i++) {
        bytesRead[0] = 0

        if (!protocol.receive(buffer, bytesRead)) break
        if (bytesRead[0] === 0) break

        sender.send('comApi:received', buffer.slice(0, bytesRead[0]))
      }
    } catch (error) {
      stopReceiving()
      console.error('Receive error:', error)
    }
  }, RX_INTERVAL)
}

export function disposeCom(): boolean {
  stopReceiving()

  if (!protocol) return false

  const engine = protocol
  protocol = null

  try {
    return engine.disconnect()
  } finally {
    engine.dispose()
  }
}

export function registerComHandlers(): void {
  ipcMain.handle(
    'comApi:connectSerial',
    (event, port: string, baudRate: number, timeout: number) => {
      if (protocol) return false

      const engine = new SerialAsyncEngine(port, baudRate, timeout)

      try {
        if (!engine.connect()) return false

        protocol = engine

        startReceiving(event.sender)

        return true
      } finally {
        if (!protocol) engine.dispose()
      }
    }
  )

  ipcMain.handle('comApi:connectTcp', (event, ip: string, port: number, timeout: number) => {
    if (protocol) return false

    const engine = new TcpAsyncEngine(ip, port, timeout)

    try {
      if (!engine.connect()) return false

      protocol = engine

      startReceiving(event.sender)

      return true
    } finally {
      if (!protocol) engine.dispose()
    }
  })

  ipcMain.handle('comApi:isConnected', () => {
    return protocol?.isConnected() ?? false
  })

  ipcMain.handle('comApi:disconnect', () => {
    return disposeCom()
  })

  ipcMain.handle('comApi:send', (_event, data: Uint8Array) => {
    if (!protocol) throw new Error('No active connection')
    if (!(data instanceof Uint8Array) || data.length === 0) return false
    return protocol.send(data)
  })

  ipcMain.handle('comApi:receive', (_e, maxLength: number) => {
    if (!Number.isInteger(maxLength) || maxLength < 1 || maxLength > MAX_RECEIVE_LENGTH) {
      throw new Error('Invalid maxLength')
    }
    if (!protocol) throw new Error('No active connection')
    const buffer = new Uint8Array(maxLength)
    const bytesRead: [number] = [0]
    if (!protocol.receive(buffer, bytesRead)) return null
    return buffer.slice(0, bytesRead[0])
  })

  ipcMain.handle('comApi:getLastError', () => {
    if (!protocol) throw new Error('No active connection')

    return protocol.getLastError()
  })

  ipcMain.handle('comApi:listPorts', async () => {
    const ports = await SerialPort.list()
    return ports.map((p) => p.path)
  })

  ipcMain.handle('comApi:saveLog', async (_e, content: string, defaultName: string) => {
    if (typeof content !== 'string' || content.length > MAX_LOG_SIZE) {
      throw new Error('Invalid log content')
    }
    if (typeof defaultName !== 'string' || !/^[\w.-]{1,100}$/.test(defaultName)) {
      throw new Error('Invalid file name')
    }

    const { canceled, filePath } = await dialog.showSaveDialog({
      defaultPath: defaultName,
      filters: [{ name: 'Text', extensions: ['txt'] }],
    })
    if (canceled || !filePath) return null

    await writeFile(filePath, content, 'utf-8')
    return filePath
  })
}
