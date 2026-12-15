import React, { useState } from 'react'

interface MessageSectionProps {
  isConnectedStatus: boolean
  appendLog: (message: string) => void
  sendMode: 'text' | 'hex'
}

export default function MessageSection({
  isConnectedStatus,
  appendLog,
  sendMode,
}: MessageSectionProps): React.JSX.Element {
  const [sendMessage, setSendMessage] = useState<string>('')

  async function send(): Promise<boolean> {
    let message: Uint8Array
    if (sendMode === 'hex') {
      const hex = sendMessage.replace(/\s+/g, '')
      if (!/^[\da-fA-F]*$/.test(hex) || hex.length % 2 !== 0) {
        appendLog('Invalid hex message')
        return false
      }
      message = new Uint8Array((hex.match(/.{2}/g) ?? []).map((byte) => parseInt(byte, 16)))
    } else {
      message = new TextEncoder().encode(sendMessage)
    }
    if (message.length === 0) return false

    try {
      const result = await window.comApi.send(message)
      if (result) setSendMessage('')
      else appendLog('Failed to send message')
      return result
    } catch (error) {
      appendLog(`Failed to send message: ${error}`)
      return false
    }
  }

  return (
    <section className="mx-auto w-full max-w-3xl rounded-xl border border-slate-200 bg-white p-6 shadow-sm">
      <h2 className="mb-5 text-lg font-semibold text-slate-800">Message</h2>
      <div className="flex flex-col gap-3 sm:flex-row sm:items-end">
        <label className="flex flex-1 flex-col gap-1 text-sm font-medium text-slate-600">
          Message to send
          <input
            type="text"
            value={sendMessage}
            disabled={!isConnectedStatus}
            onChange={(e) => setSendMessage(e.target.value)}
            className="w-full rounded-lg border border-slate-300 bg-white px-3 py-2 text-slate-800 focus:border-blue-500 focus:outline-none focus:ring-2 focus:ring-blue-200 disabled:cursor-not-allowed disabled:bg-slate-100 disabled:text-slate-400"
          />
        </label>
        <button
          onClick={async () => {
            await send()
          }}
          disabled={!isConnectedStatus}
          className="rounded-lg bg-blue-600 px-5 py-2 text-sm font-medium text-white transition hover:bg-blue-700 active:bg-blue-800 disabled:cursor-not-allowed disabled:bg-slate-300"
        >
          Send
        </button>
      </div>
    </section>
  )
}
