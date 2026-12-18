import React, { useState, useEffect } from 'react'

interface SerialPortSectionProps {
  setIsConnected: (status: boolean) => void
  isConnectedStatus: boolean
  appendLog: (message: string) => void
}

export default function SerialPortSection({
  setIsConnected,
  isConnectedStatus,
  appendLog,
}: SerialPortSectionProps): React.JSX.Element {
  const [serialPorts, setSerialPorts] = useState<string[]>([])
  const [serialPortData, setSerialPortData] = useState<string>('')
  const [baudRateData, setBaudRateData] = useState<number>(115200)
  const [timeoutData, setTimeoutData] = useState<number>(8)

  async function connect(): Promise<boolean> {
    if (!serialPortData) {
      appendLog('Serial port data is empty')
      return false
    }
    if (!baudRateData) {
      appendLog('Baud rate is not set')
      return false
    }
    if (!timeoutData) {
      appendLog('Timeout is not set')
      return false
    }
    const result = await window.comApi.connectSerial(serialPortData, baudRateData, timeoutData)
    setIsConnected(result)
    appendLog(result ? `Connected to ${serialPortData}` : `Failed to connect to ${serialPortData}`)
    return result
  }

  async function disconnect(): Promise<boolean> {
    const result = await window.comApi.disconnect()
    setIsConnected(false)
    appendLog(`Disconnected from ${serialPortData}`)
    return result
  }

  async function isConnected(): Promise<boolean> {
    const result = await window.comApi.isConnected()
    appendLog(result ? `Connected to ${serialPortData}` : `Disconnected from ${serialPortData}`)
    setIsConnected(result)
    return result
  }

  async function getLastError(): Promise<number> {
    const result = await window.comApi.getLastError()
    appendLog(`Last error: ${result}`)
    return result
  }

  async function refreshSerialPorts(): Promise<void> {
    setSerialPorts(await window.comApi.listPorts())
  }

  useEffect(() => {
    let cancelled = false
    window.comApi
      .listPorts()
      .then((ports) => {
        if (!cancelled) setSerialPorts(ports)
      })
      .catch((e) => appendLog(`Failed to list ports: ${e}`))
    return () => {
      cancelled = true
    }
  }, [appendLog])

  return (
    <section className="mx-auto w-full max-w-3xl rounded-xl border border-slate-200 bg-white p-6 shadow-sm">
      <div className="mb-5 flex items-center justify-between">
        <h2 className="text-lg font-semibold text-slate-800">Port</h2>
        <span
          className={`inline-flex items-center gap-2 rounded-full px-3 py-1 text-xs font-medium ${
            isConnectedStatus ? 'bg-green-100 text-green-700' : 'bg-slate-100 text-slate-600'
          }`}
        >
          <span
            className={`h-2 w-2 rounded-full ${isConnectedStatus ? 'bg-green-500' : 'bg-slate-400'}`}
          />
          {isConnectedStatus ? 'Connected' : 'Disconnected'}
        </span>
      </div>

      <div className="grid grid-cols-1 gap-4 sm:grid-cols-3">
        <label className="flex flex-col gap-1 text-sm font-medium text-slate-600">
          Serial port
          <select
            className="rounded-lg border border-slate-300 bg-white px-3 py-2 text-slate-800 focus:border-blue-500 focus:outline-none focus:ring-2 focus:ring-blue-200"
            value={serialPortData}
            onChange={(e) => setSerialPortData(e.target.value)}
            disabled={isConnectedStatus}
          >
            <option value="">Select a port</option>
            {serialPorts.map((port) => (
              <option key={port} value={port}>
                {port}
              </option>
            ))}
          </select>
        </label>

        <label className="flex flex-col gap-1 text-sm font-medium text-slate-600">
          Baud rate
          <select
            className="rounded-lg border border-slate-300 bg-white px-3 py-2 text-slate-800 focus:border-blue-500 focus:outline-none focus:ring-2 focus:ring-blue-200"
            value={baudRateData}
            onChange={(e) => setBaudRateData(Number(e.target.value))}
            disabled={isConnectedStatus}
          >
            <option value={115200}>115200</option>
            <option value={57600}>57600</option>
            <option value={38400}>38400</option>
            <option value={19200}>19200</option>
            <option value={9600}>9600</option>
          </select>
        </label>

        <label className="flex flex-col gap-1 text-sm font-medium text-slate-600">
          Timeout
          <input
            type="number"
            className="rounded-lg border border-slate-300 bg-white px-3 py-2 text-slate-800 focus:border-blue-500 focus:outline-none focus:ring-2 focus:ring-blue-200"
            value={timeoutData}
            onChange={(e) => setTimeoutData(Number(e.target.value))}
            disabled={isConnectedStatus}
          />
        </label>
      </div>

      <div className="mt-6 flex flex-wrap items-center gap-3">
        <button
          className="rounded-lg bg-blue-600 px-5 py-2 text-sm font-medium text-white transition hover:bg-blue-700 active:bg-blue-800 disabled:cursor-not-allowed disabled:bg-slate-300"
          onClick={refreshSerialPorts}
          disabled={isConnectedStatus}
        >
          Refresh ports
        </button>

        <button
          className={`rounded-lg px-4 py-2 text-sm font-medium text-white transition ${
            isConnectedStatus
              ? 'bg-red-500 hover:bg-red-600 active:bg-red-700'
              : 'bg-blue-600 hover:bg-blue-700 active:bg-blue-800'
          }`}
          onClick={async () => {
            if (isConnectedStatus) {
              await disconnect()
            } else {
              await connect()
            }
          }}
        >
          {isConnectedStatus ? 'Disconnect' : 'Connect'}
        </button>

        <div className="ml-auto flex gap-3">
          <button
            className="rounded-lg bg-blue-600 px-5 py-2 text-sm font-medium text-white transition hover:bg-blue-700 active:bg-blue-800 disabled:cursor-not-allowed disabled:bg-slate-300"
            onClick={isConnected}
            disabled={!isConnectedStatus}
          >
            Status
          </button>
          <button
            className="rounded-lg bg-blue-600 px-5 py-2 text-sm font-medium text-white transition hover:bg-blue-700 active:bg-blue-800 disabled:cursor-not-allowed disabled:bg-slate-300"
            onClick={getLastError}
            disabled={!isConnectedStatus}
          >
            Error
          </button>
        </div>
      </div>
    </section>
  )
}
