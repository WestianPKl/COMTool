import React, { useEffect, useRef } from 'react'

interface LogSectionProps {
  isConnectedStatus: boolean
  receivedMessage: string
  appendLog: (message: string) => void
  clearLog: () => void
  setDecodeMode: (mode: 'yes' | 'no') => void
  setSendMode: (mode: 'text' | 'hex') => void
  decodeMode: 'yes' | 'no'
  sendMode: 'text' | 'hex'
}

export default function LogSection({
  isConnectedStatus,
  receivedMessage,
  appendLog,
  clearLog,
  setDecodeMode,
  setSendMode,
  decodeMode,
  sendMode,
}: LogSectionProps): React.JSX.Element {
  const decoderRef = useRef(new TextDecoder())
  const decodeModeRef = useRef(decodeMode)

  useEffect(() => {
    decodeModeRef.current = decodeMode
    decoderRef.current = new TextDecoder()
  }, [decodeMode])

  useEffect(() => {
    if (!isConnectedStatus) {
      decoderRef.current = new TextDecoder()
    }
  }, [isConnectedStatus])

  useEffect(() => {
    const unsubscribe = window.comApi.onReceive((data) => {
      const message =
        decodeModeRef.current === 'yes'
          ? decoderRef.current.decode(data, { stream: true })
          : Array.from(data, (byte) => `${byte.toString(16).padStart(2, '0')} (${byte})`).join(' ')

      if (message.length > 0) {
        appendLog(message)
      }
    })

    return unsubscribe
  }, [appendLog])

  async function saveLog(): Promise<void> {
    const date = new Date().toISOString().replace(/[:.]/g, '_')
    try {
      const filePath = await window.comApi.saveLog(receivedMessage, `log_${date}.txt`)
      if (filePath) appendLog(`Log saved to ${filePath}`)
    } catch (error) {
      appendLog(`Failed to save log: ${error}`)
    }
  }

  return (
    <section className="mx-auto w-full max-w-3xl rounded-xl border border-slate-200 bg-white p-6 shadow-sm">
      <h2 className="mb-5 text-lg font-semibold text-slate-800">Log</h2>
      <div className="mb-4 flex flex-wrap items-center gap-3">
        <button
          className="rounded-lg bg-blue-600 px-5 py-2 text-sm font-medium text-white transition hover:bg-blue-700 active:bg-blue-800"
          onClick={saveLog}
        >
          Save log
        </button>
        <button
          className="rounded-lg border border-slate-300 bg-white px-5 py-2 text-sm font-medium text-slate-700 transition hover:bg-slate-50 active:bg-slate-100"
          onClick={clearLog}
        >
          Clear log
        </button>

        <div className="ml-auto flex items-center gap-5">
          <label className="flex cursor-pointer select-none items-center gap-2 text-sm font-medium text-slate-600">
            <input
              type="checkbox"
              checked={decodeMode === 'yes'}
              className="h-4 w-4 cursor-pointer rounded border-slate-300 accent-blue-600"
              onChange={(e) => setDecodeMode(e.target.checked ? 'yes' : 'no')}
            />
            Decode
          </label>
          <label className="flex cursor-pointer select-none items-center gap-2 text-sm font-medium text-slate-600">
            <input
              type="checkbox"
              checked={sendMode === 'hex'}
              className="h-4 w-4 cursor-pointer rounded border-slate-300 accent-blue-600"
              onChange={(e) => setSendMode(e.target.checked ? 'hex' : 'text')}
            />
            Send as hex
          </label>
        </div>
      </div>
      <div className="flex flex-col gap-2">
        <label className="flex flex-col gap-1 text-sm font-medium text-slate-600">
          Received message
          <textarea
            className="h-40 w-full resize-y rounded-lg border border-slate-300 bg-slate-50 p-3 font-mono text-sm text-slate-800 focus:outline-none"
            readOnly
            value={receivedMessage}
          />
        </label>
      </div>
    </section>
  )
}
