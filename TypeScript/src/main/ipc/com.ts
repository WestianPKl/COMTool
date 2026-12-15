import { dialog, ipcMain, type WebContents } from 'electron'
import { writeFile } from 'fs/promises'
import SerialAsyncEngine from '../engines/SerialAsyncEngine'
import type ICommunicator from '../engines/ICommunicator'
import { SerialPort } from 'serialport'

const MAX_RECEIVE_LENGTH = 65536
const MAX_LOG_SIZE = 50 * 1024 * 1024

let serial: ICommunicator | null = null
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

    if (!serial) {
      stopReceiving()
      return
    }

    try {
      for (let i = 0; i < RX_MAX_CHUNKS; i++) {
        bytesRead[0] = 0

        if (!serial.receive(buffer, bytesRead)) break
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

  if (!serial) return false

  const engine = serial
  serial = null

  try {
    return engine.disconnect()
  } finally {
    engine.dispose()
  }
}

export function registerComHandlers(): void {
  ipcMain.handle('comApi:connect', (event, port: string, baudRate: number, timeout: number) => {
    if (serial) return false

    const engine = new SerialAsyncEngine(port, baudRate, timeout)

    try {
      if (!engine.connect()) return false

      serial = engine

      startReceiving(event.sender)

      return true
    } finally {
      if (!serial) engine.dispose()
    }
  })

  ipcMain.handle('comApi:isConnected', () => {
    return serial?.isConnected() ?? false
  })

  ipcMain.handle('comApi:disconnect', () => {
    return disposeCom()
  })

  ipcMain.handle('comApi:send', (_event, data: Uint8Array) => {
    if (!serial) throw new Error('No active connection')
    if (!(data instanceof Uint8Array) || data.length === 0) return false
    return serial.send(data)
  })

  ipcMain.handle('comApi:receive', (_e, maxLength: number) => {
    if (!Number.isInteger(maxLength) || maxLength < 1 || maxLength > MAX_RECEIVE_LENGTH) {
      throw new Error('Invalid maxLength')
    }
    if (!serial) throw new Error('No active connection')
    const buffer = new Uint8Array(maxLength)
    const bytesRead: [number] = [0]
    if (!serial.receive(buffer, bytesRead)) return null
    return buffer.slice(0, bytesRead[0])
  })

  ipcMain.handle('comApi:getLastError', () => {
    if (!serial) throw new Error('No active connection')

    return serial.getLastError()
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
