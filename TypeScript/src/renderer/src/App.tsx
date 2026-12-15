import React, { useState, useCallback } from 'react'
import PortSection from './components/PortSection'
import MessageSection from './components/MessageSection'
import LogSection from './components/LogSection'

export default function App(): React.JSX.Element {
  const [isConnectedStatus, setIsConnectedStatus] = useState<boolean>(false)
  const [receivedMessage, setReceivedMessage] = useState<string>('')
  const [decodeMode, setDecodeModeState] = useState<'yes' | 'no'>('yes')
  const [sendMode, setSendModeState] = useState<'text' | 'hex'>('text')

  const appendLog = useCallback((message: string): void => {
    setReceivedMessage((prev) => prev + message + '\n')
  }, [])

  const clearLog = useCallback((): void => {
    setReceivedMessage('')
  }, [])

  return (
    <main className="min-h-screen bg-slate-100 p-6 text-slate-800">
      <div className="mx-auto flex w-full max-w-3xl flex-col gap-6">
        <header>
          <h1 className="text-2xl font-bold">COMTool</h1>
          <p className="text-sm text-slate-500">Serial port communication</p>
        </header>
        <PortSection
          setIsConnected={setIsConnectedStatus}
          isConnectedStatus={isConnectedStatus}
          appendLog={appendLog}
        />
        <MessageSection
          isConnectedStatus={isConnectedStatus}
          appendLog={appendLog}
          sendMode={sendMode}
        />
        <LogSection
          isConnectedStatus={isConnectedStatus}
          receivedMessage={receivedMessage}
          setDecodeMode={setDecodeModeState}
          setSendMode={setSendModeState}
          appendLog={appendLog}
          clearLog={clearLog}
          sendMode={sendMode}
          decodeMode={decodeMode}
        />
      </div>
    </main>
  )
}
